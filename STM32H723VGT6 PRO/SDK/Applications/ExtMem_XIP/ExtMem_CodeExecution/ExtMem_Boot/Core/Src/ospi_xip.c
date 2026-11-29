/**
  ******************************************************************************
  * @file    ospi_xip.c
  * @brief   OCTOSPI start-up for the ExtMem boot loader (STM32H723).
  *          The H723 has no QUADSPI: the on-board W25Q128 NOR flash is driven by
  *          OCTOSPI1 and mapped at 0x90000000 so the application runs in place.
  *
  *          Board wiring (H7Z_NANO / H7V_NANO):
  *            CLK PB2   NCS PB10   IO0 PD11   IO1 PD12   IO2 PE2   IO3 PD13
  ******************************************************************************
  */
#include "stm32h7xx_hal.h"
#include "memory.h"

OSPI_HandleTypeDef hospi;

static void MX_OCTOSPI1_Init(void);

/**
  * @brief  Initialise the NOR flash and switch OCTOSPI1 to memory-mapped mode.
  * @param  Mode : OSPI_MODE (only the XiP mode is used by this port)
  * @retval MEMORY_OK / MEMORY_ERROR
  */
uint32_t OSPI_Startup(uint32_t Mode)
{
  OSPI_RegularCmdTypeDef   s_command;
  OSPI_MemoryMappedTypeDef s_mem_mapped_cfg;

  (void)Mode;

  MX_OCTOSPI1_Init();

  /* ---- memory mapped read: 0x6B quad output fast read, 8 dummy cycles ---- */
  s_command.OperationType         = HAL_OSPI_OPTYPE_COMMON_CFG;
  s_command.FlashId               = HAL_OSPI_FLASH_ID_1;
  s_command.Instruction           = 0x6BU;
  s_command.InstructionMode       = HAL_OSPI_INSTRUCTION_1_LINE;
  s_command.InstructionSize       = HAL_OSPI_INSTRUCTION_8_BITS;
  s_command.InstructionDtrMode    = HAL_OSPI_INSTRUCTION_DTR_DISABLE;
  s_command.Address               = 0U;
  s_command.AddressMode           = HAL_OSPI_ADDRESS_1_LINE;
  s_command.AddressSize           = HAL_OSPI_ADDRESS_24_BITS;
  s_command.AddressDtrMode        = HAL_OSPI_ADDRESS_DTR_DISABLE;
  s_command.AlternateBytesMode    = HAL_OSPI_ALTERNATE_BYTES_NONE;
  s_command.AlternateBytes        = 0U;
  s_command.AlternateBytesSize    = HAL_OSPI_ALTERNATE_BYTES_8_BITS;
  s_command.AlternateBytesDtrMode = HAL_OSPI_ALTERNATE_BYTES_DTR_DISABLE;
  s_command.DataMode              = HAL_OSPI_DATA_4_LINES;
  s_command.NbData                = 0U;
  s_command.DataDtrMode           = HAL_OSPI_DATA_DTR_DISABLE;
  s_command.DummyCycles           = 8U;
  s_command.DQSMode               = HAL_OSPI_DQS_DISABLE;
  s_command.SIOOMode              = HAL_OSPI_SIOO_INST_EVERY_CMD;

  if (HAL_OSPI_Command(&hospi, &s_command, 1000U) != HAL_OK)
  {
    return MEMORY_ERROR;
  }

  s_mem_mapped_cfg.TimeOutActivation = HAL_OSPI_TIMEOUT_COUNTER_DISABLE;
  s_mem_mapped_cfg.TimeOutPeriod     = 0U;

  if (HAL_OSPI_MemoryMapped(&hospi, &s_mem_mapped_cfg) != HAL_OK)
  {
    return MEMORY_ERROR;
  }
  return MEMORY_OK;
}

/**
  * @brief  OCTOSPI1 controller initialisation (16 MB W25Q128, 24-bit address).
  */
static void MX_OCTOSPI1_Init(void)
{
  hospi.Instance = OCTOSPI1;

  hospi.Init.FifoThreshold         = 32;
  hospi.Init.DualQuad              = HAL_OSPI_DUALQUAD_DISABLE;
  hospi.Init.MemoryType            = HAL_OSPI_MEMTYPE_MICRON;
  hospi.Init.DeviceSize            = 24;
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

  if (HAL_OSPI_Init(&hospi) != HAL_OK)
  {
    while (1) { }
  }

}

/**
  * @brief  OCTOSPI1 clock source and board pins.
  */
void HAL_OSPI_MspInit(OSPI_HandleTypeDef *ospiHandle)
{
  GPIO_InitTypeDef         GPIO_InitStruct    = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};

  if (ospiHandle->Instance == OCTOSPI1)
  {
    PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_OSPI;
    PeriphClkInitStruct.OspiClockSelection   = RCC_OSPICLKSOURCE_D1HCLK;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
    {
      while (1) { }
    }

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
