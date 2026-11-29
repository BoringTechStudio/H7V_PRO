/**
  ******************************************************************************
  * @file    BSP_GPIO.h
  * @brief   RGB LED helpers for the STM32H750VBT6 PRO board.
  ******************************************************************************
  * RGB LED (active low): RED = PC0, GREEN = PC1, BLUE = PC2
  * The pin macros (RED_Pin / RED_GPIO_Port ...) come from main.h (CubeMX).
  ******************************************************************************
  */

#ifndef _BSP_GPIO_H_
#define _BSP_GPIO_H_

#include "main.h"

/* LED_R(n): n != 0 -> on, n == 0 -> off */
#define LED_R(n)                ((n) ? HAL_GPIO_WritePin(RED_GPIO_Port, RED_Pin, GPIO_PIN_SET) \
                                     : HAL_GPIO_WritePin(RED_GPIO_Port, RED_Pin, GPIO_PIN_RESET))
#define LED_R_TogglePin         HAL_GPIO_TogglePin(RED_GPIO_Port, RED_Pin)

#define LED_G(n)                ((n) ? HAL_GPIO_WritePin(GREEN_GPIO_Port, GREEN_Pin, GPIO_PIN_SET) \
                                     : HAL_GPIO_WritePin(GREEN_GPIO_Port, GREEN_Pin, GPIO_PIN_RESET))
#define LED_G_TogglePin         HAL_GPIO_TogglePin(GREEN_GPIO_Port, GREEN_Pin)

#define LED_B(n)                ((n) ? HAL_GPIO_WritePin(BLUE_GPIO_Port, BLUE_Pin, GPIO_PIN_SET) \
                                     : HAL_GPIO_WritePin(BLUE_GPIO_Port, BLUE_Pin, GPIO_PIN_RESET))
#define LED_B_TogglePin         HAL_GPIO_TogglePin(BLUE_GPIO_Port, BLUE_Pin)

#endif /* _BSP_GPIO_H_ */
