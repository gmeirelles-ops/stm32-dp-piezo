add_executable(stm32-dp-piezo main.c)
target_link_libraries(stm32-dp-piezo PRIVATE dp_piezo_driver dp_piezo_platform dp_piezo_domain)

if(DP_PIEZO_PLATFORM_STM32)
    target_link_libraries(stm32-dp-piezo PRIVATE
        -Wl,--whole-archive
        stm32cube
        -Wl,--no-whole-archive
    )
    target_link_options(stm32-dp-piezo PRIVATE
        -T${DP_PIEZO_LINKER_SCRIPT}
        -Wl,-Map=${CMAKE_BINARY_DIR}/stm32-dp-piezo.map,--cref
    )
    set_target_properties(stm32-dp-piezo PROPERTIES SUFFIX ".elf")
    add_custom_command(TARGET stm32-dp-piezo POST_BUILD
        COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:stm32-dp-piezo> ${CMAKE_BINARY_DIR}/stm32-dp-piezo.bin
        COMMAND ${CMAKE_SIZE} $<TARGET_FILE:stm32-dp-piezo>
        COMMENT "Generating stm32-dp-piezo.bin"
    )
endif()
