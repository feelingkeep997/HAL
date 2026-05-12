#ifndef __DELAY_H
#define __DELAY_H

#include "stm32f1xx_hal.h"

/**
  * @简介  微秒级延时
  * @参数  us 延时时长 (单位: 微秒)
  * @返回值 无
  */
void Delay_us(uint32_t us);

/**
  * @简介  毫秒级延时
  * @参数  ms 延时时长 (单位: 毫秒)
  * @返回值 无
  */
void Delay_ms(uint32_t ms);

/**
  * @简介  秒级延时
  * @参数  s 延时时长 (单位: 秒)
  * @返回值 无
  */
void Delay_s(uint32_t s);

#endif /* __DELAY_H */