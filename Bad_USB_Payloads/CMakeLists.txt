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
set(PICO_BOARD pico CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

project(badusb_test C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Add executable
add_executable(badusb_test 
        bad_notepad.c 
        usb_descriptors.c
)

pico_set_program_name(badusb_test "badusb_test")
pico_set_program_version(badusb_test "0.1")

# USB klavye ile cakismamasi icin stdio_usb kapatildi
pico_enable_stdio_uart(badusb_test 0)
pico_enable_stdio_usb(badusb_test 0)

# Gerekli kutuphaneler eklendi
target_link_libraries(badusb_test
        pico_stdlib
        tinyusb_device
        tinyusb_board
)

# Header dosyalarinin bulunmasi icin proje klasoru eklendi
target_include_directories(badusb_test PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
)

pico_add_extra_outputs(badusb_test)
