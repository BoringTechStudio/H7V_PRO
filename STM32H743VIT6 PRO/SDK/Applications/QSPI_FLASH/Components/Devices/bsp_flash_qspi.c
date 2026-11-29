/*
*********************************************************************************************************
*
*   Module   : 8 MB SPI NOR flash driver - QUADSPI implementation (STM32H743 / H750 / ...)
*   File     : bsp_flash_qspi.c
*
*   Peripheral itself is configured by MX_QUADSPI_Init() in Core/Src/quadspi.c
*
*********************************************************************************************************
*/

#include "bsp_flash.h"
#include "quadspi.h"

static void QSPI_WriteEnable(void);
static void QSPI_AutoPollingMemReady(void);

/* fill fields common to every command */
static void QSPI_CommonCfg(QSPI_CommandTypeDef *cmd)
{
  cmd->InstructionMode   = QSPI_INSTRUCTION_1_LINE;
  cmd->AddressSize       = QSPI_ADDRESS_24_BITS;      /* 8 MB part */
  cmd->AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
  cmd->DdrMode           = QSPI_DDR_MODE_DISABLE;
  cmd->DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
  cmd->SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;
}

/* erase one 4 KB sector */
void QSPI_EraseSector(uint32_t address)
{
  QSPI_CommandTypeDef cmd = {0};

  QSPI_WriteEnable();

  QSPI_CommonCfg(&cmd);
  cmd.Instruction = FLASH_CMD_SECTOR_ERASE;
  cmd.AddressMode = QSPI_ADDRESS_1_LINE;
  cmd.Address     = address;
  cmd.DataMode    = QSPI_DATA_NONE;
  cmd.DummyCycles = 0;

  if (HAL_QSPI_Command(&hqspi, &cmd, 10000) != HAL_OK)
  {
    Error_Handler();
  }

  QSPI_AutoPollingMemReady();
}

/* erase the whole chip */
void QSPI_EraseChip(void)
{
  QSPI_CommandTypeDef cmd = {0};

  QSPI_WriteEnable();

  QSPI_CommonCfg(&cmd);
  cmd.Instruction = FLASH_CMD_BULK_ERASE;
  cmd.AddressMode = QSPI_ADDRESS_1_LINE;
  cmd.Address     = 0;
  cmd.DataMode    = QSPI_DATA_NONE;
  cmd.DummyCycles = 0;

  if (HAL_QSPI_Command(&hqspi, &cmd, 10000) != HAL_OK)
  {
    Error_Handler();
  }

  QSPI_AutoPollingMemReady();
}

/* program one page (max 256 bytes) */
uint8_t QSPI_WriteBuffer(uint8_t *pBuf, uint32_t writeAddr, uint16_t writeSize)
{
  QSPI_CommandTypeDef cmd = {0};

  QSPI_WriteEnable();

  QSPI_CommonCfg(&cmd);
  cmd.SIOOMode    = QSPI_SIOO_INST_ONLY_FIRST_CMD;
  cmd.Instruction = FLASH_CMD_QUAD_PROG;
  cmd.AddressMode = QSPI_ADDRESS_1_LINE;
  cmd.Address     = writeAddr;
  cmd.DataMode    = QSPI_DATA_4_LINES;
  cmd.NbData      = writeSize;
  cmd.DummyCycles = 0;

  if (HAL_QSPI_Command(&hqspi, &cmd, 10000) != HAL_OK)
  {
    Error_Handler();
  }

  if (HAL_QSPI_Transmit(&hqspi, pBuf, 10000) != HAL_OK)
  {
    Error_Handler();
  }

  QSPI_AutoPollingMemReady();

  return 1;
}

/* read a block of bytes */
void QSPI_ReadBuffer(uint8_t *pBuf, uint32_t readAddr, uint32_t size)
{
  QSPI_CommandTypeDef cmd = {0};

  QSPI_CommonCfg(&cmd);
  cmd.Instruction = FLASH_CMD_QUAD_READ;
  cmd.AddressMode = QSPI_ADDRESS_4_LINES;
  cmd.Address     = readAddr;
  cmd.DataMode    = QSPI_DATA_4_LINES;
  cmd.NbData      = size;
  cmd.DummyCycles = FLASH_QUAD_READ_DUMMY;

  if (HAL_QSPI_Command(&hqspi, &cmd, 10000) != HAL_OK)
  {
    Error_Handler();
  }

  if (HAL_QSPI_Receive(&hqspi, pBuf, 10000) != HAL_OK)
  {
    Error_Handler();
  }
}

/* write enable */
static void QSPI_WriteEnable(void)
{
  QSPI_CommandTypeDef cmd = {0};

  QSPI_CommonCfg(&cmd);
  cmd.Instruction = FLASH_CMD_WRITE_ENABLE;
  cmd.AddressMode = QSPI_ADDRESS_NONE;
  cmd.DataMode    = QSPI_DATA_NONE;
  cmd.DummyCycles = 0;

  if (HAL_QSPI_Command(&hqspi, &cmd, 10000) != HAL_OK)
  {
    Error_Handler();
  }
}

/* poll the status register until the device is ready */
static void QSPI_AutoPollingMemReady(void)
{
  QSPI_CommandTypeDef     cmd  = {0};
  QSPI_AutoPollingTypeDef conf = {0};

  QSPI_CommonCfg(&cmd);
  cmd.Instruction = FLASH_CMD_READ_STATUS;
  cmd.AddressMode = QSPI_ADDRESS_NONE;
  cmd.DataMode    = QSPI_DATA_1_LINE;
  cmd.DummyCycles = 0;

  conf.Mask            = 0x01;
  conf.Match           = 0x00;
  conf.MatchMode       = QSPI_MATCH_MODE_AND;
  conf.StatusBytesSize = 1;
  conf.Interval        = 0x10;
  conf.AutomaticStop   = QSPI_AUTOMATIC_STOP_ENABLE;

  if (HAL_QSPI_AutoPolling(&hqspi, &cmd, &conf, 10000) != HAL_OK)
  {
    Error_Handler();
  }
}

/* memory mapped mode, base address 0x90000000 */
void QSPI_MemoryMapped(void)
{
  QSPI_CommandTypeDef      cmd  = {0};
  QSPI_MemoryMappedTypeDef conf = {0};

  QSPI_CommonCfg(&cmd);
  cmd.Instruction = FLASH_CMD_QUAD_READ;
  cmd.AddressMode = QSPI_ADDRESS_4_LINES;
  cmd.DataMode    = QSPI_DATA_4_LINES;
  cmd.DummyCycles = FLASH_QUAD_READ_DUMMY;

  conf.TimeOutActivation = QSPI_TIMEOUT_COUNTER_DISABLE;
  conf.TimeOutPeriod     = 0;

  if (HAL_QSPI_MemoryMapped(&hqspi, &cmd, &conf) != HAL_OK)
  {
    Error_Handler();
  }
}

/* read the JEDEC id: W25Q64 = 0xEF4017, GD25Q64 = 0xC84017 */
uint32_t QSPI_ReadID(void)
{
  QSPI_CommandTypeDef cmd = {0};
  uint8_t  buf[3];
  uint32_t id;

  QSPI_CommonCfg(&cmd);
  cmd.Instruction = FLASH_CMD_READ_ID;
  cmd.AddressMode = QSPI_ADDRESS_NONE;
  cmd.DataMode    = QSPI_DATA_1_LINE;
  cmd.NbData      = 3;
  cmd.DummyCycles = 0;

  if (HAL_QSPI_Command(&hqspi, &cmd, 10000) != HAL_OK)
  {
    Error_Handler();
  }

  if (HAL_QSPI_Receive(&hqspi, buf, 10000) != HAL_OK)
  {
    Error_Handler();
  }

  id = ((uint32_t)buf[0] << 16) | ((uint32_t)buf[1] << 8) | buf[2];

  return id;
}
