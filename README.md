# FreeRTOS Project for TI LaunchPad FC2800137

This project implements FreeRTOS on the Texas Instruments LaunchXL-F280137 microcontroller board.

## Hardware
- **Board**: LAUNCHXL-F280137 (FC2800137)
- **MCU**: TMS320F280137 (C28x DSP/MCU)
- **Clock**: 200 MHz
- **RAM**: 68 KB on-chip SRAM
- **Flash**: 256 KB on-chip Flash

## Project Structure

```
.
├── src/
│   ├── main.c                 # Main application entry point
│   ├── app_tasks.c            # Application task definitions
│   └── startup.c              # Startup code
├── include/
│   ├── FreeRTOSConfig.h        # FreeRTOS configuration
│   ├── device_config.h         # Device-specific configuration
│   └── app_tasks.h             # Task definitions header
├── drivers/
│   ├── uart_driver.c           # UART driver
│   ├── gpio_driver.c           # GPIO driver
│   └── clock_config.c          # Clock configuration
├── freertos/
│   └── [FreeRTOS kernel source] # Download from freertos.org
├── linker/
│   └── FC2800137.cmd           # Linker script
├── cmake/
│   └── CMakeLists.txt          # Build configuration
└── docs/
    └── setup_guide.md          # Setup and build instructions
```

## Prerequisites

1. **TI Code Composer Studio (CCS)** - Download from TI's website
2. **C2000Ware** - TI's peripheral drivers and utilities
3. **FreeRTOS** - Download from https://freertos.org
4. **ARM GCC Toolchain** or **TI C2000 Compiler**

## Quick Start

### 1. Clone Dependencies
```bash
# Download FreeRTOS
git clone https://github.com/FreeRTOS/FreeRTOS-Kernel.git freertos

# Download C2000Ware (via TI website or git)
git clone https://github.com/TexasInstruments/c2000ware_libraries.git
```

### 2. Build Project
```bash
cd build
cmake -DCMAKE_TOOLCHAIN_FILE=../cmake/ti_toolchain.cmake ..
make
```

### 3. Program Device
Use TI Code Composer Studio or command-line flasher:
```bash
cc3200prog build/output.hex
```

## Configuration Files

- **FreeRTOSConfig.h** - Configure task stack sizes, tick rate, heap size
- **device_config.h** - Clock, peripheral initialization settings
- **linker script** - Memory layout for F280137

## Key Features Included

- ✅ FreeRTOS kernel integration
- ✅ UART communication for debugging
- ✅ GPIO control
- ✅ Clock configuration (200 MHz)
- ✅ Memory management
- ✅ Example tasks (blink LED, UART echo)

## Development Notes

- The F280137 uses a 28-bit CPU architecture (C28x)
- Timer interrupts handle FreeRTOS tick
- UART0 used for serial debugging (115200 baud)
- Heap size should be configured in FreeRTOSConfig.h

## References

- [FreeRTOS Documentation](https://www.freertos.org)
- [TI C2000 Documentation](https://www.ti.com/tool/LAUNCHXL-F280137)
- [F280137 Datasheet](https://www.ti.com/lit/ds/symlink/tms320f280137.pdf)

## License

FreeRTOS is licensed under the MIT License. See FreeRTOS documentation for details.
