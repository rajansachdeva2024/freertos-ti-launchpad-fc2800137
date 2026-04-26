/*
 * Main Application Entry Point
 * FreeRTOS on TI LaunchPad FC2800137
 */

#include <stdio.h>
#include <string.h>
#include "FreeRTOS.h"
#include "task.h"
#include "device_config.h"
#include "app_tasks.h"

/* Default assert and warning areas. */
#define __TMS320C28XX__
#define CPU1   1

/* ==================== MAIN FUNCTION ==================== */

int main(void)
{
    /* Initialize device hardware */
    device_init();
    
    /* Initialize UART for debug output */
    uart_init();
    printf("\n\nFreeRTOS Starting...\n");
    printf("System Clock: %lu Hz\n", DEVICE_SYSCLK_FREQ);
    printf("Tick Rate: 1000 Hz\n\n");
    
    /* Create application tasks */
    vApplicationTasksCreate();
    
    printf("Scheduler starting...\n\n");
    fflush(stdout);
    
    /* Start the FreeRTOS scheduler */
    vTaskStartScheduler();
    
    /* Should never reach here unless scheduler fails */
    printf("ERROR: Scheduler failed to start!\n");
    while(1);
    
    return 0;
}

/* ==================== HOOK FUNCTIONS ==================== */

void vAssertCalled(const char *pcFile, uint32_t ulLine)
{
    printf("Assert called at %s:%lu\n", pcFile, ulLine);
    taskDISABLE_INTERRUPTS();
    for(;;);
}

void vApplicationIdleHook(void)
{
    /* This is where you can put the CPU into low power mode */
}

void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    printf("Stack overflow in task: %s\n", pcTaskName);
    taskDISABLE_INTERRUPTS();
    for(;;);
}

void vApplicationMallocFailedHook(void)
{
    printf("Malloc failed!\n");
    taskDISABLE_INTERRUPTS();
    for(;;);
}
