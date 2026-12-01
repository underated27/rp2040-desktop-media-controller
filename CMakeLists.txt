cmake_minimum_required(VERSION 3.13)

# Disable host picotool requirement (ensures clean cross-compilation without host C++17 dependencies)
set(PICO_NO_PICOTOOL 1 CACHE BOOL "Disable picotool" FORCE)

# Import the Raspberry Pi Pico SDK
include(pico_sdk_import.cmake)

project(desktop_media_controller C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Initialize the Pico SDK
pico_sdk_init()

# Define Firmware Executable
add_executable(desktop_media_controller
    src/main.c
    src/input/debounce.c
    src/input/encoder.c
    src/application/event_queue.c
    src/application/mode_manager.c
    src/application/control_mapping.c
    src/usb/usb_descriptors.c
    src/usb/hid_controller.c
    src/hardware/gpio_input.c
    src/hardware/status_led.c
)

# Include Directories
target_include_directories(desktop_media_controller PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}
    ${CMAKE_CURRENT_LIST_DIR}/src
    ${CMAKE_CURRENT_LIST_DIR}/src/usb
)

# Strict Compiler Warnings for Firmware Code
target_compile_options(desktop_media_controller PRIVATE
    -Wall
    -Wextra
    -Wno-unused-parameter
)

# Link Required Pico SDK Libraries and TinyUSB Device Class
target_link_libraries(desktop_media_controller
    pico_stdlib
    hardware_gpio
    tinyusb_device
    tinyusb_board
)

# Configure stdio
pico_enable_stdio_usb(desktop_media_controller 0)
pico_enable_stdio_uart(desktop_media_controller 1)

# Generate standard extra outputs: .bin, .hex, .map, .dis
pico_add_extra_outputs(desktop_media_controller)

# Generate .uf2 output from .bin via Python converter
find_package(Python3 REQUIRED COMPONENTS Interpreter)
add_custom_command(TARGET desktop_media_controller POST_BUILD
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_LIST_DIR}/scripts/bin2uf2.py
            ${CMAKE_CURRENT_BINARY_DIR}/desktop_media_controller.bin
            ${CMAKE_CURRENT_BINARY_DIR}/desktop_media_controller.uf2
    COMMENT "Generating desktop_media_controller.uf2 for RP2040 bootloader flashing"
    BYPRODUCTS ${CMAKE_CURRENT_BINARY_DIR}/desktop_media_controller.uf2
)
