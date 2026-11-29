/**
  ******************************************************************************
  * @file    spi.h
  * @brief   SPI2 (W25Q SPI NOR Flash) driver header for H7V_PRO board.
  ******************************************************************************
  * @attention
  *
  * SPI Flash on H7V_PRO:
  *   SCK  -> PB13 (AF5)
  *   MISO -> PB15 (AF5)
  *   MOSI -> PB14 (AF5)
  *   CS   -> PB12 (GPIO output, software controlled)
  *
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __SPI_H__
#define __SPI_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* W25Q SPI Flash chip-select (PB12) */
#define SPI_FLASH_CS_GPIO_PORT              GPIOB
#define SPI_FLASH_CS_PIN                    GPIO_PIN_12
#define SPI_FLASH_CS_CLK_ENABLE()           __HAL_RCC_GPIOB_CLK_ENABLE()
#define SPI_FLASH_CS_LOW()                  HAL_GPIO_WritePin(SPI_FLASH_CS_GPIO_PORT, SPI_FLASH_CS_PIN, GPIO_PIN_RESET)
#define SPI_FLASH_CS_HIGH()                 HAL_GPIO_WritePin(SPI_FLASH_CS_GPIO_PORT, SPI_FLASH_CS_PIN, GPIO_PIN_SET)

/* Exported variables --------------------------------------------------------*/
extern SPI_HandleTypeDef hspi2;

/* Exported functions --------------------------------------------------------*/
void MX_SPI2_Init(void);

#ifdef __cplusplus
}
#endif

#endif /* __SPI_H__ */
