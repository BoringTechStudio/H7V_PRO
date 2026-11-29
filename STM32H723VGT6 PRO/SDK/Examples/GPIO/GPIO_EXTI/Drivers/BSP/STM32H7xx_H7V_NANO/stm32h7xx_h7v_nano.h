/**
  ******************************************************************************
  * @file    stm32h7xx_h7v_nano.h
  * @author  MCD Application Team
  * @brief   This file contains definitions for the H7V_NANO board (boring_tech_studio):
  *          - RGB LEDs (PF3/PF4/PF5)
  *          - USER push-button (PC13)
  *          - COM port (USART1, PA9/PA10)
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2019 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef STM32H7XX_H7V_NANO_H
#define STM32H7XX_H7V_NANO_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32h7xx_hal.h"
#include "stm32h7xx_h7v_nano_conf.h"
#include "stm32h7xx_h7v_nano_errno.h"

/** @addtogroup BSP
  * @{
  */

/** @addtogroup STM32H7XX_H7V_NANO
  * @{
  */

/** @defgroup STM32H7XX_H7V_NANO_LOW_LEVEL LOW LEVEL
  * @{
  */

/** @defgroup STM32H7XX_H7V_NANO_LOW_LEVEL_Exported_Types LOW LEVEL Exported Types
  * @{
  */
typedef enum
{
  LED1 = 0U,
  LED_GREEN = LED1,
  LED2 = 1U,
  LED_ORANGE = LED2,
  LED3 = 2U,
  LED_RED = LED3,
  LED4 = 3U,
  LED_BLUE = LED4,
  LEDn
} Led_TypeDef;

typedef enum
{
  BUTTON_WAKEUP = 0U,
  BUTTON_TAMPER = 1U,
  BUTTON_USER = 2U,
  BUTTON_KEY = BUTTON_USER,
  BUTTONn
} Button_TypeDef;

typedef enum
{
  BUTTON_MODE_GPIO = 0U,
  BUTTON_MODE_EXTI = 1U
} ButtonMode_TypeDef;

#if (USE_BSP_COM_FEATURE > 0)
typedef enum
{
  COM1 = 0U,
  COMn
} COM_TypeDef;

typedef enum
{
  COM_STOPBITS_1 = UART_STOPBITS_1,
  COM_STOPBITS_2 = UART_STOPBITS_2,
} COM_StopBitsTypeDef;

typedef enum
{
  COM_PARITY_NONE = UART_PARITY_NONE,
  COM_PARITY_EVEN = UART_PARITY_EVEN,
  COM_PARITY_ODD  = UART_PARITY_ODD,
} COM_ParityTypeDef;

typedef enum
{
  COM_HWCONTROL_NONE    = UART_HWCONTROL_NONE,
  COM_HWCONTROL_RTS     = UART_HWCONTROL_RTS,
  COM_HWCONTROL_CTS     = UART_HWCONTROL_CTS,
  COM_HWCONTROL_RTS_CTS = UART_HWCONTROL_RTS_CTS,
} COM_HwFlowCtlTypeDef;

typedef enum
{
  COM_WORDLENGTH_7B = UART_WORDLENGTH_7B,
  COM_WORDLENGTH_8B = UART_WORDLENGTH_8B,
  COM_WORDLENGTH_9B = UART_WORDLENGTH_9B,
} COM_WordLengthTypeDef;

typedef struct
{
  uint32_t              BaudRate;
  COM_WordLengthTypeDef WordLength;
  COM_StopBitsTypeDef   StopBits;
  COM_ParityTypeDef     Parity;
  COM_HwFlowCtlTypeDef  HwFlowCtl;
} COM_InitTypeDef;
#endif /* (USE_BSP_COM_FEATURE > 0) */

/**
  * @}
  */

/** @defgroup STM32H7XX_H7V_NANO_LOW_LEVEL_Exported_Constants LOW LEVEL Exported Constants
  * @{
  */
/**
  * @brief  Define for H7V_NANO board
  */
#if !defined (USE_STM32H7XX_H7V_NANO)
#define USE_STM32H7XX_H7V_NANO
#endif

/** @defgroup STM32H7XX_H7V_NANO_LOW_LEVEL_LED LOW LEVEL LED
  * @{
  */
#define LED_RED_PIN                           GPIO_PIN_3
#define LED_RED_GPIO_PORT                     GPIOF
#define LED_RED_GPIO_CLK_ENABLE()             __HAL_RCC_GPIOF_CLK_ENABLE()
#define LED_RED_GPIO_CLK_DISABLE()            __HAL_RCC_GPIOF_CLK_DISABLE()

#define LED_GREEN_PIN                         GPIO_PIN_4
#define LED_GREEN_GPIO_PORT                   GPIOF
#define LED_GREEN_GPIO_CLK_ENABLE()           __HAL_RCC_GPIOF_CLK_ENABLE()
#define LED_GREEN_GPIO_CLK_DISABLE()          __HAL_RCC_GPIOF_CLK_DISABLE()

#define LED_BLUE_PIN                          GPIO_PIN_5
#define LED_BLUE_GPIO_PORT                    GPIOF
#define LED_BLUE_GPIO_CLK_ENABLE()            __HAL_RCC_GPIOF_CLK_ENABLE()
#define LED_BLUE_GPIO_CLK_DISABLE()           __HAL_RCC_GPIOF_CLK_DISABLE()

/* EVAL compatibility LED aliases (LED1=GREEN PF4, LED2/3=RED PF3, LED4=BLUE PF5) */
#define LED1_PIN                              LED_GREEN_PIN
#define LED1_GPIO_PORT                        LED_GREEN_GPIO_PORT
#define LED1_GPIO_CLK_ENABLE()                LED_GREEN_GPIO_CLK_ENABLE()
#define LED1_GPIO_CLK_DISABLE()               LED_GREEN_GPIO_CLK_DISABLE()
#define LED2_PIN                              LED_RED_PIN
#define LED2_GPIO_PORT                        LED_RED_GPIO_PORT
#define LED2_GPIO_CLK_ENABLE()                LED_RED_GPIO_CLK_ENABLE()
#define LED2_GPIO_CLK_DISABLE()               LED_RED_GPIO_CLK_DISABLE()
#define LED3_PIN                              LED_RED_PIN
#define LED3_GPIO_PORT                        LED_RED_GPIO_PORT
#define LED3_GPIO_CLK_ENABLE()                LED_RED_GPIO_CLK_ENABLE()
#define LED3_GPIO_CLK_DISABLE()               LED_RED_GPIO_CLK_DISABLE()
#define LED4_PIN                              LED_BLUE_PIN
#define LED4_GPIO_PORT                        LED_BLUE_GPIO_PORT
#define LED4_GPIO_CLK_ENABLE()                LED_BLUE_GPIO_CLK_ENABLE()
#define LED4_GPIO_CLK_DISABLE()               LED_BLUE_GPIO_CLK_DISABLE()
/**
  * @}
  */

/** @defgroup STM32H7XX_H7V_NANO_LOW_LEVEL_BUTTON LOW LEVEL BUTTON
  * @{
  */
#define BUTTON_RELEASED                       0U
#define BUTTON_PRESSED                        1U

#define USER_KEY_PIN                          GPIO_PIN_13
#define USER_KEY_GPIO_PORT                    GPIOC
#define USER_KEY_GPIO_CLK_ENABLE()            __HAL_RCC_GPIOC_CLK_ENABLE()
#define USER_KEY_GPIO_CLK_DISABLE()           __HAL_RCC_GPIOC_CLK_DISABLE()
#define USER_KEY_EXTI_IRQn                    EXTI15_10_IRQn
#define USER_KEY_EXTI_LINE                    EXTI_LINE_13

/* EVAL compatibility aliases (all map to the single USER key on PC13) */
#define BUTTON_KEY_PIN                        USER_KEY_PIN
#define BUTTON_KEY_GPIO_PORT                  USER_KEY_GPIO_PORT
#define BUTTON_TAMPER_PIN                     USER_KEY_PIN
#define BUTTON_TAMPER_GPIO_PORT               USER_KEY_GPIO_PORT
#define BUTTON_WAKEUP_PIN                     USER_KEY_PIN
#define BUTTON_WAKEUP_GPIO_PORT               USER_KEY_GPIO_PORT
#define BUTTON_USER_PIN                       USER_KEY_PIN
#define BUTTON_USER_GPIO_PORT                 USER_KEY_GPIO_PORT
#define BUTTON_KEY_EXTI_IRQn                  USER_KEY_EXTI_IRQn
#define BUTTON_TAMPER_EXTI_IRQn               USER_KEY_EXTI_IRQn
#define BUTTON_WAKEUP_EXTI_IRQn               USER_KEY_EXTI_IRQn
#define BUTTON_USER_EXTI_IRQn                 USER_KEY_EXTI_IRQn
/**
  * @}
  */

/** @defgroup STM32H7XX_H7V_NANO_LOW_LEVEL_JOYSTICK LOW LEVEL JOYSTICK
  * @{
  */
typedef enum
{
  JOY_NONE  = 0,
  JOY_SEL   = 1,
  JOY_DOWN  = 2,
  JOY_LEFT  = 3,
  JOY_RIGHT = 4,
  JOY_UP    = 5
} JOYPin_TypeDef;

#define JOY1                                  ((uint8_t)0x01)
#define JOY_ALL                               ((uint8_t)0x01)
#define JOY_MODE_GPIO                         ((uint8_t)0x00)
#define JOY_MODE_EXTI                         ((uint8_t)0x01)

/* Joystick is mapped to the single USER key (PC13): press = JOY_SEL */
#define BSP_JOY_Init(joystick, mode, pins)    BSP_PB_Init(BUTTON_USER, ((mode) != JOY_MODE_GPIO) ? BUTTON_MODE_EXTI : BUTTON_MODE_GPIO)
#define BSP_JOY_DeInit(joystick)              BSP_PB_DeInit(BUTTON_USER)
#define BSP_JOY_GetState(joystick)            ((JOYPin_TypeDef)(BSP_PB_GetState(BUTTON_USER) ? JOY_SEL : JOY_NONE))
/**
  * @}
  */

/** @defgroup STM32H7XX_H7V_NANO_LOW_LEVEL_POTENTIOMETER LOW LEVEL POTENTIOMETER
  * @{
  */
#define POT1_CHANNEL_GPIO_PORT                GPIOA
#define POT1_CHANNEL_GPIO_PIN                 GPIO_PIN_3
#define POT1_CHANNEL_GPIO_CLK_ENABLE()        __HAL_RCC_GPIOA_CLK_ENABLE()
#define POT1_CHANNEL_GPIO_CLK_DISABLE()       __HAL_RCC_GPIOA_CLK_DISABLE()
/**
  * @}
  */

/** @defgroup STM32H7XX_H7V_NANO_LOW_LEVEL_IOEXPANDER LOW LEVEL IOEXPANDER
  * @{
  */
typedef struct
{
  uint32_t Pin;       /*!< Specifies the IO pins to be configured */
  uint32_t Mode;      /*!< Specifies the operating mode for the selected pins */
  uint32_t Pull;      /*!< Specifies the Pull-up or Pull-Down activation for the selected pins */
} BSP_IO_Init_t;

/* H7V_NANO has no IO expander (MFX/STMPE) - these are no-op stubs */
int32_t BSP_IO_Init(uint32_t Instance, BSP_IO_Init_t *Init);
int32_t BSP_IO_GetIT(uint32_t Instance, uint32_t Pins);
int32_t BSP_IO_ClearIT(uint32_t Instance, uint32_t Pins);
int32_t BSP_IO_WritePin(uint32_t Instance, uint32_t Pin, uint32_t PinState);
int32_t BSP_IO_ReadPin(uint32_t Instance, uint32_t Pin);
int32_t BSP_IO_TogglePin(uint32_t Instance, uint32_t Pin);
/**
  * @}
  */

/** @defgroup STM32H7XX_H7V_NANO_LOW_LEVEL_COM LOW LEVEL COM
  * @{
  */
#define COM1_UART                             USART1
#define COM1_TX_PIN                           GPIO_PIN_9
#define COM1_TX_GPIO_PORT                     GPIOA
#define COM1_TX_AF                            GPIO_AF7_USART1
#define COM1_TX_GPIO_CLK_ENABLE()             __HAL_RCC_GPIOA_CLK_ENABLE()
#define COM1_TX_GPIO_CLK_DISABLE()            __HAL_RCC_GPIOA_CLK_DISABLE()
#define COM1_RX_PIN                           GPIO_PIN_10
#define COM1_RX_GPIO_PORT                     GPIOA
#define COM1_RX_AF                            GPIO_AF7_USART1
#define COM1_RX_GPIO_CLK_ENABLE()             __HAL_RCC_GPIOA_CLK_ENABLE()
#define COM1_RX_GPIO_CLK_DISABLE()            __HAL_RCC_GPIOA_CLK_DISABLE()
#define COM1_CLK_ENABLE()                     __HAL_RCC_USART1_CLK_ENABLE()
#define COM1_CLK_DISABLE()                    __HAL_RCC_USART1_CLK_DISABLE()
/**
  * @}
  */

/** @defgroup STM32H7XX_H7V_NANO_LOW_LEVEL_Exported_FunctionsPrototypes LOW LEVEL Exported Functions Prototypes
  * @{
  */
int32_t  BSP_LED_Init(Led_TypeDef Led);
int32_t  BSP_LED_DeInit(Led_TypeDef Led);
int32_t  BSP_LED_On(Led_TypeDef Led);
int32_t  BSP_LED_Off(Led_TypeDef Led);
int32_t  BSP_LED_Toggle(Led_TypeDef Led);

int32_t  BSP_PB_Init(Button_TypeDef Button, ButtonMode_TypeDef ButtonMode);
int32_t  BSP_PB_DeInit(Button_TypeDef Button);
uint32_t BSP_PB_GetState(Button_TypeDef Button);
void     BSP_PB_IRQHandler(Button_TypeDef Button);
void     BSP_PB_Callback(Button_TypeDef Button);

#if (USE_BSP_COM_FEATURE > 0)
int32_t  BSP_COM_Init(COM_TypeDef COM, UART_HandleTypeDef *huart);
int32_t  BSP_COM_DeInit(COM_TypeDef COM, UART_HandleTypeDef *huart);
#endif /* (USE_BSP_COM_FEATURE > 0) */

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* STM32H7XX_H7V_NANO_H */
