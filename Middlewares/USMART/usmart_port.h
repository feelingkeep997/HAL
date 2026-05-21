/**
 ****************************************************************************************************
 * @file        usmart_port.h
 * @brief       USMART serial debug tool
 ****************************************************************************************************
 */

#ifndef __USMART_PORT_H
#define __USMART_PORT_H

#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/usart/usart.h"

/******************************************************************************************/
/* User config */

#define MAX_FNAME_LEN           30
#define MAX_PARM                10
#define PARM_LEN                200

#define USMART_ENTIMX_SCAN      0       /* Disabled - TIM4 used by btim */
#define USMART_USE_HELP         1
#define USMART_USE_WRFUNS       1
#define USMART_PRINTF           printf

/******************************************************************************************/

#ifndef uint32_t
typedef unsigned           char uint8_t;
typedef unsigned short     int  uint16_t;
typedef unsigned           int  uint32_t;
#endif

char * usmart_get_input_string(void);
void usmart_timx_reset_time(void);
uint32_t usmart_timx_get_time(void);
void usmart_timx_init(uint16_t arr, uint16_t psc);

#endif
