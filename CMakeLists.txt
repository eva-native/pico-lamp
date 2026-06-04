cmake_minimum_required(VERSION 3.14)

# set(PICO_BOARD "pico")
# set(PICO_PLATFORM "rp2040")

include(./cmake/pico_sdk_import.cmake)

project(lamp C CXX ASM)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 20)

pico_sdk_init()

add_executable(lamp ./main.cpp)

target_link_libraries(lamp pico_stdlib)

pico_enable_stdio_usb(lamp 1)

pico_add_extra_outputs(lamp)
