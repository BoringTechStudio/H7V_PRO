/**
  ******************************************************************************
  * @file    stm32h7xx_h7v_nano.c
  * @author  MCD Application Team
  * @brief   This file provides a set of firmware functions to manage:
  *          - RGB LEDs and push-button available on H7V_NANO board (boring_tech_studio)
  *          - COM port (USART1)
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

/* Includes ------------------------------------------------------------------*/
#include "stm32h7xx_h7v_nano.h"

/** @addtogroup BSP
  * @{
  */

/** @addtogroup STM32H7XX_H7V_NANO
  * @{
  */

/** @defgroup STM32H7XX_H7V_NANO_LOW_LEVEL LOW LEVEL
  * @brief This file provides firmware functions to manage Leds, push-button and
  *        COM port available on H7V_NANO board.
  * @{
  */

/** @defgroup STM32H7XX_H7V_NANO_LOW_LEVEL_Private_Variables LOW LEVEL Private Variables
  * @{
  */
static GPIO_TypeDef*  LED_PORT[LEDn] = {LED_GREEN_GPIO_PORT, LED_RED_GPIO_PORT, LED_RED_GPIO_PORT, LED_BLUE_GPIO_PORT};
static const uint16_t LED_PIN[LEDn]  = {LED_GREEN_PIN, LED_RED_PIN, LED_RED_PIN, LED_BLUE_PIN};

static GPIO_TypeDef*  BUTTON_PORT[BUTTONn] = {USER_KEY_GPIO_PORT, USER_KEY_GPIO_PORT, USER_KEY_GPIO_PORT};
static const uint16_t BUTTON_PIN[BUTTONn]  = {USER_KEY_PIN, USER_KEY_PIN, USER_KEY_PIN};
static const IRQn_Type BUTTON_IRQn[BUTTONn] = {USER_KEY_EXTI_IRQn, USER_KEY_EXTI_IRQn, USER_KEY_EXTI_IRQn};

#if (USE_BSP_COM_FEATURE > 0)
static USART_TypeDef* COM_USART[COMn] = {COM1_UART};
#endif /* (USE_BSP_COM_FEATURE > 0) */
/**
  * @}
  */

/** @defgroup STM32H7XX_H7V_NANO_LOW_LEVEL_Private_FunctionsPrototypes LOW LEVEL Private Functions Prototypes
  * @{
  */
#if (USE_BSP_COM_FEATURE > 0)
static void COM1_MspInit(UART_HandleTypeDef *huart);
static void COM1_MspDeInit(UART_HandleTypeDef *huart);
#endif /* (USE_BSP_COM_FEATURE > 0) */
/**
  * @}
  */

/** @defgroup STM32H7XX_H7V_NANO_LOW_LEVEL_Exported_Functions LOW LEVEL Exported Functions
  * @{
  */

/**
  * @brief  Configures LED GPIO.
  * @param  Led: Led to be configured.
  * @retval BSP status
  */
int32_t BSP_LED_Init(Led_TypeDef Led)
{
  GPIO_InitTypeDef  gpio_init_structure;

  /* Enable the GPIO_LED clock */
  LED_RED_GPIO_CLK_ENABLE();

  /* Turn off the led (active low) */
  HAL_GPIO_WritePin(LED_PORT[Led], LED_PIN[Led], GPIO_PIN_SET);

  /* Configure the GPIO_LED pin */
  gpio_init_structure.Pin   = LED_PIN[Led];
  gpio_init_structure.Mode  = GPIO_MODE_OUTPUT_PP;
  gpio_init_structure.Pull  = GPIO_PULLUP;
  gpio_init_structure.Speed = GPIO_SPEED_FREQ_LOW;

  HAL_GPIO_Init(LED_PORT[Led], &gpio_init_structure);

  return BSP_ERROR_NONE;
}

/**
  * @brief  DeInitializes LED GPIO.
  * @param  Led: Led to be deinitialized.
  * @retval BSP status
  */
int32_t BSP_LED_DeInit(Led_TypeDef Led)
{
  GPIO_InitTypeDef  gpio_init_structure;

  /* Turn off the led (active low) */
  HAL_GPIO_WritePin(LED_PORT[Led], LED_PIN[Led], GPIO_PIN_SET);

  /* DeInit the GPIO_LED pin */
  gpio_init_structure.Pin = LED_PIN[Led];
  HAL_GPIO_Init(LED_PORT[Led], &gpio_init_structure);

  return BSP_ERROR_NONE;
}

/**
  * @brief  Turns selected LED On (active low).
  * @param  Led: Led to be set on.
  * @retval BSP status
  */
int32_t BSP_LED_On(Led_TypeDef Led)
{
  HAL_GPIO_WritePin(LED_PORT[Led], LED_PIN[Led], GPIO_PIN_RESET);
  return BSP_ERROR_NONE;
}

/**
  * @brief  Turns selected LED Off (active low).
  * @param  Led: Led to be set off.
  * @retval BSP status
  */
int32_t BSP_LED_Off(Led_TypeDef Led)
{
  HAL_GPIO_WritePin(LED_PORT[Led], LED_PIN[Led], GPIO_PIN_SET);
  return BSP_ERROR_NONE;
}

/**
  * @brief  Toggles the selected LED.
  * @param  Led: Led to be toggled.
  * @retval BSP status
  */
int32_t BSP_LED_Toggle(Led_TypeDef Led)
{
  HAL_GPIO_TogglePin(LED_PORT[Led], LED_PIN[Led]);
  return BSP_ERROR_NONE;
}

/**
  * @brief  Configures Button GPIO and EXTI Line.
  * @param  Button: Button to be configured.
  * @param  ButtonMode: Button mode.
  * @retval BSP status
  */
int32_t BSP_PB_Init(Button_TypeDef Button, ButtonMode_TypeDef ButtonMode)
{
  GPIO_InitTypeDef gpio_init_structure;

  /* Enable the BUTTON clock */
  USER_KEY_GPIO_CLK_ENABLE();

  if (ButtonMode == BUTTON_MODE_GPIO)
  {
    /* Configure Button pin as input */
    gpio_init_structure.Pin  = BUTTON_PIN[Button];
    gpio_init_structure.Mode = GPIO_MODE_INPUT;
    gpio_init_structure.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(BUTTON_PORT[Button], &gpio_init_structure);
  }
  else
  {
    /* Configure Button pin as input with External interrupt */
    gpio_init_structure.Pin  = BUTTON_PIN[Button];
    gpio_init_structure.Mode = GPIO_MODE_IT_FALLING;
    gpio_init_structure.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(BUTTON_PORT[Button], &gpio_init_structure);

    /* Enable and set Button EXTI Interrupt to the lowest priority */
    HAL_NVIC_SetPriority(BUTTON_IRQn[Button], BSP_BUTTON_USER_IT_PRIORITY, 0x00);
    HAL_NVIC_EnableIRQ(BUTTON_IRQn[Button]);
  }

  return BSP_ERROR_NONE;
}

/**
  * @brief  Push Button DeInit.
  * @param  Button: Button to be configured.
  * @retval BSP status
  */
int32_t BSP_PB_DeInit(Button_TypeDef Button)
{
  GPIO_InitTypeDef gpio_init_structure;

  gpio_init_structure.Pin = BUTTON_PIN[Button];
  HAL_NVIC_DisableIRQ(BUTTON_IRQn[Button]);
  HAL_GPIO_DeInit(BUTTON_PORT[Button], gpio_init_structure.Pin);

  return BSP_ERROR_NONE;
}

/**
  * @brief  Returns the selected Button state.
  * @param  Button: Button to be checked.
  * @retval The Button GPIO pin value.
  */
uint32_t BSP_PB_GetState(Button_TypeDef Button)
{
  return HAL_GPIO_ReadPin(BUTTON_PORT[Button], BUTTON_PIN[Button]);
}

/**
  * @brief  This function handles Push-Button interrupt requests.
  * @param  Button: Specifies the pin connected EXTI line.
  * @retval None
  */
void BSP_PB_IRQHandler(Button_TypeDef Button)
{
  HAL_GPIO_EXTI_IRQHandler(BUTTON_PIN[Button]);
}

/**
  * @brief  BSP Push Button callback.
  * @param  Button: Specifies the pin connected EXTI line.
  * @retval None.
  */
__weak void BSP_PB_Callback(Button_TypeDef Button)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(Button);

  /* NOTE: This function Should not be modified, when the callback is needed,
           the BSP_PB_Callback could be implemented in the user file
   */
}

#if (USE_BSP_COM_FEATURE > 0)
/**
  * @brief  Configures COM port.
  * @param  COM: COM port to be configured.
  * @param  huart: Pointer to UART handle.
  * @retval BSP status
  */
int32_t BSP_COM_Init(COM_TypeDef COM, UART_HandleTypeDef *huart)
{
  int32_t ret = BSP_ERROR_NONE;

  if (COM >= COMn)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    huart->Instance = COM_USART[COM];
    COM1_MspInit(huart);
  }

  return ret;
}

/**
  * @brief  DeInit COM port.
  * @param  COM: COM port to be deconfigured.
  * @param  huart: Pointer to UART handle.
  * @retval BSP status
  */
int32_t BSP_COM_DeInit(COM_TypeDef COM, UART_HandleTypeDef *huart)
{
  int32_t ret = BSP_ERROR_NONE;

  if (COM >= COMn)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    huart->Instance = COM_USART[COM];
    COM1_MspDeInit(huart);
  }

  return ret;
}

/**
  * @brief  Initializes UART MSP.
  * @param  huart: UART handle.
  * @retval None
  */
static void COM1_MspInit(UART_HandleTypeDef *huart)
{
  GPIO_InitTypeDef gpio_init_structure;

  /* Enable GPIO clock */
  COM1_TX_GPIO_CLK_ENABLE();
  COM1_RX_GPIO_CLK_ENABLE();

  /* Enable USART clock */
  COM1_CLK_ENABLE();

  /* Configure USART Tx as alternate function */
  gpio_init_structure.Pin       = COM1_TX_PIN;
  gpio_init_structure.Mode      = GPIO_MODE_AF_PP;
  gpio_init_structure.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
  gpio_init_structure.Pull      = GPIO_PULLUP;
  gpio_init_structure.Alternate = COM1_TX_AF;
  HAL_GPIO_Init(COM1_TX_GPIO_PORT, &gpio_init_structure);

  /* Configure USART Rx as alternate function */
  gpio_init_structure.Pin       = COM1_RX_PIN;
  gpio_init_structure.Mode      = GPIO_MODE_AF_PP;
  gpio_init_structure.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
  gpio_init_structure.Pull      = GPIO_PULLUP;
  gpio_init_structure.Alternate = COM1_RX_AF;
  HAL_GPIO_Init(COM1_RX_GPIO_PORT, &gpio_init_structure);
}

/**
  * @brief  DeInitializes UART MSP.
  * @param  huart: UART handle.
  * @retval None
  */
static void COM1_MspDeInit(UART_HandleTypeDef *huart)
{
  GPIO_InitTypeDef gpio_init_structure;

  /* Prevent unused argument(s) compilation warning */
  UNUSED(huart);

  /* Disable USART clock */
  COM1_CLK_DISABLE();

  /* DeInit USART Tx GPIO */
  gpio_init_structure.Pin = COM1_TX_PIN;
  HAL_GPIO_DeInit(COM1_TX_GPIO_PORT, gpio_init_structure.Pin);

  /* DeInit USART Rx GPIO */
  gpio_init_structure.Pin = COM1_RX_PIN;
  HAL_GPIO_DeInit(COM1_RX_GPIO_PORT, gpio_init_structure.Pin);
}
#endif /* (USE_BSP_COM_FEATURE > 0) */

/**
  * @brief  Initializes the IO expander (no-op on H7V_NANO).
  * @param  Instance: IO expander instance.
  * @param  Init: IO expander init structure.
  * @retval BSP status
  */
int32_t BSP_IO_Init(uint32_t Instance, BSP_IO_Init_t *Init)
{
  /* H7V_NANO has no IO expander */
  UNUSED(Instance);
  UNUSED(Init);
  return BSP_ERROR_NONE;
}

/**
  * @brief  Gets the IO expander interrupt pins (no-op).
  * @retval BSP status
  */
int32_t BSP_IO_GetIT(uint32_t Instance, uint32_t Pins)
{
  UNUSED(Instance);
  UNUSED(Pins);
  return 0;
}

/**
  * @brief  Clears the IO expander interrupt pins (no-op).
  * @retval BSP status
  */
int32_t BSP_IO_ClearIT(uint32_t Instance, uint32_t Pins)
{
  UNUSED(Instance);
  UNUSED(Pins);
  return BSP_ERROR_NONE;
}

/**
  * @brief  Writes a pin on the IO expander (no-op).
  * @retval BSP status
  */
int32_t BSP_IO_WritePin(uint32_t Instance, uint32_t Pin, uint32_t PinState)
{
  UNUSED(Instance);
  UNUSED(Pin);
  UNUSED(PinState);
  return BSP_ERROR_NONE;
}

/**
  * @brief  Reads a pin from the IO expander (no-op).
  * @retval Pin state
  */
int32_t BSP_IO_ReadPin(uint32_t Instance, uint32_t Pin)
{
  UNUSED(Instance);
  UNUSED(Pin);
  return 0;
}

/**
  * @brief  Toggles a pin on the IO expander (no-op).
  * @retval BSP status
  */
int32_t BSP_IO_TogglePin(uint32_t Instance, uint32_t Pin)
{
  UNUSED(Instance);
  UNUSED(Pin);
  return BSP_ERROR_NONE;
}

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
