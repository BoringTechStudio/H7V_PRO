/*******************************************************************************
 * @file    SystemConfig.h
 * @brief   Keil 下载算法 (FLM) - 系统级配置接口
 *******************************************************************************/

#ifndef SYSTEMCONFIG_H
#define SYSTEMCONFIG_H

#include "stm32h7xx_hal.h"

/**
 * @brief  系统时钟配置
 *         HSE 25MHz -> PLL (M=5, N=192, P=2) -> SYSCLK 480MHz
 *         HCLK = 240MHz, PCLK1/2/3/4 = 120MHz
 * @param  无
 * @retval 0 - 成功, 1 - 失败
 */
int SystemClock_Config(void);

#endif /* SYSTEMCONFIG_H */
