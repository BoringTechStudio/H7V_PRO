/**
  ******************************************************************************
  * @file    qspi_xip.c
  * @brief   QUADSPI start-up for the ExtMem bootloader: the application image is
  *          stored in the on-board QSPI NOR flash and executed in place (XIP)
  *          from address 0x90000000.
  *
  *          Board wiring (identical on H7Z_NANO / H7V_NANO / H7V_PRO):
  *            CLK  PB2   NCS PB10   IO0 PD11   IO1 PD12   IO2 PE2   IO3 PD13
  *          Part: W25Q128 (16 MB) or GD25Q64 (8 MB) - quad read 0x6B works on both.
  ******************************************************************************
  */
#include "stm32h7xx_hal.h"
#include "memory.h"

#define QSPI_FLASH_SIZE     23U     /* 2^(23+1) = 16 MB (use 22 for an 8 MB GD25Q64) */

QSPI_HandleTypeDef hqspi;

static void MX_QUADSPI_Init(void);
void HAL_QSPI_MspInit(QSPI_HandleTypeDef *hqspi);

/**
  * @brief  Initialise the QSPI NOR flash and switch it to memory-mapped mode.
  * @param  Mode : QSPI_MODE (only XiP mode is used by this port)
  * @retval MEMORY_OK / MEMORY_ERROR
  */
uint32_t QSPI_Startup(uint32_t Mode)
{
  QSPI_CommandTypeDef      s_command;
  QSPI_MemoryMappedTypeDef s_mem_mapped_cfg;

  (void)Mode;

  MX_QUADSPI_Init();

  /* ---- memory mapped read: 0x6B quad output fast read, 8 dummy cycles ---- */
  s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
  s_command.Instruction       = 0x6BU;
  s_command.AddressMode       = QSPI_ADDRESS_1_LINE;
  s_command.AddressSize       = QSPI_ADDRESS_24_BITS;
  s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
  s_command.DataMode          = QSPI_DATA_4_LINES;
  s_command.DummyCycles       = 8U;
  s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
  s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
  s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;

  s_mem_mapped_cfg.TimeOutActivation = QSPI_TIMEOUT_COUNTER_DISABLE;
  s_mem_mapped_cfg.TimeOutPeriod     = 0U;

  if (HAL_QSPI_MemoryMapped(&hqspi, &s_command, &s_mem_mapped_cfg) != HAL_OK)
  {
    return MEMORY_ERROR;
  }
  return MEMORY_OK;
}

/**
  * @brief  QUADSPI controller initialisation.
  */
static void MX_QUADSPI_Init(void)
{
  hqspi.Instance = QUADSPI;

  hqspi.Init.ClockPrescaler     = 2U;
  hqspi.Init.FifoThreshold      = 32U;
  hqspi.Init.SampleShifting     = QSPI_SAMPLE_SHIFTING_HALFCYCLE;
  hqspi.Init.FlashSize          = QSPI_FLASH_SIZE;
  hqspi.Init.ChipSelectHighTime = QSPI_CS_HIGH_TIME_2_CYCLE;
  hqspi.Init.ClockMode          = QSPI_CLOCK_MODE_0;
  hqspi.Init.FlashID            = QSPI_FLASH_ID_1;
  hqspi.Init.DualFlash          = QSPI_DUALFLASH_DISABLE;

  if (HAL_QSPI_Init(&hqspi) != HAL_OK)
  {
    while (1) { }
  }
}

/**
  * @brief  QUADSPI GPIO / clock configuration (board pins).
  */
void HAL_QSPI_MspInit(QSPI_HandleTypeDef *qspiHandle)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  if (qspiHandle->Instance == QUADSPI)
  {
    __HAL_RCC_QSPI_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOD_CLK_ENABLE();
    __HAL_RCC_GPIOE_CLK_ENABLE();

    GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull      = GPIO_NOPULL;
    GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF9_QUADSPI;

    GPIO_InitStruct.Pin = GPIO_PIN_2;                 /* CLK  */
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    GPIO_InitStruct.Pin = GPIO_PIN_10;                /* NCS  */
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    GPIO_InitStruct.Pin = GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_13;   /* IO0 / IO1 / IO3 */
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
    GPIO_InitStruct.Pin = GPIO_PIN_2;                 /* IO2  */
    HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);
  }
}