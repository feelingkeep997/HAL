#ifndef __LED_H
#define __LED_H

#include "stm32f1xx_hal.h"
#include "../../../Inc/main.h"

void led_init(void);
void led1_on(void);
void led1_off(void);
void led1_toggle(void);
void led2_on(void);
void led2_off(void);
void led2_toggle(void);

#endif
