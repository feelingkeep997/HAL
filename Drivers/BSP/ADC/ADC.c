/**
  ******************************************************************************
  * @file    ADC.c
  * @brief   ADC模数转换器驱动实现文件（DMA版本）
  *          适用于STM32F103C8T6，使用ADC1通道1（PA1引脚）
  *          ADC与DMA1通道1结合，实现外设到内存的自动数据传输
  ******************************************************************************
  * @attention
  *
  * 硬件配置：
  * - ADC1通道1连接到PA1引脚（模拟输入模式）
  * - ADC时钟源：PCLK2（APB2总线）
  * - 采样时间：239.5个ADC时钟周期（提高转换精度）
  * - 转换模式：连续转换、软件触发、右对齐
  * - 分辨率：12位（转换值范围0-4095）
  * - DMA1通道1用于ADC数据传输
  *
  * 使用说明：
  * 1. 调用adc_dma_init()初始化ADC和DMA
  * 2. ADC自动进行转换，数据通过DMA传输到内存
  * 3. 在DMA1_Channel1_IRQHandler中断中处理传输完成
  * 4. 使用adc_dma_enable_transfer()重新启动DMA传输
  *
  ******************************************************************************
  */

#include "stm32f1xx_hal.h"
#include "ADC.h"
#include "../LED/LED.h"

/* ADC1句柄定义 -----------------------------------------------------------*/
ADC_HandleTypeDef g_hadc1;

/* ADC DMA句柄定义 --------------------------------------------------------*/
DMA_HandleTypeDef g_hdma_adc1;
uint8_t g_adc_dma_sta = 0;

/**
  * @brief  ADC DMA初始化函数
  * @param  mar: 内存地址（DMA传输的目标缓冲区地址）
  * @retval 无
  * @note   配置ADC1和DMA1通道1，实现外设到内存的自动数据传输
  *         - 传输方向：外设（ADC1）到内存
  *         - 数据宽度：16位半字（匹配ADC 12位分辨率）
  *         - 地址递增：内存地址递增，外设地址固定
  *         - 传输模式：普通模式（单次传输）
  *         - 优先级：中等优先级
  *         - 自动关联：将DMA通道绑定到ADC1句柄
  *
  * 使用示例：
  *   uint16_t adc_buffer[3];
  *   adc_dma_init((uint32_t)adc_buffer);
  */
void adc_dma_init(uint32_t mar)
{
    ADC_ChannelConfTypeDef adc_ch_conf = {0};

    /* 使能DMA1时钟 */
    __HAL_RCC_DMA1_CLK_ENABLE();

    /* 配置DMA1通道1（ADC1专用通道） */
    g_hdma_adc1.Instance = DMA1_Channel1;

    /* 配置DMA传输参数 */
    g_hdma_adc1.Init.Direction = DMA_PERIPH_TO_MEMORY;
    g_hdma_adc1.Init.PeriphInc = DMA_PINC_DISABLE;
    g_hdma_adc1.Init.MemInc = DMA_MINC_ENABLE;
    g_hdma_adc1.Init.PeriphDataAlignment = DMA_PDATAALIGN_HALFWORD;
    g_hdma_adc1.Init.MemDataAlignment = DMA_MDATAALIGN_HALFWORD;
    g_hdma_adc1.Init.Mode = DMA_NORMAL;
    g_hdma_adc1.Init.Priority = DMA_PRIORITY_MEDIUM;

    /* 初始化DMA通道 */
    HAL_DMA_Init(&g_hdma_adc1);

    /* ADC1外设基地址设置 */
    g_hadc1.Instance = ADC1;

    /* 配置ADC1工作参数 */
    g_hadc1.Init.ContinuousConvMode = ENABLE;
    g_hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;
    g_hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
    g_hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
    g_hadc1.Init.NbrOfConversion = 1;
    g_hadc1.Init.DiscontinuousConvMode = DISABLE;
    g_hadc1.Init.NbrOfDiscConversion = 0;

    /* 初始化ADC1 */
    HAL_ADC_Init(&g_hadc1);

    /* 启动ADC1校准（提高转换精度） */
    HAL_ADCEx_Calibration_Start(&g_hadc1);

    /* 配置ADC1通道1参数 */
    adc_ch_conf.Channel = ADC_CHANNEL_1;
    adc_ch_conf.Rank = ADC_REGULAR_RANK_1;
    adc_ch_conf.SamplingTime = ADC_SAMPLETIME_239CYCLES_5;

    /* 配置ADC通道 */
    HAL_ADC_ConfigChannel(&g_hadc1, &adc_ch_conf);

    /* 将DMA通道关联到ADC1句柄 */
    __HAL_LINKDMA(&g_hadc1, DMA_Handle, g_hdma_adc1);

    /* 配置DMA中断 */
    HAL_NVIC_SetPriority(DMA1_Channel1_IRQn, 3, 3);
    HAL_NVIC_EnableIRQ(DMA1_Channel1_IRQn);

    /* 启动DMA中断模式传输 */
    HAL_DMA_Start_IT(&g_hdma_adc1, (uint32_t)&ADC1->DR, mar, 3);

    /* 启动ADC转换 */
    HAL_ADC_Start(&g_hadc1);
}

/**
  * @brief  ADC MSP初始化回调
  * @param  hadc: ADC句柄指针
  * @retval 无
  * @note   配置ADC所需GPIO和时钟
  */
void HAL_ADC_MspInit(ADC_HandleTypeDef* hadc)
{
    if(hadc->Instance == ADC1)
    {
        GPIO_InitTypeDef GPIO_InitStruct = {0};

        __HAL_RCC_GPIOA_CLK_ENABLE();
        __HAL_RCC_ADC1_CLK_ENABLE();

        GPIO_InitStruct.Pin = GPIO_PIN_1;
        GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    }
}

/**
  * @brief  使能ADC DMA传输
  * @param  length: DMA传输数据长度
  * @retval 无
  * @note   重新配置DMA通道1并启动ADC+DMA传输
  *         1. 关闭ADC（停止转换）
  *         2. 关闭DMA通道1（等待完全关闭）
  *         3. 重新设置传输数据长度
  *
  * 寄存器说明：
  * - ADC1->CR2: ADC控制寄存器2，第0位为ADON（ADC开关）
  * - DMA1_Channel1->CCR: DMA通道1控制寄存器，第0位为EN（使能位）
  * - DMA1_Channel1->CNDTR: DMA通道1传输数量寄存器
  */
void adc_dma_enable_transfer(uint16_t length)
{
    ADC1->CR2 &= ~(1<<0);
    DMA1_Channel1->CCR &= ~(1<<0);
    while(DMA1_Channel1->CCR & (1<<0));
    DMA1_Channel1->CNDTR = length;
}

/**
  * @brief  DMA1通道1中断服务程序
  * @param  无
  * @retval 无
  * @note   处理DMA传输完成中断
  *         - 检测DMA1通道1传输完成标志（TC1）
  *         - 设置传输完成标志g_adc_dma_sta
  *         - 清除DMA传输完成中断标志
  *
  * 中断触发条件：DMA1通道1传输完成
  * 中断标志位：DMA1->ISR的第1位（TC1）
  * 清除标志位：DMA1->IFCR的第1位
  *
  * 使用说明：
  *   在main.c中检查g_adc_dma_sta标志位判断传输是否完成
  */
void DMA1_Channel1_IRQHandler(void)
{
    if(DMA1->ISR & (1<<1))
    {
        g_adc_dma_sta = 1;
        DMA1->IFCR |= (1<<1);
    }
}
