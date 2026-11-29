/**
  ******************************************************************************
  * @file    stm32h7xx_h7v_nano_conf.h
  * @brief   STM32H7xx_H7V_NANO board configuration file.
  ******************************************************************************
  */

#ifndef STM32H7XX_H7V_NANO_CONF_H
#define STM32H7XX_H7V_NANO_CONF_H

#ifdef __cplusplus
 extern "C" {
#endif

#include "stm32h7xx_hal.h"

/* Uncomment the board define below (or define H7V_NANO via compiler -D) */
/* #define H7V_NANO */

/* COM usage define */
#define USE_BSP_COM_FEATURE                 0U

/* COM log define */
#define USE_COM_LOG                          0U

/* IRQ priorities */
#define BSP_BUTTON_USER_IT_PRIORITY          15U

#ifdef __cplusplus
}
#endif

#endif /* STM32H7XX_H7V_NANO_CONF_H */