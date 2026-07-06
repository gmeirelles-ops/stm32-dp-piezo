add_library(dp_piezo_domain STATIC piezo_state.c)
target_include_directories(dp_piezo_domain PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
