/**
  ******************************************************************************
  * @file    DAC.h
  * @brief   DAC数模转换器驱动头文件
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
  ******************************************************************************
  */

#ifndef __DAC_H
#define __DAC_H

#include "stm32f1xx_hal.h"

/* DAC外设声明 -----------------------------------------------------------*/
extern DAC_HandleTypeDef g_hdac1;
extern DAC_ChannelConfTypeDef g_ch_Config;

/* 函数声明 ---------------------------------------------------------------*/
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
void dac_init(void);

/**
  * @brief  DAC MSP初始化回调
  * @param  hdac: DAC句柄指针
  * @retval 无
  * @note   配置DAC所需GPIO和时钟
  *         - 使能DAC1时钟
  *         - 使能GPIOA时钟
  *         - 配置PA4为模拟输入模式（DAC输出）
  */
void HAL_DAC_MspInit(DAC_HandleTypeDef* hdac);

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
void dac_set_voltage(uint16_t vol);

#endif /* __DAC_H */