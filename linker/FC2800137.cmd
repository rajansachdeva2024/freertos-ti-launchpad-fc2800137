/*
 * Linker Script for TMS320F280137
 * Memory layout configuration
 */

MEMORY
{
    /* Flash memory */
    FLASH_A         : origin = 0x080000, length = 0x03F000  /* 252 KB */
    FLASH_B         : origin = 0x0BF000, length = 0x001000  /* 4 KB */
    
    /* On-chip RAM */
    RAM_M0M1        : origin = 0x000000, length = 0x004000  /* 16 KB */
    RAM_D0          : origin = 0x00B000, length = 0x002000  /* 8 KB */
    RAM_D1          : origin = 0x00D000, length = 0x002000  /* 8 KB */
    RAM_LS0         : origin = 0x008000, length = 0x001000  /* 4 KB */
    RAM_LS1         : origin = 0x009000, length = 0x001000  /* 4 KB */
    
    /* Boot ROM */
    ROM             : origin = 0x3F8000, length = 0x008000  /* 32 KB */
}

SECTIONS
{
    /* Code section */
    .text : {
        KEEP(*(.vectors))
        *(.text)
        *(.text.*)
        *(.rodata)
        *(.rodata.*)
    } > FLASH_A
    
    /* Initialized data section */
    .data : AT(ADDR(.text) + SIZEOF(.text)) {
        *(.data)
        *(.data.*)
    } > RAM_M0M1
    
    /* Uninitialized data section (BSS) */
    .bss : {
        *(.bss)
        *(.bss.*)
        *(COMMON)
    } > RAM_M0M1
    
    /* Heap section */
    .heap (NOLOAD) : {
        . = ALIGN(4);
        __heap_start__ = .;
        . += 8K;  /* 8 KB heap */
        __heap_end__ = .;
    } > RAM_M0M1
    
    /* Stack section */
    .stack (NOLOAD) : {
        . = ALIGN(4);
        __stack_start__ = .;
        . += 4K;  /* 4 KB stack */
        __stack_end__ = .;
    } > RAM_D0
    
    /* Debug info (discarded in release builds) */
    .debug_info 0 (NOLOAD) : { *(.debug_info) }
    .debug_abbrev 0 (NOLOAD) : { *(.debug_abbrev) }
    .debug_line 0 (NOLOAD) : { *(.debug_line) }
    .debug_frame 0 (NOLOAD) : { *(.debug_frame) }
}
