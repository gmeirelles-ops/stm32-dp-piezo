/**
 * stm32-dp-piezo — autonomous piezo driver ("Ligou, Tocou").
 *
 * Boot order (constitution v1.1.0):
 *   gpio_safe → clock → TIM1 configured (off) → soft-start → super-loop
 *
 * UART (PA9/PA10) is intentionally not initialized in v1 (FR-009).
 */

#include "piezo_driver.h"

#if defined(DP_PIEZO_PLATFORM_STM32)

#include "gpio_safe.h"

extern void HAL_Init(void);
extern void SystemClock_Config(void);

int main(void)
{
    gpio_safe_init();
    HAL_Init();
    SystemClock_Config();

    if (piezo_driver_init() != PIEZO_OK) {
        for (;;) {
        }
    }
    if (piezo_soft_start() != PIEZO_OK) {
        for (;;) {
        }
    }
    if (piezo_run_steady() != PIEZO_OK) {
        for (;;) {
        }
    }

    piezo_super_loop();
    return 0;
}

#elif defined(DP_PIEZO_PLATFORM_STUB)

int main(void)
{
    if (piezo_driver_init() != PIEZO_OK) {
        return 1;
    }
    if (piezo_soft_start() != PIEZO_OK) {
        return 1;
    }
    if (piezo_run_steady() != PIEZO_OK) {
        return 1;
    }

    piezo_super_loop();
    return 0;
}

#endif
