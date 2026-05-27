add_executable(${ProjectName}
    main.c
    ssd1306_i2c.c
    ssd1306_font.h
    ssd1306_i2c.h
    ssd1306.h)

target_include_directories(${ProjectName} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR})

target_link_libraries(${ProjectName} 
    pico_stdlib
    pico_binary_info
    hardware_gpio
    hardware_timer
    hardware_i2c
    FreeRTOS-Kernel-Heap4)

pico_add_extra_outputs(${ProjectName})