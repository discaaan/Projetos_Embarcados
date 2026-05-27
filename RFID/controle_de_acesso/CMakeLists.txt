# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()

set(PICO_BOARD pico CACHE STRING "Board type")

include(pico_sdk_import.cmake)

project(controle_de_acesso C CXX ASM)

pico_sdk_init()

add_executable(controle_de_acesso 
    src/controle_de_acesso.c 
    src/ssd1306_i2c.c
    src/mfrc522.c
    include/controle_de_acesso.h
    include/ssd1306_font.h
    include/ssd1306_i2c.h
    include/ssd1306.h
    include/mfrc522.h)

pico_set_program_name(controle_de_acesso "controle_de_acesso")
pico_set_program_version(controle_de_acesso "0.1")

pico_enable_stdio_uart(controle_de_acesso 0)
pico_enable_stdio_usb(controle_de_acesso 1)

pico_generate_pio_header(controle_de_acesso 
    ${CMAKE_CURRENT_LIST_DIR}/src/ws2818b.pio)

target_link_libraries(controle_de_acesso
        pico_stdlib
        pico_binary_info
        hardware_pio
        hardware_clocks
        hardware_i2c
        hardware_pwm
        hardware_spi)

target_include_directories(controle_de_acesso PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/include)

pico_add_extra_outputs(controle_de_acesso)