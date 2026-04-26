/**
  ******************************************************************************
  * @file    DMA.h
  * @brief   DMA直接内存访问驱动头文件
  *          适用于STM32F103C8T6，提供DMA内存传输功能接口
  *          支持32位数据对齐，高优先级传输模式
  ******************************************************************************
  * @attention
  *
  * 硬件配置：
  * - DMA控制器：DMA1
  * - 通道：通道1（通用通道）
  * - 传输方向：内存到内存
  * - 数据宽度：32位（字对齐）
  * - 传输模式：普通模式（单次传输）
  * - 优先级：高优先级
  *
  * 使用说明：
  * 1. 调用dma_init()初始化DMA外设
  * 2. 调用dma_enable_transfer()启动DMA传输
  * 3. 调用dma_wait_complete()等待传输完成
  *
  ******************************************************************************
  */

#ifndef __DMA_H
#define __DMA_H

#include "stm32f1xx_hal.h"

/* DMA外设声明 -----------------------------------------------------------*/
extern DMA_HandleTypeDef g_hdma;

/* DMA传输缓冲区声明 -----------------------------------------------------*/
extern uint32_t g_start_dma_buf1[1024];  /* 源数据缓冲区 */
extern uint32_t g_receive_dma_buf2[1024]; /* 目标数据缓冲区 */

/* 函数声明 ---------------------------------------------------------------*/
/**
  * @brief  DMA初始化函数
  * @param  无
  * @retval 无
  * @note   配置DMA1通道1为内存到内存传输模式
  */
void dma_init(void);

/**
  * @brief  启动DMA传输
  * @param  length: 传输数据长度（单位：32位字）
  * @retval 无
  * @note   启动DMA从源缓冲区传输数据到目标缓冲区
  */
void dma_enable_transfer(uint16_t length);

/**
  * @brief  等待DMA传输完成
  * @param  无
  * @retval 无
  * @note   轮询等待DMA传输完成标志位
  */
void dma_wait_complete(void);

#endif /* __DMA_H */
