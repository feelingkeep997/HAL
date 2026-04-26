/**
  ******************************************************************************
  * @file    DMA.c
  * @brief   DMA直接内存访问驱动实现文件
  *          适用于STM32F103C8T6，使用DMA1通道1实现内存到内存数据传输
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

#include "stm32f1xx_hal.h"
#include "DMA.h"

/* DMA句柄定义 -----------------------------------------------------------*/
DMA_HandleTypeDef g_hdma;

/* DMA传输缓冲区定义 -----------------------------------------------------*/
uint32_t g_start_dma_buf1[1024] = {0x01, 0x02, 0x03, 0x04, 0x05};  /* 源数据缓冲区 */
uint32_t g_receive_dma_buf2[1024];                                 /* 目标数据缓冲区 */

/**
  * @brief  DMA初始化函数
  * @param  无
  * @retval 无
  * @note   配置DMA1通道1为内存到内存传输模式
  *         - 传输方向：内存到内存
  *         - 数据对齐：32位字对齐
  *         - 地址递增：源和目标地址均递增
  *         - 传输模式：普通模式（单次传输）
  *         - 优先级：高优先级
  */
void dma_init(void)
{
    /* 使能DMA1时钟（AHB总线外设） */
    __HAL_RCC_DMA1_CLK_ENABLE();

    /* 配置DMA1通道1（通用通道） */
    g_hdma.Instance = DMA1_Channel1;

    /* 配置DMA传输参数 */
    g_hdma.Init.Direction = DMA_MEMORY_TO_MEMORY;        /* 内存到内存传输 */
    g_hdma.Init.MemDataAlignment = DMA_MDATAALIGN_WORD;  /* 内存数据32位对齐 */
    g_hdma.Init.MemInc = DMA_MINC_ENABLE;                /* 内存地址递增 */
    g_hdma.Init.Mode = DMA_NORMAL;                       /* 普通模式（传输完成后停止） */
    g_hdma.Init.PeriphDataAlignment = DMA_PDATAALIGN_WORD; /* 外设数据32位对齐 */
    g_hdma.Init.PeriphInc = DMA_PINC_ENABLE;             /* 外设地址递增 */
    g_hdma.Init.Priority = DMA_PRIORITY_HIGH;            /* 高传输优先级 */

    /* 初始化DMA通道 */
    HAL_DMA_Init(&g_hdma);
}

/**
  * @brief  启动DMA传输
  * @param  length: 传输数据长度（单位：32位字）
  * @retval 无
  * @note   启动DMA从源缓冲区传输数据到目标缓冲区
  *         - 源地址：g_start_dma_buf1
  *         - 目标地址：g_receive_dma_buf2
  *         - 传输长度：length个32位字
  */
void dma_enable_transfer(uint16_t length)
{
    /* 启动DMA传输：源缓冲区 → 目标缓冲区 */
    HAL_DMA_Start(&g_hdma, (uint32_t)g_start_dma_buf1, (uint32_t)g_receive_dma_buf2, length);
}

/**
  * @brief  等待DMA传输完成
  * @param  无
  * @retval 无
  * @note   轮询等待DMA传输完成标志位
  *         - 轮询DMA1_ISR寄存器的TC1标志位
  *         - 传输完成后清除标志位
  */
void dma_wait_complete(void)
{
    /* 轮询等待DMA传输完成标志位（TC1） */
    while ((DMA1->ISR & DMA_FLAG_TC1) == RESET);
    
    /* 清除传输完成标志位 */
    DMA1->IFCR = DMA_FLAG_TC1;
}