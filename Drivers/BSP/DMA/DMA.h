#ifndef __DMA_H
#define __DMA_H

#include "stm32f1xx_hal.h"

extern DMA_HandleTypeDef g_hdma;
extern uint32_t g_start_dma_buf1[1024];
extern uint32_t g_receive_dma_buf2[1024];

void dma_init(void);
void dma_enable_transfer(uint16_t length);
void dma_wait_complete(void);

#endif