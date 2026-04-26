/**
  ******************************************************************************
  * @file    ADC.h
  * @brief   ADC模数转换器驱动头文件（DMA版本）
  *          适用于STM32F103C8T6，使用ADC1通道1（PA1引脚）
  ******************************************************************************
  * @attention
  *
  * 硬件配置：
  * - ADC1通道1连接到PA1引脚
  * - ADC时钟源：PCLK2（APB2总线）
  * - 采样时间：239.5个ADC时钟周期
  * - 转换模式：连续转换、软件触发、右对齐
  * - 分辨率：12位（0-4095）
  * - DMA1通道1用于ADC数据传输
  *
  ******************************************************************************
  */

#ifndef __ADC_H
#define __ADC_H

#include "stm32f1xx_hal.h"

/* ADC外设声明 -----------------------------------------------------------*/
extern ADC_HandleTypeDef g_hadc1;
extern DMA_HandleTypeDef g_hdma_adc1;
extern uint8_t g_adc_dma_sta;

/* 函数声明 ---------------------------------------------------------------*/
/**
  * @brief  ADC DMA初始化函数
  * @param  mar: 内存地址（DMA传输的目标缓冲区地址）
  * @retval 无
  * @note   配置ADC1和DMA1通道1，实现外设到内存的自动数据传输
  */
void adc_dma_init(uint32_t mar);

/**
  * @brief  ADC MSP初始化回调
  * @param  hadc: ADC句柄指针
  * @retval 无
  * @note   配置GPIOA时钟和PA1为模拟输入模式
  */
void HAL_ADC_MspInit(ADC_HandleTypeDef* hadc);

/**
  * @brief  使能ADC DMA传输
  * @param  length: DMA传输数据长度
  * @retval 无
  * @note   重新配置DMA通道1并启动ADC+DMA传输
  */
void adc_dma_enable_transfer(uint16_t length);

#endif /* __ADC_H */
