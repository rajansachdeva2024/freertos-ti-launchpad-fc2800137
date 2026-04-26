# FreeRTOS Setup and Build Guide for TI LaunchPad FC2800137

## Prerequisites

Before you start, ensure you have the following installed:

1. **TI Code Composer Studio (CCS)** v12.0 or later
   - Download from: https://www.ti.com/tool/CCSTUDIO
   - This includes the C2000 compiler and debugger

2. **C2000Ware** (Peripheral Driver Library)
   - Download from TI's website or GitHub
   - Contains device drivers and header files

3. **FreeRTOS Kernel**
   - Download from: https://github.com/FreeRTOS/FreeRTOS-Kernel

4. **CMake** (Optional, for command-line builds)
   - Download from: https://cmake.org

5. **Git** for version control
   - Download from: https://git-scm.com

## Project Setup

### Step 1: Clone the Repository

```bash
git clone https://github.com/rajansachdeva2024/freertos-ti-launchpad-fc2800137.git
cd freertos-ti-launchpad-fc2800137
```

### Step 2: Download Dependencies

#### Option A: Using Git Submodules

```bash
git submodule add https://github.com/FreeRTOS/FreeRTOS-Kernel.git freertos
git submodule init
git submodule update
```

#### Option B: Manual Download

```bash
# Download FreeRTOS
git clone https://github.com/FreeRTOS/FreeRTOS-Kernel.git freertos

# Download C2000Ware
git clone https://github.com/TexasInstruments/c2000ware_libraries.git
```

### Step 3: Create Build Directory

```bash
mkdir build
cd build
```

## Building the Project

### Option 1: Using TI Code Composer Studio (Recommended)

1. Open Code Composer Studio
2. Go to **File → New → Code Composer Project**
3. Select:
   - Device: TMS320F280137
   - Connection: LAUNCHXL-F280137
   - Compiler: TI C2000 Compiler
4. Link the project source files:
   - Add source files from `src/`
   - Add include paths from `include/`
   - Add FreeRTOS kernel files from `freertos/`
5. Configure FreeRTOSConfig.h path in the project settings
6. Build: **Project → Build Project** (Ctrl+B)

### Option 2: Using CMake (Command Line)

```bash
# From the build directory
cmake -DCMAKE_TOOLCHAIN_FILE=../cmake/ti_toolchain.cmake ..
make
```

### Option 3: Manual Compilation

```bash
# Compile source files
cl2000 -v28 -ml -mt --cla_support=cla1 --float_support=fpu32 -O2 \
    -I../include \
    -I../freertos/include \
    -I../freertos/portable/GCC/ARM_CM4F \
    -c ../src/main.c -o main.obj

# (Repeat for other .c files)

# Link
cl2000 -z ../linker/FC2800137.cmd main.obj app_tasks.obj ... -o firmware.out
```

## Programming the Device

### Using Code Composer Studio

1. Connect LaunchPad to your computer via USB
2. In CCS, right-click the project → **Debug As → Code Composer Debug Session**
3. Click **Resume** (F8) to run, or use breakpoints for debugging

### Using Command Line

```bash
# Flash using the CCS command-line tool
ccxml -device TMS320F280137 -connection usb firmware.out
```

### Using xdotool or xdsutils

```bash
# Program flash memory
xdotool -device TMS320F280137 -f firmware.out
```

## Configuration

### FreeRTOS Configuration (include/FreeRTOSConfig.h)

Key settings to adjust:

```c
#define configTICK_RATE_HZ              1000  /* Task tick rate in Hz */
#define configMAX_PRIORITIES            5     /* Number of priority levels */
#define configMINIMAL_STACK_SIZE        256   /* Minimum stack size in words */
#define configTOTAL_HEAP_SIZE           16384 /* Total heap size in bytes */
```

### Device Configuration (include/device_config.h)

Adjust for your setup:

```c
#define DEVICE_SYSCLK_FREQ              200000000UL  /* System clock in Hz */
#define UART0_BAUDRATE                  115200       /* UART baud rate */
```

## Debugging

### Serial Output

Connect to the board's UART0 (USB port) with a terminal at 115200 baud:

```bash
# Linux/Mac
screen /dev/ttyUSB0 115200

# Or using minicom
minicom -D /dev/ttyUSB0 -b 115200

# Windows
# Use PuTTY or similar, COM port at 115200 baud
```

### Code Composer Studio Debugger

1. Set breakpoints in the code
2. Right-click project → **Debug As → Code Composer Debug Session**
3. Use the **Debug** perspective to step through code
4. View variables in the **Variables** window

### Common Issues

| Issue | Solution |
|-------|----------|
| "Device not found" | Check USB connection, CCS drivers installed |
| Build errors with FreeRTOS | Verify FreeRTOS path in include directories |
| Stack overflow | Increase `configMINIMAL_STACK_SIZE` in FreeRTOSConfig.h |
| Heap exhaustion | Reduce `configTOTAL_HEAP_SIZE` or optimize task allocation |
| UART not working | Ensure UART pins are GPIO31/32 configured correctly |

## Project Structure Details

```
.
├── src/
│   ├── main.c              # Entry point, device init
│   ├── app_tasks.c         # Task implementations
│   ├── device_config.c     # Device initialization
│   └── startup.c           # Startup/bootloader code
├── include/
│   ├── FreeRTOSConfig.h    # FreeRTOS configuration
│   ├── device_config.h     # Device definitions
│   └── app_tasks.h         # Task declarations
├── drivers/                # Peripheral drivers (to implement)
├── freertos/               # FreeRTOS kernel (external)
├── linker/                 # Linker scripts
├── cmake/                  # Build configuration
└── docs/                   # Documentation
```

## Next Steps

1. **Implement GPIO Driver**: Add LED control in `drivers/gpio_driver.c`
2. **Implement UART Driver**: Add serial communication in `drivers/uart_driver.c`
3. **Add More Tasks**: Create application-specific tasks in `src/app_tasks.c`
4. **Optimize Performance**: Profile and optimize for your use case
5. **Low Power Modes**: Implement sleep/wake routines

## References

- [FreeRTOS Official Documentation](https://www.freertos.org)
- [TMS320F280137 Datasheet](https://www.ti.com/lit/ds/symlink/tms320f280137.pdf)
- [F280137 LaunchPad User Guide](https://www.ti.com/lit/ug/spruic6/spruic6.pdf)
- [C2000Ware Documentation](https://www.ti.com/tool/C2000WARE)
- [TI Code Composer Studio User Guide](https://www.ti.com/tool/CCSTUDIO)

## Support

For issues:
1. Check the troubleshooting section above
2. Review FreeRTOS documentation
3. Consult TI's developer forums
4. Post issues to this repository

## License

FreeRTOS is licensed under the MIT License. See the FreeRTOS repository for details.
This project structure is provided as-is for educational purposes.
