/*
 * Startup Code for TMS320F280137
 * C28x startup initialization
 */

#include <stdint.h>

/* External declarations */
extern int main(void);
extern void vPortEnterCritical(void);
extern void vPortExitCritical(void);

/* ==================== MEMORY SECTIONS ==================== */

/* Defined in linker script */
extern uint32_t __data_start__, __data_end__, __data_load__;
extern uint32_t __bss_start__, __bss_end__;
extern uint32_t __stack_start__, __stack_end__;

/* ==================== STARTUP CODE ==================== */

__attribute__((section(".vectors")))
void startup_hook(void)
{
    /* Initialize stack pointer (done by bootloader typically) */
    
    /* Copy initialized data from flash to RAM */
    uint32_t *src = &__data_load__;
    uint32_t *dest = &__data_start__;
    while(dest < &__data_end__)
    {
        *dest++ = *src++;
    }
    
    /* Initialize BSS section to zero */
    dest = &__bss_start__;
    while(dest < &__bss_end__)
    {
        *dest++ = 0;
    }
    
    /* Call main */
    main();
    
    /* Should not return */
    while(1);
}
