# FreeRTOS Project for TI LaunchPad FC2800137
cmake_minimum_required(VERSION 3.15)

project(FreeRTOS_FC2800137 C)

# ==================== TOOLCHAIN ====================
set(CMAKE_C_COMPILER "arm-none-eabi-gcc" CACHE STRING "C Compiler")
set(CMAKE_C_FLAGS "-mcpu=cortex-m4 -mthumb -march=armv7e-m -mfpu=fpv4-sp-d16 -mfloat-abi=hard")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -O2 -ffunction-sections -fdata-sections")
set(CMAKE_EXE_LINKER_FLAGS "-Wl,--gc-sections -Wl,--print-memory-usage")

# ==================== DIRECTORIES ====================
set(SOURCE_DIR "${CMAKE_SOURCE_DIR}/src")
set(INCLUDE_DIR "${CMAKE_SOURCE_DIR}/include")
set(DRIVERS_DIR "${CMAKE_SOURCE_DIR}/drivers")
set(FREERTOS_DIR "${CMAKE_SOURCE_DIR}/freertos")
set(OUTPUT_DIR "${CMAKE_BINARY_DIR}/output")

# ==================== SOURCE FILES ====================
set(SOURCES
    ${SOURCE_DIR}/main.c
    ${SOURCE_DIR}/app_tasks.c
    ${SOURCE_DIR}/device_config.c
    ${SOURCE_DIR}/startup.c
)

# ==================== INCLUDE DIRECTORIES ====================
include_directories(
    ${INCLUDE_DIR}
    ${FREERTOS_DIR}/include
    ${FREERTOS_DIR}/portable/GCC/ARM_CM4F
)

# ==================== FREERTOS KERNEL ====================
set(FREERTOS_KERNEL_SOURCES
    ${FREERTOS_DIR}/croutine.c
    ${FREERTOS_DIR}/event_groups.c
    ${FREERTOS_DIR}/list.c
    ${FREERTOS_DIR}/queue.c
    ${FREERTOS_DIR}/stream_buffer.c
    ${FREERTOS_DIR}/tasks.c
    ${FREERTOS_DIR}/timers.c
    ${FREERTOS_DIR}/portable/MemMang/heap_4.c
    ${FREERTOS_DIR}/portable/GCC/ARM_CM4F/port.c
)

# ==================== CREATE EXECUTABLE ====================
add_executable(firmware.elf
    ${SOURCES}
    ${FREERTOS_KERNEL_SOURCES}
)

target_include_directories(firmware.elf PRIVATE
    ${INCLUDE_DIR}
    ${FREERTOS_DIR}/include
    ${FREERTOS_DIR}/portable/GCC/ARM_CM4F
)

# ==================== LINK SCRIPT ====================
set_target_properties(firmware.elf PROPERTIES
    LINK_FLAGS "-T${CMAKE_SOURCE_DIR}/linker/FC2800137.cmd"
)

# ==================== BUILD OUTPUT ====================
add_custom_command(TARGET firmware.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:firmware.elf> ${OUTPUT_DIR}/firmware.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:firmware.elf> ${OUTPUT_DIR}/firmware.bin
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:firmware.elf>
    COMMENT "Building HEX and BIN files"
)

# ==================== INSTALL ====================
install(FILES ${OUTPUT_DIR}/firmware.hex DESTINATION bin)
install(FILES ${OUTPUT_DIR}/firmware.bin DESTINATION bin)
