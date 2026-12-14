# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.3.1)
set(toolchainVersion 15_2_Rel1)
set(picotoolVersion 2.3.1)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD waveshare_rp2040_one CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

project(rp2040_badusb C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Add executable (Uncomment ONLY the payload you want to compile)
add_executable(rp2040_badusb 
        bad_notepad.c
        # bad_calc.c
        usb_descriptors.c
)

pico_set_program_name(rp2040_badusb "rp2040_badusb")
pico_set_program_version(rp2040_badusb "0.1")

# Disabled stdio_usb to prevent conflicts with USB HID keyboard
pico_enable_stdio_uart(rp2040_badusb 0)
pico_enable_stdio_usb(rp2040_badusb 0)

# Link required libraries
target_link_libraries(rp2040_badusb
        pico_stdlib
        tinyusb_device
        tinyusb_board
)

# Include current directory for header files (tusb_config.h, usb_descriptors.h)
target_include_directories(rp2040_badusb PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
)

pico_add_extra_outputs(rp2040_badusb)
