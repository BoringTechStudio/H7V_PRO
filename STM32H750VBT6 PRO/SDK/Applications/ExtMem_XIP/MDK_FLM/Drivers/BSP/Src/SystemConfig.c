/*******************************************************************************
 * @file    SystemConfig.c
 * @brief   Keil 下载算法 (FLM) - 系统初始化与时钟配置
 *
 * 说明:
 *   - HAL_InitTick() 重定义为空操作: FLM 运行环境中没有 SysTick 中断.
 *   - 系统时钟: HSE 25MHz -> PLL (M=5, N=192, P=2) -> SYSCLK 480MHz
 *     HCLK = 240MHz, PCLK1/2/3/4 = 120MHz, Flash 等待周期 = 4
 *******************************************************************************/

#include "SystemConfig.h"

/**
 * @brief  HAL 时基接口 (重定义, 覆盖 HAL 弱函数)
 * @param  TickPriority - 时基中断优先级 (未使用)
 * @retval HAL_OK
 * @note   FLM 由加载器调度执行, 不使用 SysTick, 故直接返回 HAL_OK.
 */
HAL_StatusTypeDef HAL_InitTick(uint32_t TickPriority)
{
    (void)TickPriority;

    return HAL_OK;
}

/**
 * @brief  系统时钟配置
 * @param  无
 * @retval 0 - 成功, 1 - 失败
 */
int SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    /* 关闭供电配置更新锁定 */
    MODIFY_REG(PWR->CR3, PWR_CR3_SCUEN, 0);

    /* 主调压器输出设为电压等级 0 (最高频率档) */
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE0);

    /* 等待电压等级切换完成 */
    while (!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY))
    {
    }

    /* 配置 HSE 与 PLL1 */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState       = RCC_HSE_ON;
    RCC_OscInitStruct.PLL.PLLState   = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource  = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLM       = 5;
    RCC_OscInitStruct.PLL.PLLN       = 192;
    RCC_OscInitStruct.PLL.PLLP       = 2;
    RCC_OscInitStruct.PLL.PLLQ       = 2;
    RCC_OscInitStruct.PLL.PLLR       = 2;
    RCC_OscInitStruct.PLL.PLLRGE     = RCC_PLL1VCIRANGE_2;
    RCC_OscInitStruct.PLL.PLLVCOSEL  = RCC_PLL1VCOWIDE;
    RCC_OscInitStruct.PLL.PLLFRACN   = 0;

    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        return 1;
    }

    /* 配置 CPU / AHB / APB 总线时钟 */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                                | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2
                                | RCC_CLOCKTYPE_D3PCLK1 | RCC_CLOCKTYPE_D1PCLK1;
    RCC_ClkInitStruct.SYSCLKSource   = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.SYSCLKDivider  = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.AHBCLKDivider  = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;
    RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
    {
        return 1;
    }

    return 0;
}
