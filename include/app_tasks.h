/*
 * Application Tasks Header
 */

#ifndef APP_TASKS_H
#define APP_TASKS_H

#include "FreeRTOS.h"
#include "task.h"

/* ==================== TASK PRIORITIES ==================== */

#define TASK_PRIORITY_BLINK     ( tskIDLE_PRIORITY + 2 )
#define TASK_PRIORITY_UART      ( tskIDLE_PRIORITY + 1 )
#define TASK_PRIORITY_MONITOR   ( tskIDLE_PRIORITY + 3 )

/* ==================== TASK STACK SIZES ==================== */

#define TASK_STACK_SIZE_BLINK   ( configMINIMAL_STACK_SIZE * 2 )
#define TASK_STACK_SIZE_UART    ( configMINIMAL_STACK_SIZE * 2 )
#define TASK_STACK_SIZE_MONITOR ( configMINIMAL_STACK_SIZE * 3 )

/* ==================== TASK DECLARATIONS ==================== */

void vBlinkLedTask(void *pvParameters);
void vUartEchoTask(void *pvParameters);
void vSystemMonitorTask(void *pvParameters);

/* ==================== INITIALIZATION ==================== */

void vApplicationTasksCreate(void);

#endif /* APP_TASKS_H */
