#include "stm32f1xx_hal.h"
#include "DMA.h"

DMA_HandleTypeDef g_hdma;
uint32_t g_start_dma_buf1[1024] = {0x01, 0x02, 0x03, 0x04, 0x05};
uint32_t g_receive_dma_buf2[1024];

void dma_init(void)
{
    __HAL_RCC_DMA1_CLK_ENABLE();

    g_hdma.Instance = DMA1_Channel1;

    g_hdma.Init.Direction = DMA_MEMORY_TO_MEMORY;
    g_hdma.Init.MemDataAlignment = DMA_MDATAALIGN_WORD;
    g_hdma.Init.MemInc = DMA_MINC_ENABLE;
    g_hdma.Init.Mode = DMA_NORMAL;
    g_hdma.Init.PeriphDataAlignment = DMA_PDATAALIGN_WORD;
    g_hdma.Init.PeriphInc = DMA_PINC_ENABLE;
    g_hdma.Init.Priority = DMA_PRIORITY_HIGH;

    HAL_DMA_Init(&g_hdma);
}

void dma_enable_transfer(uint16_t length)
{
    HAL_DMA_Start(&g_hdma, (uint32_t)g_start_dma_buf1, (uint32_t)g_receive_dma_buf2, length);
}

void dma_wait_complete(void)
{
    while ((DMA1->ISR & DMA_FLAG_TC1) == RESET);
    DMA1->IFCR = DMA_FLAG_TC1;
}