/**
 ****************************************************************************************************
 * @file        freertos_demo.c
 * @brief       FreeRTOS demo for STM32F103C8T6
 ****************************************************************************************************
 */

#include "freertos_demo.h"
#include "./SYSTEM/usart/usart.h"
#include "./BSP/LED/LED.h"
#include "./BSP/OLED/OLED.h"
/*FreeRTOS*********************************************************************************************/
#include "FreeRTOS.h"
#include "task.h"

/******************************************************************************************************/
/*FreeRTOS task config */

#define START_TASK_PRIO 1
#define START_STK_SIZE  128
TaskHandle_t            StartTask_Handler;
void start_task(void *pvParameters);

#define TASK1_PRIO      2
#define TASK1_STK_SIZE  128
TaskHandle_t            Task1Task_Handler;
void task1(void *pvParameters);

#define TASK2_PRIO      3
#define TASK2_STK_SIZE  128
TaskHandle_t            Task2Task_Handler;
void task2(void *pvParameters);

/******************************************************************************************************/

void freertos_demo(void)
{
    xTaskCreate((TaskFunction_t )start_task,
                (const char*    )"start_task",
                (uint16_t       )START_STK_SIZE,
                (void*          )NULL,
                (UBaseType_t    )START_TASK_PRIO,
                (TaskHandle_t*  )&StartTask_Handler);
    vTaskStartScheduler();
}

void start_task(void *pvParameters)
{
    taskENTER_CRITICAL();
    xTaskCreate((TaskFunction_t )task1,
                (const char*    )"task1",
                (uint16_t       )TASK1_STK_SIZE,
                (void*          )NULL,
                (UBaseType_t    )TASK1_PRIO,
                (TaskHandle_t*  )&Task1Task_Handler);
    xTaskCreate((TaskFunction_t )task2,
                (const char*    )"task2",
                (uint16_t       )TASK2_STK_SIZE,
                (void*          )NULL,
                (UBaseType_t    )TASK2_PRIO,
                (TaskHandle_t*  )&Task2Task_Handler);
    vTaskDelete(StartTask_Handler);
    taskEXIT_CRITICAL();
}

/**
 * @brief       task1 - PA2 LED toggle every 500ms
 */
void task1(void *pvParameters)
{
    while(1)
    {
        led1_toggle();
		
			   if (HAL_GPIO_ReadPin(LED2_GPIO_Port, LED2_Pin) == GPIO_PIN_RESET)
        {
            	OLED_ShowString(1, 1, "cwh");
        }
        else
        {
            OLED_ShowString(1, 1, "    ");
        }
			
			
        vTaskDelay(5000);
    }
}

/**
 * @brief       task2 - PB0 LED toggle + OLED display
 */
void task2(void *pvParameters)
{
    while(1)
    {
        led2_toggle();
        if (HAL_GPIO_ReadPin(LED2_GPIO_Port, LED2_Pin) == GPIO_PIN_RESET)
        {
            OLED_ShowString(3, 1, "zyq");
        }
        else
        {
            OLED_ShowString(3, 1, "    ");
        }
        vTaskDelay(500);
    }
}
