/**
 ****************************************************************************************************
 * @file        btim.h
 * @brief       Basic timer driver
 ****************************************************************************************************
 */

#ifndef __BTIM_H
#define __BTIM_H

#include "./SYSTEM/sys/sys.h"

/******************************************************************************************/
/* Basic timer config - TIM4 for STM32F103C8T6 */

#define BTIM_TIMX_INT                       TIM4
#define BTIM_TIMX_INT_IRQn                  TIM4_IRQn
#define BTIM_TIMX_INT_IRQHandler            TIM4_IRQHandler
#define BTIM_TIMX_INT_CLK_ENABLE()          do{ __HAL_RCC_TIM4_CLK_ENABLE(); }while(0)

/******************************************************************************************/

void btim_timx_int_init(uint16_t arr, uint16_t psc);

#endif
