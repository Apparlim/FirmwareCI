cmake_minimum_required(VERSION 3.16)
project(FirmwareCI C ASM)

option(ENABLE_HOST_TESTS "Build the unit tests for this PC instead of the firmware" OFF)
set(BOARD pi4 CACHE STRING "Board to build for: pi3 or pi4")

# The same files go into the firmware and into the unit tests.
set(LIB_SOURCES src/lib/ring_buffer.c src/lib/command.c)

if(ENABLE_HOST_TESTS)
    enable_testing()
    # stop on any read or write outside an array
    add_compile_options(-Wall -Wextra -Werror -g -fsanitize=address,undefined -fno-sanitize-recover)
    add_link_options(-fsanitize=address,undefined)
    foreach(name buffer parser)
        add_executable(test_${name} tests/unit/test_${name}.c ${LIB_SOURCES})
        target_include_directories(test_${name} PRIVATE src)
        add_test(NAME test_${name} COMMAND test_${name})
    endforeach()
    return()
endif()

if(NOT BOARD MATCHES "^pi[34]$")
    message(FATAL_ERROR "BOARD is '${BOARD}', use pi3 or pi4")
endif()
string(TOUPPER ${BOARD} BOARD_UPPER)

add_executable(firmware.elf src/startup.s src/main.c src/drivers/uart.c ${LIB_SOURCES})
target_include_directories(firmware.elf PRIVATE src src/include src/drivers)
target_compile_definitions(firmware.elf PRIVATE BOARD_${BOARD_UPPER})
if(BOARD STREQUAL "pi3")
    target_compile_options(firmware.elf PRIVATE -mcpu=cortex-a53)
else()
    target_compile_options(firmware.elf PRIVATE -mcpu=cortex-a72)
endif()
set_target_properties(firmware.elf PROPERTIES
    LINK_FLAGS "-T${CMAKE_CURRENT_SOURCE_DIR}/src/linker.ld -nostdlib -Wl,--gc-sections"
    LINK_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/linker.ld
)
add_custom_command(TARGET firmware.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary firmware.elf kernel8.img
    COMMENT "Writing kernel8.img for ${BOARD}"
)
