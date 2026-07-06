#include "delay.h"

#if defined(DP_PIEZO_PLATFORM_STM32)

#include "stm32g0xx_hal.h"

void platform_delay_ms(uint32_t ms)
{
    HAL_Delay(ms);
}

#elif defined(DP_PIEZO_PLATFORM_STUB)

void platform_delay_ms(uint32_t ms)
{
    (void)ms;
}

#else
#error "Define DP_PIEZO_PLATFORM_STUB or DP_PIEZO_PLATFORM_STM32"
#endif
