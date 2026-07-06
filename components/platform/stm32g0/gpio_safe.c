#include "gpio_safe.h"
#include "board.h"

#if defined(DP_PIEZO_PLATFORM_STM32)

#include <stdint.h>

/* Minimal register access before HAL timer AF — PA7/PA8 output low. */
#define GPIOA_BASE_ADDR   0x50000000U
#define RCC_IOPENR_ADDR   0x40021034U

#define GPIOA_MODER       (*(volatile uint32_t *)(GPIOA_BASE_ADDR + 0x00U))
#define GPIOA_PUPDR       (*(volatile uint32_t *)(GPIOA_BASE_ADDR + 0x0CU))
#define GPIOA_BSRR        (*(volatile uint32_t *)(GPIOA_BASE_ADDR + 0x18U))
#define RCC_IOPENR        (*(volatile uint32_t *)RCC_IOPENR_ADDR)

static void gpio_safe_configure_pin(uint32_t pin_num)
{
    const uint32_t shift = pin_num * 2U;
    GPIOA_MODER = (GPIOA_MODER & ~(3U << shift)) | (1U << shift);
    GPIOA_PUPDR = (GPIOA_PUPDR & ~(3U << shift)) | (2U << shift);
    GPIOA_BSRR = (1U << (pin_num + 16U));
}

void gpio_safe_init(void)
{
    RCC_IOPENR |= (1U << 0);
    gpio_safe_configure_pin(PWM_CH1P_PIN_NUM);
    gpio_safe_configure_pin(PWM_CH1N_PIN_NUM);
}

#elif defined(DP_PIEZO_PLATFORM_STUB)

void gpio_safe_init(void)
{
}

#else
#error "Define DP_PIEZO_PLATFORM_STUB or DP_PIEZO_PLATFORM_STM32"
#endif
