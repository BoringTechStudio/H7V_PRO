/**
  ******************************************************************************
  * @file    QSPI_Flash.h
  * @brief   External NOR flash driver for the Keil FLM - OCTOSPI1 (H723 has no QUADSPI).
  *          Part: W25Q128 (16 MB, 64 KB block / 4 KB sector / 256 B page).
  ******************************************************************************
  */
#ifndef QSPI_FLASH_H
#define QSPI_FLASH_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32h7xx_hal.h"

#define QSPI_Flash_OK                   0U
#define W25Qxx_ERROR_INIT               1U
#define W25Qxx_ERROR_WriteEnable        2U
#define W25Qxx_ERROR_AUTOPOLLING        3U
#define W25Qxx_ERROR_Erase              4U
#define W25Qxx_ERROR_TRANSMIT           5U
#define W25Qxx_ERROR_MemoryMapped       6U

#define QSPI_FLASH_EnableReset          0x66U
#define QSPI_FLASH_ResetDevice          0x99U
#define QSPI_FLASH_JedecID              0x9FU
#define QSPI_FLASH_WriteEnable          0x06U
#define QSPI_FLASH_ReadStatus_REG1      0x05U
#define QSPI_FLASH_REG1_BUSY            0x01U
#define QSPI_FLASH_REG1_WEL             0x02U

#define QSPI_FLASH_ReadData             0x03U   /* 1-1-1 fast read (no dummy) */
#define QSPI_FLASH_PageProgram          0x02U   /* 1-1-1 page program */
#define QSPI_FLASH_SectorErase          0x20U   /* 4 KB */
#define QSPI_FLASH_BlockErase_32K       0x52U   /* 32 KB */
#define QSPI_FLASH_BlockErase_64K       0xD8U   /* 64 KB */
#define QSPI_FLASH_BlockErase_ChipErase 0xC7U

#define QSPI_FLASH_PageSize             256U
#define QSPI_FLASH_FlashSize            0x1000000U  /* 16 MB (W25Q128) */
#define QSPI_FLASH_ID                   0xEF4018U
#define QSPI_ChipErase_TIMEOUT_MAX      200000U
#define QSPI_Mem_Addr                   0x90000000U

/* OCTOSPI1 : CLK PB2, NCS PB10, IO0 PD11, IO1 PD12, IO2 PE2, IO3 PD13 (AF9 OSPIM_P1) */
#define QSPI_FLASH_DEVICE_SIZE          24U         /* 2^24 = 16 MB */

extern OSPI_HandleTypeDef hospi;

uint8_t  QSPI_Flash_Init(void);
uint8_t  QSPI_Flash_Reset(void);
uint32_t QSPI_Flash_ReadID(void);
uint8_t  QSPI_Flash_MemoryMappedMode(void);
uint8_t  QSPI_Flash_SectorErase(uint32_t SectorAddress);
uint8_t  QSPI_Flash_BlockErase_32K(uint32_t SectorAddress);
uint8_t  QSPI_Flash_BlockErase_64K(uint32_t SectorAddress);
uint8_t  QSPI_Flash_ChipErase(void);
uint8_t  QSPI_Flash_WritePage(uint8_t *pBuffer, uint32_t WriteAddr, uint16_t NumByteToWrite);
uint8_t  QSPI_Flash_WriteBuffer(uint8_t *pData, uint32_t WriteAddr, uint32_t NumByteToWrite);
uint8_t  QSPI_Flash_ReadBuffer(uint8_t *pBuffer, uint32_t ReadAddr, uint32_t NumByteToRead);

#ifdef __cplusplus
}
#endif
#endif /* QSPI_FLASH_H */
