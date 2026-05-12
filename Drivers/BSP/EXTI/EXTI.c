/**
  ******************************************************************************
  * @文件    EXTI.c
  * @简介   外部中断/事件控制器驱动实现文件
  *          适用于STM32F103C8T6，使用EXTI3线（PA3引脚）
  *          按键触发中断，通过回调函数控制LED开关
  ******************************************************************************
  * @注意
  *
  * 硬件配置：
  * - EXTI3连接到PA3引脚（上拉输入模式）
  * - 触发方式：双边沿触发（上升沿和下降沿均可触发中断）
  * - 中断优先级：抢占优先级1，子优先级0
  * - 外部中断线3映射到GPIOA的Pin 3
  *
  * 使用说明：
  * 1. 调用 exti_init() 初始化EXTI和GPIO
  * 2. 按键按下/松开时触发EXTI3中断
  * 3. HAL_GPIO_EXTI_Callback 回调函数中处理按键逻辑
  * 4. 按下点亮LED，松开熄灭LED
  *
  ******************************************************************************
  */

#include "stm32f1xx_hal.h"
#include "EXTI.h"
#include "../LED/LED.h"

/**
  * @简介  外部中断初始化函数
  * @参数  无
  * @返回值 无
  * @注意   配置PA3为外部中断模式，双边沿触发，内部上拉
  *         - GPIO模式：外部中断，双边沿触发
  *         - 上拉电阻使能（默认高电平）
  *         - 中断优先级分组：抢占优先级1，子优先级0
  *
  * 硬件连接：
  *   PA3 <--- 按键 ---> GND
  *   默认状态：PA3 = 高电平（上拉）
  *   按下按键：PA3 = 低电平
  */
void exti_init(void)
{
    GPIO_InitTypeDef gpio_init_struct;

    __HAL_RCC_GPIOA_CLK_ENABLE();

    gpio_init_struct.Pin = GPIO_PIN_3;
    gpio_init_struct.Mode = GPIO_MODE_IT_RISING_FALLING;
    gpio_init_struct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOA, &gpio_init_struct);

    HAL_NVIC_SetPriority(EXTI3_IRQn, 1, 0);
    HAL_NVIC_EnableIRQ(EXTI3_IRQn);
}

/**
  * @简介  EXTI3中断服务函数
  * @参数  无
  * @返回值 无
  * @注意   由启动文件的中断向量表调用
  *         调用HAL库公共中断处理函数进行中断源的清除和回调
  */
void EXTI3_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_3);
}

/**
  * @简介  EXTI中断回调函数
  * @参数  GPIO_Pin: 触发中断的引脚编号
  * @返回值 无
  * @注意   由HAL_GPIO_EXTI_IRQHandler在清除中断标志后调用
  *         通过读取引脚电平判断按键状态：
  *         - RESET（低电平）：按键按下，打开LED
  *         - SET（高电平）：按键松开，关闭LED
  *
  * 时序说明：
  *   按键按下 -> 下降沿触发 -> ReadPin = RESET -> led_Open()
  *   按键松开 -> 上升沿触发 -> ReadPin = SET   -> led_close()
  */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if(GPIO_Pin == GPIO_PIN_3)
    {
        if(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_3) == GPIO_PIN_RESET)
        {
            led_Open();
        }
        else
        {
            led_close();
        }
    }
}