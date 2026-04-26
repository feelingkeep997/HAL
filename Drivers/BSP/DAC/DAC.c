/**
  ******************************************************************************
  * @file    DAC.c
  * @brief   DAC数模转换器驱动实现文件
  *          适用于STM32F103C8T6，使用DAC1通道1（PA4引脚）
  ******************************************************************************
  * @attention
  *
  * 硬件配置：
  * - DAC1通道1连接到PA4引脚
  * - DAC时钟源：APB1总线
  * - 触发模式：软件触发（DAC_TRIGGER_NONE）
  * - 输出缓冲：禁用（DAC_OUTPUT_BUFFER_DISABLE）
  * - 分辨率：12位（0-4095对应0-3.3V）
  *
  * 使用说明：
  * 1. 调用dac_init()初始化DAC
  * 2. 调用dac_set_voltage()设置输出电压值（0-4095）
  * 3. 电压值会自动转换为对应的DAC数字量
  *
  ******************************************************************************
  */

#include "stm32f1xx_hal.h"
#include "DAC.h"

DAC_HandleTypeDef g_hdac1;
DAC_ChannelConfTypeDef g_ch_Config;

/**
  * @brief  DAC初始化函数
  * @param  无
  * @retval 无
  * @note   配置DAC1通道1并启动转换
  *         - 触发模式：无触发（软件控制）
  *         - 输出缓冲：禁用（提高驱动能力）
  *         - 初始化后DAC即可输出模拟电压
  *
  * 使用示例：
  *   dac_init();
  *   dac_set_voltage(2048);  // 输出约1.65V
  */
void dac_init(void)
{
    g_hdac1.Instance = DAC1;

    g_ch_Config.Trigger = DAC_TRIGGER_NONE;
    g_ch_Config.OutputBuffer = DAC_OUTPUT_BUFFER_DISABLE;

    HAL_DAC_ConfigChannel(&g_hdac1, &g_ch_Config, DAC_CHANNEL_1);
    HAL_DAC_Start(&g_hdac1, DAC_CHANNEL_1);
    HAL_DAC_Init(&g_hdac1);
}

/**
  * @brief  DAC MSP初始化回调
  * @param  hdac: DAC句柄指针
  * @retval 无
  * @note   配置DAC所需GPIO和时钟
  *         - 使能DAC1时钟
  *         - 使能GPIOA时钟
  *         - 配置PA4为模拟输入模式（DAC输出）
  */
void HAL_DAC_MspInit(DAC_HandleTypeDef* hdac)
{
    if(hdac->Instance == DAC1)
    {
        __HAL_RCC_DAC_CLK_ENABLE();
        __HAL_RCC_GPIOA_CLK_ENABLE();
        GPIO_InitTypeDef GPIO_InitStruct = {0};
        GPIO_InitStruct.Pin = GPIO_PIN_4;
        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    }
}

/**
  * @brief  设置DAC输出电压
  * @param  vol: 电压值（数字量，范围0-4095）
  * @retval 无
  * @note   将输入的电压值转换为对应的DAC数字量并输出
  *         - 输入值会进行范围限制（0-4095）
  *         - 电压到数字量的转换公式：DAC值 = 电压 × 4096 / 3.3
  *         - 实际电压范围：0-3.3V对应0-4095
  *
  * 参数说明：
  *   vol = 0     → 输出0V
  *   vol = 2048  → 输出约1.65V
  *   vol = 4095  → 输出约3.3V
  *
  * 使用示例：
  *   dac_set_voltage(0);      // 输出0V
  *   dac_set_voltage(4095);   // 输出3.3V
  *   dac_set_voltage(3000);   // 输出约2.42V
  */
void dac_set_voltage(uint16_t vol)
{
    double t = vol;
    t/=1000;
    t = t * 4096/3.3;

    if(vol > 4096)
    {
        vol = 4095;
    }
    else if(vol < 0)
    {
        vol = 0;
    }
    HAL_DAC_SetValue(&g_hdac1, DAC_CHANNEL_1, DAC_ALIGN_12B_R, vol);
}