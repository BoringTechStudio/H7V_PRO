/**
  ******************************************************************************
  * @file    stm32h7xx_h7v_nano_bus.c
  * @brief   I2C1 bus implementation (PB8/PB9, AF4, 100 kHz).
  ******************************************************************************
  */
#include "stm32h7xx_h7v_nano_bus.h"

static I2C_HandleTypeDef hbus_i2c1;

int32_t BSP_I2C1_Init(void)
{
  GPIO_InitTypeDef gpio = {0};

  if (hbus_i2c1.Instance != NULL)
  {
    return BSP_ERROR_NONE;
  }

  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_I2C1_CLK_ENABLE();

  gpio.Pin       = BSP_I2C1_SCL_PIN | BSP_I2C1_SDA_PIN;
  gpio.Mode      = GPIO_MODE_AF_OD;
  gpio.Pull      = GPIO_PULLUP;
  gpio.Speed     = GPIO_SPEED_FREQ_LOW;
  gpio.Alternate = BSP_I2C1_SCL_AF;
  HAL_GPIO_Init(GPIOB, &gpio);

  hbus_i2c1.Instance             = I2C1;
  hbus_i2c1.Init.Timing          = 0x10707DBC;   /* 100 kHz @ 100 MHz I2C kernel clock */
  hbus_i2c1.Init.OwnAddress1     = 0;
  hbus_i2c1.Init.AddressingMode  = I2C_ADDRESSINGMODE_7BIT;
  hbus_i2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hbus_i2c1.Init.OwnAddress2     = 0;
  hbus_i2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hbus_i2c1.Init.NoStretchMode   = I2C_NOSTRETCH_DISABLE;

  if (HAL_I2C_Init(&hbus_i2c1) != HAL_OK)
  {
    return BSP_ERROR_BUS_FAILURE;
  }
  return BSP_ERROR_NONE;
}

int32_t BSP_I2C1_DeInit(void)
{
  if (hbus_i2c1.Instance == NULL)
  {
    return BSP_ERROR_NONE;
  }
  (void)HAL_I2C_DeInit(&hbus_i2c1);
  hbus_i2c1.Instance = NULL;
  return BSP_ERROR_NONE;
}

int32_t BSP_I2C1_WriteReg16(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length)
{
  if (HAL_I2C_Mem_Write(&hbus_i2c1, DevAddr, Reg, I2C_MEMADD_SIZE_16BIT, pData, Length, 1000U) != HAL_OK)
  {
    return BSP_ERROR_BUS_FAILURE;
  }
  return BSP_ERROR_NONE;
}

int32_t BSP_I2C1_ReadReg16(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length)
{
  if (HAL_I2C_Mem_Read(&hbus_i2c1, DevAddr, Reg, I2C_MEMADD_SIZE_16BIT, pData, Length, 1000U) != HAL_OK)
  {
    return BSP_ERROR_BUS_FAILURE;
  }
  return BSP_ERROR_NONE;
}

int32_t BSP_I2C1_IsReady(uint16_t DevAddr, uint32_t Trials)
{
  if (HAL_I2C_IsDeviceReady(&hbus_i2c1, DevAddr, Trials, 1000U) != HAL_OK)
  {
    return BSP_ERROR_BUS_FAILURE;
  }
  return BSP_ERROR_NONE;
}

int32_t BSP_GetTick(void)
{
  return (int32_t)HAL_GetTick();
}