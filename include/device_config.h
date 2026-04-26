/*
 * Device Configuration Header
 * TI LaunchPad FC2800137 (TMS320F280137)
 */

#ifndef DEVICE_CONFIG_H
#define DEVICE_CONFIG_H

#include <stdint.h>
#include <stdbool.h>

/* ==================== CLOCK CONFIGURATION ==================== */

#define DEVICE_SYSCLK_FREQ          200000000UL /* 200 MHz */
#define DEVICE_LSPCLK_FREQ          (DEVICE_SYSCLK_FREQ / 4) /* 50 MHz */

/* ==================== UART CONFIGURATION ==================== */

#define UART0_BASE                  0x00021000
#define UART0_BAUDRATE              115200
#define UART0_FIFO_LEVEL            16

/* ==================== GPIO CONFIGURATION ==================== */

/* LED Pins on LAUNCHXL-F280137 */
#define LED1_PIN                    31  /* GPIO31 - Red LED */
#define LED2_PIN                    34  /* GPIO34 - Blue LED */

/* Button Pins */
#define BUTTON_PIN                  33  /* GPIO33 - Push Button */

/* ==================== TIMER CONFIGURATION ==================== */

#define TIMER0_BASE                 0x00000C00
#define TIMER0_PERIOD               20000 /* 10ms at 200MHz */

/* ==================== PERIPHERAL CLOCKING ==================== */

#define ENABLE_UART0_CLOCK()        { SYSCTL_enablePeripheral(SYSCTL_PERIPH_CLK_UART0); }
#define ENABLE_GPIO_CLOCK()         { SYSCTL_enablePeripheral(SYSCTL_PERIPH_CLK_GPIOA); }
#define ENABLE_TIMER0_CLOCK()       { SYSCTL_enablePeripheral(SYSCTL_PERIPH_CLK_TIMER0); }

/* ==================== FUNCTION DECLARATIONS ==================== */

void device_init(void);
void clock_init(void);
void uart_init(void);
void gpio_init(void);
void timer_init(void);

#endif /* DEVICE_CONFIG_H */
