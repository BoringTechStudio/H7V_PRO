/**
  ******************************************************************************
  * @file    stm32h7xx_h7v_nano_conf_template.h
  * @author  MCD Application Team
  * @brief   STM32H7xx_H7V_NANO board configuration file.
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
#ifndef STM32H7XX_H7V_NANO_CONF_H
#define STM32H7XX_H7V_NANO_CONF_H

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32h7xx_hal.h"

/** @addtogroup BSP
  * @{
  */

/** @addtogroup STM32H7XX_H7V_NANO
  * @{
  */

/** @defgroup STM32H7XX_H7V_NANO_CONFIG Config
  * @{
  */

/** @defgroup STM32H7XX_H7V_NANO_CONFIG_Exported_Constants Exported Constants
  * @{
  */
/* Uncomment the board define below (or define H7V_NANO via compiler -D) */
/* #define H7V_NANO */

/* COM usage define */
#define USE_BSP_COM_FEATURE                 0U

/* COM log define */
#define USE_COM_LOG                         0U

/* IRQ priorities */
#define BSP_BUTTON_USER_IT_PRIORITY          15U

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

#endif /* STM32H7XX_H7V_NANO_CONF_H */
