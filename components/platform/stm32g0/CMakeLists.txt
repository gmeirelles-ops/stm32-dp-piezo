add_library(dp_piezo_platform STATIC
    gpio_safe.c
    clock.c
    delay.c
)
target_include_directories(dp_piezo_platform PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
if(DP_PIEZO_PLATFORM_STM32)
    target_link_libraries(dp_piezo_platform PUBLIC stm32cube)
endif()
