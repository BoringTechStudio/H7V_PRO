/*
*********************************************************************************************************
*
*   Module   : 8 MB SPI NOR flash driver - OCTOSPI implementation (STM32H723 / H725 / H730)
*   File     : bsp_flash_ospi.c
*
*   Peripheral itself is configured by MX_OCTOSPI_Init() in Core/Src/octospi.c
*
*********************************************************************************************************
*/

#include "bsp_flash.h"
#include "octospi.h"

static void OSPI_WriteEnable(void);
static void OSPI_AutoPollingMemReady(void);

/* fill fields common to every command */
static void OSPI_CommonCfg(OSPI_RegularCmdTypeDef *cmd)
{
  cmd->OperationType         = HAL_OSPI_OPTYPE_COMMON_CFG;
  cmd->FlashId               = HAL_OSPI_FLASH_ID_1;
  cmd->InstructionMode       = HAL_OSPI_INSTRUCTION_1_LINE;
  cmd->InstructionSize       = HAL_OSPI_INSTRUCTION_8_BITS;
  cmd->InstructionDtrMode    = HAL_OSPI_INSTRUCTION_DTR_DISABLE;
  cmd->AddressSize           = HAL_OSPI_ADDRESS_24_BITS;      /* 8 MB part */
  cmd->AddressDtrMode        = HAL_OSPI_ADDRESS_DTR_DISABLE;
  cmd->AlternateBytes        = 0;
  cmd->AlternateBytesMode    = HAL_OSPI_ALTERNATE_BYTES_NONE;
  cmd->AlternateBytesSize    = HAL_OSPI_ALTERNATE_BYTES_8_BITS;
  cmd->AlternateBytesDtrMode = HAL_OSPI_ALTERNATE_BYTES_DTR_DISABLE;
  cmd->DataDtrMode           = HAL_OSPI_DATA_DTR_DISABLE;
  cmd->DQSMode               = HAL_OSPI_DQS_DISABLE;
  cmd->SIOOMode              = HAL_OSPI_SIOO_INST_EVERY_CMD;
}

/* erase one 4 KB sector */
void QSPI_EraseSector(uint32_t address)
{
  OSPI_RegularCmdTypeDef cmd = {0};

  OSPI_WriteEnable();

  OSPI_CommonCfg(&cmd);
  cmd.Instruction = FLASH_CMD_SECTOR_ERASE;
  cmd.AddressMode = HAL_OSPI_ADDRESS_1_LINE;
  cmd.Address     = address;
  cmd.DataMode    = HAL_OSPI_DATA_NONE;
  cmd.DummyCycles = 0;

  if (HAL_OSPI_Command(&hospi, &cmd, 10000) != HAL_OK)
  {
    Error_Handler();
  }

  OSPI_AutoPollingMemReady();
}

/* erase the whole chip */
void QSPI_EraseChip(void)
{
  OSPI_RegularCmdTypeDef cmd = {0};

  OSPI_WriteEnable();

  OSPI_CommonCfg(&cmd);
  cmd.Instruction = FLASH_CMD_BULK_ERASE;
  cmd.AddressMode = HAL_OSPI_ADDRESS_1_LINE;
  cmd.Address     = 0;
  cmd.DataMode    = HAL_OSPI_DATA_NONE;
  cmd.DummyCycles = 0;

  if (HAL_OSPI_Command(&hospi, &cmd, 10000) != HAL_OK)
  {
    Error_Handler();
  }

  OSPI_AutoPollingMemReady();
}

/* program one page (max 256 bytes) */
uint8_t QSPI_WriteBuffer(uint8_t *pBuf, uint32_t writeAddr, uint16_t writeSize)
{
  OSPI_RegularCmdTypeDef cmd = {0};

  OSPI_WriteEnable();

  OSPI_CommonCfg(&cmd);
  cmd.SIOOMode    = HAL_OSPI_SIOO_INST_ONLY_FIRST_CMD;
  cmd.Instruction = FLASH_CMD_QUAD_PROG;
  cmd.AddressMode = HAL_OSPI_ADDRESS_1_LINE;
  cmd.Address     = writeAddr;
  cmd.DataMode    = HAL_OSPI_DATA_4_LINES;
  cmd.NbData      = writeSize;
  cmd.DummyCycles = 0;

  if (HAL_OSPI_Command(&hospi, &cmd, 10000) != HAL_OK)
  {
    Error_Handler();
  }

  if (HAL_OSPI_Transmit(&hospi, pBuf, 10000) != HAL_OK)
  {
    Error_Handler();
  }

  OSPI_AutoPollingMemReady();

  return 1;
}

/* read a block of bytes */
void QSPI_ReadBuffer(uint8_t *pBuf, uint32_t readAddr, uint32_t size)
{
  OSPI_RegularCmdTypeDef cmd = {0};

  OSPI_CommonCfg(&cmd);
  cmd.Instruction = FLASH_CMD_QUAD_READ;
  cmd.AddressMode = HAL_OSPI_ADDRESS_4_LINES;
  cmd.Address     = readAddr;
  cmd.DataMode    = HAL_OSPI_DATA_4_LINES;
  cmd.NbData      = size;
  cmd.DummyCycles = FLASH_QUAD_READ_DUMMY;

  if (HAL_OSPI_Command(&hospi, &cmd, 10000) != HAL_OK)
  {
    Error_Handler();
  }

  if (HAL_OSPI_Receive(&hospi, pBuf, 10000) != HAL_OK)
  {
    Error_Handler();
  }
}

/* write enable */
static void OSPI_WriteEnable(void)
{
  OSPI_RegularCmdTypeDef cmd = {0};

  OSPI_CommonCfg(&cmd);
  cmd.Instruction = FLASH_CMD_WRITE_ENABLE;
  cmd.AddressMode = HAL_OSPI_ADDRESS_NONE;
  cmd.DataMode    = HAL_OSPI_DATA_NONE;
  cmd.DummyCycles = 0;

  if (HAL_OSPI_Command(&hospi, &cmd, 10000) != HAL_OK)
  {
    Error_Handler();
  }
}

/* poll the status register until the device is ready */
static void OSPI_AutoPollingMemReady(void)
{
  OSPI_RegularCmdTypeDef  cmd  = {0};
  OSPI_AutoPollingTypeDef conf = {0};

  OSPI_CommonCfg(&cmd);
  cmd.Instruction = FLASH_CMD_READ_STATUS;
  cmd.AddressMode = HAL_OSPI_ADDRESS_NONE;
  cmd.DataMode    = HAL_OSPI_DATA_1_LINE;
  cmd.NbData      = 1;
  cmd.DummyCycles = 0;

  if (HAL_OSPI_Command(&hospi, &cmd, 10000) != HAL_OK)
  {
    Error_Handler();
  }

  conf.Mask          = 0x01;
  conf.Match         = 0x00;
  conf.MatchMode     = HAL_OSPI_MATCH_MODE_AND;
  conf.Interval      = 0x10;
  conf.AutomaticStop = HAL_OSPI_AUTOMATIC_STOP_ENABLE;

  if (HAL_OSPI_AutoPolling(&hospi, &conf, 10000) != HAL_OK)
  {
    Error_Handler();
  }
}

/* memory mapped mode, base address 0x90000000 */
void QSPI_MemoryMapped(void)
{
  OSPI_RegularCmdTypeDef   cmd  = {0};
  OSPI_MemoryMappedTypeDef conf = {0};

  OSPI_CommonCfg(&cmd);
  cmd.Instruction = FLASH_CMD_QUAD_READ;
  cmd.AddressMode = HAL_OSPI_ADDRESS_4_LINES;
  cmd.DataMode    = HAL_OSPI_DATA_4_LINES;
  cmd.NbData      = 0;
  cmd.DummyCycles = FLASH_QUAD_READ_DUMMY;

  if (HAL_OSPI_Command(&hospi, &cmd, 10000) != HAL_OK)
  {
    Error_Handler();
  }

  conf.TimeOutActivation = HAL_OSPI_TIMEOUT_COUNTER_DISABLE;
  conf.TimeOutPeriod     = 0;

  if (HAL_OSPI_MemoryMapped(&hospi, &conf) != HAL_OK)
  {
    Error_Handler();
  }
}

/* read the JEDEC id: W25Q64 = 0xEF4017, GD25Q64 = 0xC84017 */
uint32_t QSPI_ReadID(void)
{
  OSPI_RegularCmdTypeDef cmd = {0};
  uint8_t  buf[3];
  uint32_t id;

  OSPI_CommonCfg(&cmd);
  cmd.Instruction = FLASH_CMD_READ_ID;
  cmd.AddressMode = HAL_OSPI_ADDRESS_NONE;
  cmd.DataMode    = HAL_OSPI_DATA_1_LINE;
  cmd.NbData      = 3;
  cmd.DummyCycles = 0;

  if (HAL_OSPI_Command(&hospi, &cmd, 10000) != HAL_OK)
  {
    Error_Handler();
  }

  if (HAL_OSPI_Receive(&hospi, buf, 10000) != HAL_OK)
  {
    Error_Handler();
  }

  id = ((uint32_t)buf[0] << 16) | ((uint32_t)buf[1] << 8) | buf[2];

  return id;
}
