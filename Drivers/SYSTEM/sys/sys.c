/**
 ****************************************************************************************************
 * @file        sys.c
 * @author      ALIENTEK
 * @version     V1.0
 * @date        2022-4-20
 * @brief       系统初始化函数(时钟初始化/中断管理/GPIO配置等)
 ****************************************************************************************************
 */

#include "./SYSTEM/sys/sys.h"

/**
 * @brief       设置中断向量表偏移地址
 * @param       baseaddr: 基地址
 * @param       offset: 偏移地址
 * @retval      无
 */
void sys_nvic_set_vector_table(uint32_t baseaddr, uint32_t offset)
{
    SCB->VTOR = baseaddr | (offset & (uint32_t)0xFFFFFE00);
}

/**
 * @brief       执行WFI指令(执行该指令后进入低功耗状态, 等待中断唤醒)
 * @param       无
 * @retval      无
 */
void sys_wfi_set(void)
{
    __ASM volatile("wfi");
}

/**
 * @brief       关闭所有中断(不包括fault和NMI中断)
 * @param       无
 * @retval      无
 */
void sys_intx_disable(void)
{
    __ASM volatile("cpsid i");
}

/**
 * @brief       打开所有中断
 * @param       无
 * @retval      无
 */
void sys_intx_enable(void)
{
    __ASM volatile("cpsie i");
}

/**
 * @brief       设置栈顶地址
 * @param       addr: 栈顶地址
 * @retval      无
 */
void sys_msr_msp(uint32_t addr)
{
    __set_MSP(addr);
}

/**
 * @brief       进入待机模式
 * @param       无
 * @retval      无
 */
void sys_standby(void)
{
    __HAL_RCC_PWR_CLK_ENABLE();
    SET_BIT(PWR->CR, PWR_CR_PDDS);
}

/**
 * @brief       系统软复位
 * @param       无
 * @retval      无
 */
void sys_soft_reset(void)
{
    NVIC_SystemReset();
}

/**
 * @brief       时钟初始化函数 (STM32F103)
 * @param       plln: 未使用, 保留参数
 * @param       pllm: 未使用, 保留参数
 * @param       pllp: 未使用, 保留参数
 * @param       pllq: 未使用, 保留参数
 * @note        F103使用HSE 8MHz, PLL倍频到72MHz
 *              SYSCLK = 72MHz, AHB = 72MHz, APB1 = 36MHz, APB2 = 72MHz
 * @retval      返回值: 0, 成功; 1, 失败;
 */
uint8_t sys_stm32_clock_init(uint32_t plln, uint32_t pllm, uint32_t pllp, uint32_t pllq)
{
    HAL_StatusTypeDef ret = HAL_OK;
    RCC_OscInitTypeDef rcc_osc_init = {0};
    RCC_ClkInitTypeDef rcc_clk_init = {0};

    /* 配置HSE振荡器和PLL */
    rcc_osc_init.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    rcc_osc_init.HSEState = RCC_HSE_ON;
    rcc_osc_init.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
    rcc_osc_init.PLL.PLLState = RCC_PLL_ON;
    rcc_osc_init.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    rcc_osc_init.PLL.PLLMUL = RCC_PLL_MUL9;                    /* HSE 8MHz x 9 = 72MHz */
    ret = HAL_RCC_OscConfig(&rcc_osc_init);
    if (ret != HAL_OK)
    {
        return 1;
    }

    /* 配置总线时钟 */
    rcc_clk_init.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                            | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    rcc_clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    rcc_clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;              /* AHB = 72MHz */
    rcc_clk_init.APB1CLKDivider = RCC_HCLK_DIV2;               /* APB1 = 36MHz */
    rcc_clk_init.APB2CLKDivider = RCC_HCLK_DIV1;               /* APB2 = 72MHz */
    ret = HAL_RCC_ClockConfig(&rcc_clk_init, FLASH_LATENCY_2);
    if (ret != HAL_OK)
    {
        return 1;
    }

    return 0;
}


#ifdef  USE_FULL_ASSERT

/**
 * @brief       断言失败报告函数
 * @param       file: 指向源文件名称的指针
 * @param       line: 断言失败的行号
 * @retval      无
 */
void assert_failed(uint8_t* file, uint32_t line)
{
    while (1)
    {
    }
}
#endif
