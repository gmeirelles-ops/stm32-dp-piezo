cmake_minimum_required(VERSION 3.16)

set(SDK_ROOT ${CMAKE_CURRENT_SOURCE_DIR})

enable_language(ASM)

file(GLOB HAL_SOURCES
    ${SDK_ROOT}/Drivers/STM32G0xx_HAL_Driver/Src/*.c
)

add_library(stm32cube STATIC
    ${SDK_ROOT}/Core/Src/system_stm32g0xx.c
    ${SDK_ROOT}/Core/Src/system_clock_config.c
    ${SDK_ROOT}/Core/Src/stm32g0xx_hal_msp.c
    ${SDK_ROOT}/Core/Src/stm32g0xx_it.c
    ${HAL_SOURCES}
)

set_source_files_properties(${SDK_ROOT}/Startup/startup_stm32g030xx.s PROPERTIES LANGUAGE ASM)

target_sources(stm32cube PRIVATE ${SDK_ROOT}/Startup/startup_stm32g030xx.s)

target_compile_definitions(stm32cube PUBLIC
    STM32G030xx
    USE_HAL_DRIVER
)

target_include_directories(stm32cube PUBLIC
    ${SDK_ROOT}/Core/Inc
    ${SDK_ROOT}/CMSIS/Core/Include
    ${SDK_ROOT}/CMSIS/Device/Include
    ${SDK_ROOT}/Drivers/STM32G0xx_HAL_Driver
)

target_compile_options(stm32cube PRIVATE
    -Wno-unused-parameter
)

# Export linker script path for the application target.
set(DP_PIEZO_LINKER_SCRIPT ${SDK_ROOT}/STM32G030F6Px_FLASH.ld PARENT_SCOPE)
