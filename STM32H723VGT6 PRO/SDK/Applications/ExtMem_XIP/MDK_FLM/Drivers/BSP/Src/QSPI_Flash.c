/**
  ******************************************************************************
  * @file    QSPI_Flash.c
  * @brief   W25Q128 driver on OCTOSPI1 (indirect mode) for the Keil FLM.
  *          H723/H725 have no QUADSPI, only OCTOSPI1/OCTOSPI2.
  ******************************************************************************
  */
#include "QSPI_Flash.h"

OSPI_HandleTypeDef hospi;

static void    OSPI_Init(void);
static uint8_t OSPI_Cmd(uint32_t Instruction, uint32_t InstructionMode, uint32_t Address,
                        uint32_t AddressMode, uint32_t AddressSize, uint8_t *pData,
                        uint32_t NbData, uint32_t DataMode, uint32_t DummyCycles);
static uint8_t OSPI_WriteEnable(void);
static uint8_t OSPI_AutoPollingMemReady(uint32_t Timeout);

void HAL_OSPI_MspInit(OSPI_HandleTypeDef *ospiHandle);

/* ------------------------------------------------------------------ init ---- */
static void OSPI_Init(void)
{
  hospi.Instance = OCTOSPI1;

  hospi.Init.FifoThreshold         = 32;
  hospi.Init.DualQuad              = HAL_OSPI_DUALQUAD_DISABLE;
  hospi.Init.MemoryType            = HAL_OSPI_MEMTYPE_MICRON;
  hospi.Init.DeviceSize            = QSPI_FLASH_DEVICE_SIZE;
  hospi.Init.ChipSelectHighTime    = 2;
  hospi.Init.FreeRunningClock      = HAL_OSPI_FREERUNCLK_DISABLE;
  hospi.Init.ClockMode             = HAL_OSPI_CLOCK_MODE_0;
  hospi.Init.WrapSize              = HAL_OSPI_WRAP_NOT_SUPPORTED;
  hospi.Init.ClockPrescaler        = 2;
  hospi.Init.SampleShifting        = HAL_OSPI_SAMPLE_SHIFTING_HALFCYCLE;
  hospi.Init.DelayHoldQuarterCycle = HAL_OSPI_DHQC_DISABLE;
  hospi.Init.ChipSelectBoundary    = 0;
  hospi.Init.DelayBlockBypass      = HAL_OSPI_DELAY_BLOCK_BYPASSED;
  hospi.Init.MaxTran               = 0;
  hospi.Init.Refresh               = 0;

  (void)HAL_OSPI_Init(&hospi);

}

void HAL_OSPI_MspInit(OSPI_HandleTypeDef *ospiHandle)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};

  if (ospiHandle->Instance == OCTOSPI1)
  {
    PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_OSPI;
    PeriphClkInitStruct.OspiClockSelection   = RCC_OSPICLKSOURCE_D1HCLK;
    (void)HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct);

    __HAL_RCC_OCTOSPIM_CLK_ENABLE();
    __HAL_RCC_OSPI1_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOD_CLK_ENABLE();
    __HAL_RCC_GPIOE_CLK_ENABLE();

    GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull      = GPIO_NOPULL;
    GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF9_OCTOSPIM_P1;

    GPIO_InitStruct.Pin = GPIO_PIN_2 | GPIO_PIN_10;                  /* CLK / NCS */
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    GPIO_InitStruct.Pin = GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_13;   /* IO0 / IO1 / IO3 */
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
    GPIO_InitStruct.Pin = GPIO_PIN_2;                                /* IO2 */
    HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);
  }
}

/* --------------------------------------------------------------- helpers ---- */
static uint8_t OSPI_Cmd(uint32_t Instruction, uint32_t InstructionMode, uint32_t Address,
                        uint32_t AddressMode, uint32_t AddressSize, uint8_t *pData,
                        uint32_t NbData, uint32_t DataMode, uint32_t DummyCycles)
{
  OSPI_RegularCmdTypeDef sCommand = {0};

  sCommand.OperationType      = HAL_OSPI_OPTYPE_COMMON_CFG;
  sCommand.FlashId            = HAL_OSPI_FLASH_ID_1;
  sCommand.Instruction        = Instruction;
  sCommand.InstructionMode    = InstructionMode;
  sCommand.InstructionDtrMode = HAL_OSPI_INSTRUCTION_DTR_DISABLE;
  sCommand.Address            = Address;
  sCommand.AddressMode        = AddressMode;
  sCommand.AddressSize        = AddressSize;
  sCommand.AddressDtrMode     = HAL_OSPI_ADDRESS_DTR_DISABLE;
  sCommand.AlternateBytesMode = HAL_OSPI_ALTERNATE_BYTES_NONE;
  sCommand.AlternateBytes     = 0;
  sCommand.AlternateBytesSize = HAL_OSPI_ALTERNATE_BYTES_8_BITS;
  sCommand.DataMode           = DataMode;
  sCommand.DataDtrMode        = HAL_OSPI_DATA_DTR_DISABLE;
  sCommand.DQSMode            = HAL_OSPI_DQS_DISABLE;
  sCommand.NbData             = NbData;
  sCommand.DummyCycles        = DummyCycles;
  sCommand.SIOOMode           = HAL_OSPI_SIOO_INST_EVERY_CMD;

  if (HAL_OSPI_Command(&hospi, &sCommand, 1000U) != HAL_OK)
  {
    return W25Qxx_ERROR_TRANSMIT;
  }
  if ((NbData > 0U) && (pData != NULL))
  {
    if (HAL_OSPI_Receive(&hospi, pData, 5000U) != HAL_OK)
    {
      return W25Qxx_ERROR_TRANSMIT;
    }
  }
  return QSPI_Flash_OK;
}

static uint8_t OSPI_WriteEnable(void)
{
  OSPI_RegularCmdTypeDef sCommand = {0};
  OSPI_AutoPollingTypeDef sConfig = {0};

  sCommand.OperationType      = HAL_OSPI_OPTYPE_COMMON_CFG;
  sCommand.FlashId            = HAL_OSPI_FLASH_ID_1;
  sCommand.InstructionMode    = HAL_OSPI_INSTRUCTION_1_LINE;
  sCommand.Instruction        = QSPI_FLASH_WriteEnable;
  sCommand.InstructionDtrMode = HAL_OSPI_INSTRUCTION_DTR_DISABLE;
  sCommand.AddressMode        = HAL_OSPI_ADDRESS_NONE;
  sCommand.AlternateBytesMode = HAL_OSPI_ALTERNATE_BYTES_NONE;
  sCommand.DataMode           = HAL_OSPI_DATA_NONE;
  sCommand.DummyCycles        = 0;
  sCommand.DQSMode            = HAL_OSPI_DQS_DISABLE;
  sCommand.SIOOMode           = HAL_OSPI_SIOO_INST_EVERY_CMD;

  if (HAL_OSPI_Command(&hospi, &sCommand, 1000U) != HAL_OK)
  {
    return W25Qxx_ERROR_WriteEnable;
  }

  /* wait for WEL */
  sCommand.Instruction  = QSPI_FLASH_ReadStatus_REG1;
  sCommand.DataMode     = HAL_OSPI_DATA_1_LINE;
  sCommand.NbData       = 1;
  if (HAL_OSPI_Command(&hospi, &sCommand, 1000U) != HAL_OK)
  {
    return W25Qxx_ERROR_WriteEnable;
  }

  sConfig.Match           = QSPI_FLASH_REG1_WEL;
  sConfig.Mask            = QSPI_FLASH_REG1_WEL;
  sConfig.MatchMode       = HAL_OSPI_MATCH_MODE_AND;
  sConfig.Interval         = 0x10;
  sConfig.AutomaticStop    = HAL_OSPI_AUTOMATIC_STOP_ENABLE;

  if (HAL_OSPI_AutoPolling(&hospi, &sConfig, 5000U) != HAL_OK)
  {
    return W25Qxx_ERROR_WriteEnable;
  }
  return QSPI_Flash_OK;
}

static uint8_t OSPI_AutoPollingMemReady(uint32_t Timeout)
{
  OSPI_RegularCmdTypeDef sCommand = {0};
  OSPI_AutoPollingTypeDef sConfig = {0};

  sCommand.OperationType      = HAL_OSPI_OPTYPE_COMMON_CFG;
  sCommand.FlashId            = HAL_OSPI_FLASH_ID_1;
  sCommand.InstructionMode    = HAL_OSPI_INSTRUCTION_1_LINE;
  sCommand.Instruction        = QSPI_FLASH_ReadStatus_REG1;
  sCommand.InstructionDtrMode = HAL_OSPI_INSTRUCTION_DTR_DISABLE;
  sCommand.AddressMode        = HAL_OSPI_ADDRESS_NONE;
  sCommand.AlternateBytesMode = HAL_OSPI_ALTERNATE_BYTES_NONE;
  sCommand.DataMode           = HAL_OSPI_DATA_1_LINE;
  sCommand.DataDtrMode        = HAL_OSPI_DATA_DTR_DISABLE;
  sCommand.DummyCycles        = 0;
  sCommand.NbData             = 1;
  sCommand.DQSMode            = HAL_OSPI_DQS_DISABLE;
  sCommand.SIOOMode           = HAL_OSPI_SIOO_INST_EVERY_CMD;

  if (HAL_OSPI_Command(&hospi, &sCommand, 1000U) != HAL_OK)
  {
    return W25Qxx_ERROR_AUTOPOLLING;
  }

  sConfig.Match           = 0x00U;
  sConfig.Mask            = QSPI_FLASH_REG1_BUSY;
  sConfig.MatchMode       = HAL_OSPI_MATCH_MODE_AND;
  sConfig.Interval         = 0x10;
  sConfig.AutomaticStop    = HAL_OSPI_AUTOMATIC_STOP_ENABLE;

  if (HAL_OSPI_AutoPolling(&hospi, &sConfig, Timeout) != HAL_OK)
  {
    return W25Qxx_ERROR_AUTOPOLLING;
  }
  return QSPI_Flash_OK;
}

/* ------------------------------------------------------------------- API ---- */
uint8_t QSPI_Flash_Init(void)
{
  OSPI_Init();
  return QSPI_Flash_Reset();
}

uint8_t QSPI_Flash_Reset(void)
{
  if (OSPI_Cmd(QSPI_FLASH_EnableReset, HAL_OSPI_INSTRUCTION_1_LINE, 0U,
               HAL_OSPI_ADDRESS_NONE, HAL_OSPI_ADDRESS_24_BITS, NULL, 0U,
               HAL_OSPI_DATA_NONE, 0U) != QSPI_Flash_OK) { return W25Qxx_ERROR_INIT; }

  if (OSPI_Cmd(QSPI_FLASH_ResetDevice, HAL_OSPI_INSTRUCTION_1_LINE, 0U,
               HAL_OSPI_ADDRESS_NONE, HAL_OSPI_ADDRESS_24_BITS, NULL, 0U,
               HAL_OSPI_DATA_NONE, 0U) != QSPI_Flash_OK) { return W25Qxx_ERROR_INIT; }

  return OSPI_AutoPollingMemReady(5000U);
}

uint32_t QSPI_Flash_ReadID(void)
{
  uint8_t id[3] = {0, 0, 0};

  if (OSPI_Cmd(QSPI_FLASH_JedecID, HAL_OSPI_INSTRUCTION_1_LINE, 0U,
               HAL_OSPI_ADDRESS_NONE, HAL_OSPI_ADDRESS_24_BITS, id, 3U,
               HAL_OSPI_DATA_1_LINE, 0U) != QSPI_Flash_OK)
  {
    return 0U;
  }
  return ((uint32_t)id[0] << 16) | ((uint32_t)id[1] << 8) | id[2];
}

uint8_t QSPI_Flash_MemoryMappedMode(void)
{
  OSPI_RegularCmdTypeDef   sCommand = {0};
  OSPI_MemoryMappedTypeDef sMemMappedCfg = {0};

  sCommand.OperationType      = HAL_OSPI_OPTYPE_COMMON_CFG;
  sCommand.FlashId            = HAL_OSPI_FLASH_ID_1;
  sCommand.Instruction        = 0x6BU;                     /* quad output fast read */
  sCommand.InstructionMode    = HAL_OSPI_INSTRUCTION_1_LINE;
  sCommand.InstructionDtrMode = HAL_OSPI_INSTRUCTION_DTR_DISABLE;
  sCommand.Address            = 0U;
  sCommand.AddressMode        = HAL_OSPI_ADDRESS_1_LINE;
  sCommand.AddressSize        = HAL_OSPI_ADDRESS_24_BITS;
  sCommand.AddressDtrMode     = HAL_OSPI_ADDRESS_DTR_DISABLE;
  sCommand.AlternateBytesMode = HAL_OSPI_ALTERNATE_BYTES_NONE;
  sCommand.DataMode           = HAL_OSPI_DATA_4_LINES;
  sCommand.DataDtrMode        = HAL_OSPI_DATA_DTR_DISABLE;
  sCommand.NbData             = 0U;
  sCommand.DummyCycles        = 8U;
  sCommand.DQSMode            = HAL_OSPI_DQS_DISABLE;
  sCommand.SIOOMode           = HAL_OSPI_SIOO_INST_EVERY_CMD;

  if (HAL_OSPI_Command(&hospi, &sCommand, 1000U) != HAL_OK)
  {
    return W25Qxx_ERROR_MemoryMapped;
  }

  sMemMappedCfg.TimeOutActivation = HAL_OSPI_TIMEOUT_COUNTER_DISABLE;
  sMemMappedCfg.TimeOutPeriod     = 0U;

  if (HAL_OSPI_MemoryMapped(&hospi, &sMemMappedCfg) != HAL_OK)
  {
    return W25Qxx_ERROR_MemoryMapped;
  }
  return QSPI_Flash_OK;
}

static uint8_t Erase(uint32_t Instruction, uint32_t Address)
{
  if (OSPI_WriteEnable() != QSPI_Flash_OK) { return W25Qxx_ERROR_WriteEnable; }

  if (OSPI_Cmd(Instruction, HAL_OSPI_INSTRUCTION_1_LINE, Address, HAL_OSPI_ADDRESS_1_LINE,
               HAL_OSPI_ADDRESS_24_BITS, NULL, 0U, HAL_OSPI_DATA_NONE, 0U) != QSPI_Flash_OK)
  {
    return W25Qxx_ERROR_Erase;
  }
  return OSPI_AutoPollingMemReady(6000U);
}

uint8_t QSPI_Flash_SectorErase(uint32_t SectorAddress)
{
  return Erase(QSPI_FLASH_SectorErase, SectorAddress);
}

uint8_t QSPI_Flash_BlockErase_32K(uint32_t SectorAddress)
{
  return Erase(QSPI_FLASH_BlockErase_32K, SectorAddress);
}

uint8_t QSPI_Flash_BlockErase_64K(uint32_t SectorAddress)
{
  return Erase(QSPI_FLASH_BlockErase_64K, SectorAddress);
}

uint8_t QSPI_Flash_ChipErase(void)
{
  if (OSPI_WriteEnable() != QSPI_Flash_OK) { return W25Qxx_ERROR_WriteEnable; }

  if (OSPI_Cmd(QSPI_FLASH_BlockErase_ChipErase, HAL_OSPI_INSTRUCTION_1_LINE, 0U,
               HAL_OSPI_ADDRESS_NONE, HAL_OSPI_ADDRESS_24_BITS, NULL, 0U,
               HAL_OSPI_DATA_NONE, 0U) != QSPI_Flash_OK)
  {
    return W25Qxx_ERROR_Erase;
  }
  return OSPI_AutoPollingMemReady(QSPI_ChipErase_TIMEOUT_MAX);
}

uint8_t QSPI_Flash_WritePage(uint8_t *pBuffer, uint32_t WriteAddr, uint16_t NumByteToWrite)
{
  if (OSPI_WriteEnable() != QSPI_Flash_OK) { return W25Qxx_ERROR_WriteEnable; }

  if (OSPI_Cmd(QSPI_FLASH_PageProgram, HAL_OSPI_INSTRUCTION_1_LINE, WriteAddr,
               HAL_OSPI_ADDRESS_1_LINE, HAL_OSPI_ADDRESS_24_BITS, pBuffer, NumByteToWrite,
               HAL_OSPI_DATA_1_LINE, 0U) != QSPI_Flash_OK)
  {
    return W25Qxx_ERROR_TRANSMIT;
  }
  return OSPI_AutoPollingMemReady(1000U);
}

uint8_t QSPI_Flash_WriteBuffer(uint8_t *pData, uint32_t WriteAddr, uint32_t NumByteToWrite)
{
  uint32_t i;
  uint32_t pageRemain;

  for (i = 0U; i < NumByteToWrite; )
  {
    pageRemain = QSPI_FLASH_PageSize - (WriteAddr % QSPI_FLASH_PageSize);
    if (pageRemain > (NumByteToWrite - i)) { pageRemain = NumByteToWrite - i; }

    if (QSPI_Flash_WritePage(&pData[i], WriteAddr, (uint16_t)pageRemain) != QSPI_Flash_OK)
    {
      return W25Qxx_ERROR_TRANSMIT;
    }
    WriteAddr += pageRemain;
    i         += pageRemain;
  }
  return QSPI_Flash_OK;
}

uint8_t QSPI_Flash_ReadBuffer(uint8_t *pBuffer, uint32_t ReadAddr, uint32_t NumByteToRead)
{
  return OSPI_Cmd(QSPI_FLASH_ReadData, HAL_OSPI_INSTRUCTION_1_LINE, ReadAddr,
                  HAL_OSPI_ADDRESS_1_LINE, HAL_OSPI_ADDRESS_24_BITS, pBuffer, NumByteToRead,
                  HAL_OSPI_DATA_1_LINE, 0U);
}
