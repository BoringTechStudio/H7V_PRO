/**
  ******************************************************************************
  * @file    stm32h7xx_h7v_nano_io_defs.h
  * @brief   IO expander (MFX) pin/mode constants for the ST EVAL examples.
  *          The demo boards have no IO expander; BSP_IO_* itself is a no-op
  *          implementation living in stm32h7xx_h7v_nano.c.
  ******************************************************************************
  */
#ifndef STM32H7XX_H7V_NANO_IO_DEFS_H
#define STM32H7XX_H7V_NANO_IO_DEFS_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32h7xx_h7v_nano.h"

#define IO_PIN_0    ((uint32_t)0x0001U)
#define IO_PIN_1    ((uint32_t)0x0002U)
#define IO_PIN_2    ((uint32_t)0x0004U)
#define IO_PIN_3    ((uint32_t)0x0008U)
#define IO_PIN_4    ((uint32_t)0x0010U)
#define IO_PIN_5    ((uint32_t)0x0020U)
#define IO_PIN_6    ((uint32_t)0x0040U)
#define IO_PIN_7    ((uint32_t)0x0080U)
#define IO_PIN_8    ((uint32_t)0x0100U)
#define IO_PIN_9    ((uint32_t)0x0200U)
#define IO_PIN_10   ((uint32_t)0x0400U)
#define IO_PIN_11   ((uint32_t)0x0800U)
#define IO_PIN_12   ((uint32_t)0x1000U)
#define IO_PIN_13   ((uint32_t)0x2000U)
#define IO_PIN_14   ((uint32_t)0x4000U)
#define IO_PIN_15   ((uint32_t)0x8000U)

#define IO_PIN_RESET 0U
#define IO_PIN_SET   1U

#define IO_MODE_INPUT      0U
#define IO_MODE_OUTPUT_PP  1U
#define IO_MODE_OUTPUT_OD  2U
#define IO_MODE_IT_RISING  3U
#define IO_MODE_IT_FALLING 4U

#define IO_NOPULL   0U
#define IO_PULLUP   1U
#define IO_PULLDOWN 2U

#ifdef __cplusplus
}
#endif
#endif /* STM32H7XX_H7V_NANO_IO_DEFS_H */