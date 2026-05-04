cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(unsmash_project C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
pico_sdk_init()

add_executable(unsmash)

target_sources(unsmash PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/main.c
        ${CMAKE_CURRENT_LIST_DIR}/usb_descriptors.c
        )

pico_enable_stdio_usb(unsmash 1)
pico_enable_stdio_uart(unsmash 1)

pico_add_extra_outputs(unsmash)

target_include_directories(unsmash PRIVATE ${CMAKE_CURRENT_LIST_DIR} )

target_link_libraries(unsmash pico_stdlib tinyusb_device tinyusb_board)

