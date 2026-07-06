#include "piezo_driver.h"

#include "piezo_config.h"
#include "piezo_state.h"

#include "clock.h"
#include "delay.h"
#include "gpio_safe.h"

#include <stddef.h>

#if defined(DP_PIEZO_PLATFORM_STM32)

#include "stm32g0xx_hal.h"

static TIM_HandleTypeDef s_htim1;
static int s_tim_running;

static uint32_t piezo_tim_period_ticks(void)
{
    return (uint32_t)__HAL_TIM_GET_AUTORELOAD(&s_htim1) + 1U;
}

static uint16_t piezo_duty_to_ccr(uint8_t duty_pct)
{
    const uint32_t period = piezo_tim_period_ticks();
    return (uint16_t)((period * duty_pct) / 100U);
}

static piezo_result_t piezo_tim_set_frequency_hz(uint32_t hz)
{
    if (hz < PIEZO_SWEEP_HZ_MIN || hz > PIEZO_SWEEP_HZ_MAX) {
        return PIEZO_ERR_INVALID_ARG;
    }

    const uint32_t period = PIEZO_SYSCLK_HZ / ((uint32_t)PIEZO_TIM1_PSC + 1U) / hz;
    const uint16_t arr = (uint16_t)(period - 1U);

    __HAL_TIM_SET_AUTORELOAD(&s_htim1, arr);
    __HAL_TIM_SET_COMPARE(&s_htim1, TIM_CHANNEL_1, piezo_duty_to_ccr(PIEZO_ALARM_DUTY_PCT));
    return PIEZO_OK;
}

static piezo_result_t piezo_tim_configure(void)
{
    GPIO_InitTypeDef gpio = {0};
    TIM_OC_InitTypeDef oc = {0};
    TIM_BreakDeadTimeConfigTypeDef bdtr = {0};

    __HAL_RCC_TIM1_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();

    gpio.Pin = GPIO_PIN_8 | GPIO_PIN_7;
    gpio.Mode = GPIO_MODE_AF_PP;
    gpio.Pull = GPIO_PULLDOWN;
    gpio.Speed = GPIO_SPEED_FREQ_HIGH;
    gpio.Alternate = GPIO_AF2_TIM1;
    HAL_GPIO_Init(GPIOA, &gpio);

    s_htim1.Instance = TIM1;
    s_htim1.Init.Prescaler = PIEZO_TIM1_PSC;
    s_htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
    s_htim1.Init.Period = PIEZO_TIM1_ARR;
    s_htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    s_htim1.Init.RepetitionCounter = 0;
    s_htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;

    if (HAL_TIM_PWM_Init(&s_htim1) != HAL_OK) {
        return PIEZO_ERR_HAL;
    }

    oc.OCMode = TIM_OCMODE_PWM1;
    oc.Pulse = 0U;
    oc.OCPolarity = TIM_OCPOLARITY_HIGH;
    oc.OCNPolarity = TIM_OCNPOLARITY_HIGH;
    oc.OCFastMode = TIM_OCFAST_DISABLE;
    oc.OCIdleState = TIM_OCIDLESTATE_RESET;
    oc.OCNIdleState = TIM_OCNIDLESTATE_RESET;

    if (HAL_TIM_PWM_ConfigChannel(&s_htim1, &oc, TIM_CHANNEL_1) != HAL_OK) {
        return PIEZO_ERR_HAL;
    }

    bdtr.OffStateRunMode = TIM_OSSR_DISABLE;
    bdtr.OffStateIDLEMode = TIM_OSSI_DISABLE;
    bdtr.LockLevel = TIM_LOCKLEVEL_OFF;
    bdtr.DeadTime = 19U;
    bdtr.BreakState = TIM_BREAK_DISABLE;
    bdtr.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
    bdtr.BreakFilter = 0U;
    bdtr.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;

    if (HAL_TIMEx_ConfigBreakDeadTime(&s_htim1, &bdtr) != HAL_OK) {
        return PIEZO_ERR_HAL;
    }

    s_tim_running = 0;
    return PIEZO_OK;
}

static piezo_result_t piezo_tim_set_duty(uint8_t duty_pct)
{
    const uint16_t ccr = piezo_duty_to_ccr(duty_pct);
    __HAL_TIM_SET_COMPARE(&s_htim1, TIM_CHANNEL_1, ccr);
    return PIEZO_OK;
}

static piezo_result_t piezo_tim_start(void)
{
    if (s_tim_running) {
        return PIEZO_OK;
    }
    if (HAL_TIM_PWM_Start(&s_htim1, TIM_CHANNEL_1) != HAL_OK) {
        return PIEZO_ERR_HAL;
    }
    if (HAL_TIMEx_PWMN_Start(&s_htim1, TIM_CHANNEL_1) != HAL_OK) {
        return PIEZO_ERR_HAL;
    }
    s_tim_running = 1;
    return PIEZO_OK;
}

#elif defined(DP_PIEZO_PLATFORM_STUB)

static piezo_result_t piezo_tim_configure(void)
{
    return PIEZO_OK;
}

static piezo_result_t piezo_tim_set_duty(uint8_t duty_pct)
{
    (void)duty_pct;
    return PIEZO_OK;
}

static piezo_result_t piezo_tim_start(void)
{
    return PIEZO_OK;
}

#else
#error "Define DP_PIEZO_PLATFORM_STUB or DP_PIEZO_PLATFORM_STM32"
#endif

piezo_result_t piezo_driver_init(void)
{
    piezo_state_set(PIEZO_STATE_POWER_OFF);

    gpio_safe_init();
    piezo_state_set(PIEZO_STATE_SAFE_INIT);

    platform_clock_init();

    if (piezo_tim_configure() != PIEZO_OK) {
        return PIEZO_ERR_HAL;
    }

    piezo_state_set(PIEZO_STATE_TIM_CONFIGURED);
    return PIEZO_OK;
}

piezo_result_t piezo_soft_start(void)
{
    piezo_result_t result;

    if (piezo_state_get() != PIEZO_STATE_TIM_CONFIGURED &&
        piezo_state_get() != PIEZO_STATE_SOFT_START) {
        return PIEZO_ERR_INVALID_ARG;
    }

    piezo_state_set(PIEZO_STATE_SOFT_START);

    for (size_t i = 0U; i < PIEZO_SOFT_START_STEP_COUNT; ++i) {
        result = piezo_tim_set_duty(PIEZO_SOFT_START_DUTY_PCT[i]);
        if (result != PIEZO_OK) {
            return result;
        }

        result = piezo_tim_start();
        if (result != PIEZO_OK) {
            return result;
        }

        platform_delay_ms(PIEZO_SOFT_START_STEP_MS);
    }

    if (piezo_state_transition(PIEZO_STATE_SOFT_START, PIEZO_STATE_STEADY_RUN) != 0) {
        piezo_state_set(PIEZO_STATE_STEADY_RUN);
    }

    return PIEZO_OK;
}

piezo_result_t piezo_run_steady(void)
{
#if PIEZO_MODE_ALARM
    piezo_result_t result = piezo_tim_set_duty(PIEZO_ALARM_DUTY_PCT);
#else
    piezo_result_t result = piezo_tim_set_duty(50U);
#endif
    if (result != PIEZO_OK) {
        return result;
    }

    result = piezo_tim_start();
    if (result != PIEZO_OK) {
        return result;
    }

    piezo_state_set(PIEZO_STATE_STEADY_RUN);
    return PIEZO_OK;
}

void piezo_super_loop(void)
{
#if defined(DP_PIEZO_PLATFORM_STM32) && PIEZO_MODE_ALARM
    static uint32_t hz = PIEZO_SWEEP_HZ_MIN;
    static int8_t dir = 1;
#endif

    for (;;) {
#if defined(DP_PIEZO_PLATFORM_STM32)
#if PIEZO_MODE_ALARM
        piezo_tim_set_frequency_hz(hz);
        platform_delay_ms(PIEZO_SWEEP_STEP_MS);

        if (dir > 0) {
            if (hz + PIEZO_SWEEP_STEP_HZ >= PIEZO_SWEEP_HZ_MAX) {
                hz = PIEZO_SWEEP_HZ_MAX;
                dir = -1;
            } else {
                hz += PIEZO_SWEEP_STEP_HZ;
            }
        } else if (hz <= PIEZO_SWEEP_HZ_MIN + PIEZO_SWEEP_STEP_HZ) {
            hz = PIEZO_SWEEP_HZ_MIN;
            dir = 1;
        } else {
            hz -= PIEZO_SWEEP_STEP_HZ;
        }
#else
        __WFI();
#endif
#else
        /* Host stub: spin without blocking CI if executed */
        break;
#endif
    }
}
