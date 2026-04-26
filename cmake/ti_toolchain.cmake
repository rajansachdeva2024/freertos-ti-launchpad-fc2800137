# TI C2000 Toolchain File for CMake
# Adjust paths based on your TI Code Composer Studio installation

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR TMS320C28x)

# ==================== TOOLCHAIN SETTINGS ====================

# C Compiler
set(CMAKE_C_COMPILER "cl2000" CACHE FILEPATH "C Compiler")
set(CMAKE_C_COMPILER_ID "TI")

# Assembler
set(CMAKE_ASM_COMPILER "cl2000" CACHE FILEPATH "Assembler")
set(CMAKE_ASM_COMPILER_ID "TI")

# Linker
set(CMAKE_LINKER "cl2000" CACHE FILEPATH "Linker")

# ==================== COMPILER FLAGS ====================

set(CMAKE_C_FLAGS "-v28 -ml -mt --cla_support=cla1")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} --float_support=fpu32 -O2")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} --diag_warning=225")

set(CMAKE_EXE_LINKER_FLAGS "--abi=eabi")

# ==================== SEARCH PATHS ====================

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)

# ==================== FILE EXTENSIONS ====================

set(CMAKE_C_OUTPUT_EXTENSION ".obj")
set(CMAKE_EXECUTABLE_SUFFIX ".out")
