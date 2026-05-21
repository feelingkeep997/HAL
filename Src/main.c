#include "main.h"
#include "gpio.h"
#include <math.h>
#include <stdio.h>
#include "../Drivers/BSP/LED/LED.h"
#include "../Drivers/BSP/KEY/KEY.h"
#include "../Drivers/BSP/EXTI/EXTI.h"
#include "../Drivers/BSP/OLED/OLED.h"
#include "../Drivers/BSP/PWM/PWM.h"
#include "./SYSTEM/delay/delay.h"
#include "../Drivers/BSP/TIMER/btim.h"
#include "./SYSTEM/usart/usart.h"

#include "freertos_demo.h"
void SystemClock_Config(void);

int main(void)
{
  HAL_Init();
  SystemClock_Config();
  delay_init(72);
  usart_init(115200);

  led_init();
  exti_init();

 
	OLED_Init();


  freertos_demo();

  while (1)
  {
  }
}

void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

void Error_Handler(void)
{
  __disable_irq();
  while (1)
  {
  }
}
