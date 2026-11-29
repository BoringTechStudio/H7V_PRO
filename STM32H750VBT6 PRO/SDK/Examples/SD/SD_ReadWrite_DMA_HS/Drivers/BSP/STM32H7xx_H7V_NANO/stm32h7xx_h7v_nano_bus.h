/**
  ******************************************************************************
  * @file    stm32h7xx_h7v_nano_bus.h
  * @brief   I2C bus (BSP_I2C1_*) for the ST EVAL examples.
  *          I2C1 on PB8 (SCL) / PB9 (SDA), AF4, 100 kHz.
  ******************************************************************************
  */
#ifndef STM32H7XX_H7V_NANO_BUS_H
#define STM32H7XX_H7V_NANO_BUS_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32h7xx_h7v_nano.h"

#define BSP_I2C1_SCL_PIN        GPIO_PIN_8
#define BSP_I2C1_SCL_GPIO_PORT  GPIOB
#define BSP_I2C1_SCL_AF         GPIO_AF4_I2C1
#define BSP_I2C1_SDA_PIN        GPIO_PIN_9
#define BSP_I2C1_SDA_GPIO_PORT  GPIOB
#define BSP_I2C1_SDA_AF         GPIO_AF4_I2C1

int32_t BSP_I2C1_Init(void);
int32_t BSP_I2C1_DeInit(void);
int32_t BSP_I2C1_WriteReg16(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length);
int32_t BSP_I2C1_ReadReg16(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length);
int32_t BSP_I2C1_IsReady(uint16_t DevAddr, uint32_t Trials);
int32_t BSP_GetTick(void);

#ifdef __cplusplus
}
#endif
#endif /* STM32H7XX_H7V_NANO_BUS_H */