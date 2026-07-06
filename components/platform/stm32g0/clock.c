#include "clock.h"

#if defined(DP_PIEZO_PLATFORM_STM32)

/* When CubeMX export is linked, SystemClock_Config() from Core/Src/main.c
 * should be called from main() before piezo_driver_init(). This hook exists
 * for projects that delegate clock init entirely to Cube. */
void platform_clock_init(void)
{
}

#elif defined(DP_PIEZO_PLATFORM_STUB)

void platform_clock_init(void)
{
}

#else
#error "Define DP_PIEZO_PLATFORM_STUB or DP_PIEZO_PLATFORM_STM32"
#endif
