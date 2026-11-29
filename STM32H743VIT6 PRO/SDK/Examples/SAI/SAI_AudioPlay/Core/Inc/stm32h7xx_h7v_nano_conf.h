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
#define USE_COM_LOG                         0U

/* IRQ priorities */
#define BSP_BUTTON_USER_IT_PRIORITY          15U

#ifdef __cplusplus
}
#endif


/* --- audio (SAI) support for the ported EVAL SAI examples --- */
#define USE_AUDIO_CODEC_WM8994             1U
#define DEFAULT_AUDIO_IN_BUFFER_SIZE       512U
#define USE_BSP_CPU_CACHE_MAINTENANCE      1U
#define BSP_AUDIO_OUT_IT_PRIORITY          14U
#define BSP_AUDIO_IN_IT_PRIORITY           15U
#endif /* STM32H7XX_H7V_NANO_CONF_H */