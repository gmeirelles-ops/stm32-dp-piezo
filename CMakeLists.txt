cmake_minimum_required(VERSION 3.16)
project(stm32-dp-piezo C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(DEFINED ENV{STM32_CUBE_PATH} AND EXISTS "$ENV{STM32_CUBE_PATH}/CMakeLists.txt")
    set(DP_PIEZO_PLATFORM_STM32 ON)
    add_compile_definitions(DP_PIEZO_PLATFORM_STM32=1)
    message(STATUS "STM32_CUBE_PATH=$ENV{STM32_CUBE_PATH} — device build")
    add_subdirectory("$ENV{STM32_CUBE_PATH}" stm32cube)
else()
    set(DP_PIEZO_PLATFORM_STUB ON)
    add_compile_definitions(DP_PIEZO_PLATFORM_STUB=1)
    message(STATUS "STM32_CUBE_PATH not set — building host stub only (no device binary)")
endif()

add_subdirectory(components)
add_subdirectory(main)
