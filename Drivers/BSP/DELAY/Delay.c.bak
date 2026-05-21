#include "Delay.h"

/**
  * @简介  微秒级延时，基于 SysTick 当前值实现，不破坏 HAL 库的时间基准
  * @参数  us 延时时长 (单位: 微秒)
  * @返回值 无
  */
void Delay_us(uint32_t us)
{
    uint32_t ticks = us * (HAL_RCC_GetHCLKFreq() / 1000000);
    uint32_t told = SysTick->VAL;
    uint32_t tnow;
    uint32_t tcnt = 0;
    uint32_t reload = SysTick->LOAD;

    while (tcnt < ticks)
    {
        tnow = SysTick->VAL;
        if (tnow != told)
        {
            if (tnow < told)
            {
                tcnt += told - tnow;
            }
            else
            {
                tcnt += reload - tnow + told;
            }
            told = tnow;
        }
    }
}

/**
  * @简介  毫秒级延时，直接调用 HAL_Delay 以兼容工程的 HAL 架构
  * @参数  ms 延时时长 (单位: 毫秒)
  * @返回值 无
  */
void Delay_ms(uint32_t ms)
{
    HAL_Delay(ms);
}

/**
  * @简介  秒级延时，通过调用 HAL_Delay 实现
  * @参数  s 延时时长 (单位: 秒)
  * @返回值 无
  */
void Delay_s(uint32_t s)
{
    HAL_Delay(s * 1000);
}
