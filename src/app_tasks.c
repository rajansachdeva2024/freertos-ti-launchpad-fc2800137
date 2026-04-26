/*
 * Application Tasks Implementation
 */

#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include "device_config.h"
#include "app_tasks.h"

/* ==================== TASK IMPLEMENTATIONS ==================== */

/**
 * Blink LED Task
 * Toggles LED at regular intervals
 */
void vBlinkLedTask(void *pvParameters)
{
    (void) pvParameters;
    
    TickType_t xLastWakeTime = xTaskGetTickCount();
    uint32_t toggle_count = 0;
    
    printf("[BlinkTask] Started\n");
    
    while(1)
    {
        /* Toggle LED */
        /* gpio_toggle(LED1_PIN); */ /* Uncomment when GPIO driver ready */
        
        toggle_count++;
        
        if(toggle_count % 10 == 0)
        {
            printf("[BlinkTask] Toggled %lu times\n", toggle_count);
        }
        
        /* Wait 500ms */
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(500));
    }
}

/**
 * UART Echo Task
 * Receives data from UART and echoes it back
 */
void vUartEchoTask(void *pvParameters)
{
    (void) pvParameters;
    
    uint8_t rx_data;
    static uint32_t bytes_received = 0;
    
    printf("[UartTask] Started - Ready for input\n");
    
    while(1)
    {
        /* Check if data available on UART */
        /* if(uart_available()) */ /* Uncomment when UART driver ready */
        /* { */
        /*     rx_data = uart_read(); */
        /*     uart_write(rx_data); */
        /*     bytes_received++; */
        /* } */
        
        /* Yield to other tasks */
        taskYIELD();
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

/**
 * System Monitor Task
 * Prints system statistics
 */
void vSystemMonitorTask(void *pvParameters)
{
    (void) pvParameters;
    
    printf("[MonitorTask] Started\n");
    
    while(1)
    {
        printf("\n=== System Status ===\n");
        printf("Uptime: %lu ticks\n", xTaskGetTickCount());
        printf("Heap Free: %u bytes\n", xPortGetFreeHeapSize());
        printf("Active Tasks: %lu\n", uxTaskGetNumberOfTasks());
        printf("=====================\n\n");
        
        /* Monitor every 5 seconds */
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}

/* ==================== TASK CREATION ==================== */

void vApplicationTasksCreate(void)
{
    printf("Creating application tasks...\n");
    
    /* Create Blink LED Task */
    xTaskCreate(
        vBlinkLedTask,
        "BlinkTask",
        TASK_STACK_SIZE_BLINK,
        NULL,
        TASK_PRIORITY_BLINK,
        NULL
    );
    
    /* Create UART Echo Task */
    xTaskCreate(
        vUartEchoTask,
        "UartTask",
        TASK_STACK_SIZE_UART,
        NULL,
        TASK_PRIORITY_UART,
        NULL
    );
    
    /* Create System Monitor Task */
    xTaskCreate(
        vSystemMonitorTask,
        "MonitorTask",
        TASK_STACK_SIZE_MONITOR,
        NULL,
        TASK_PRIORITY_MONITOR,
        NULL
    );
    
    printf("Tasks created successfully\n");
}
