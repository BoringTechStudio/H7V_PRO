/**
  ******************************************************************************
  * @file    OCTOSPI main.c  (rewritten from QSPI example for H723 OCTOSPI1)
  * @brief   W25Q64/128 read/write via OCTOSPI1 HAL (H7V_NANO board).
  ******************************************************************************
  */
#include "main.h"

OSPI_HandleTypeDef OSPIHandle;
__IO uint8_t CmdCplt, RxCplt, TxCplt, StatusMatch;

uint8_t aTxBuffer[] = " ****OCTOSPI W25Q128 communication****  ****OCTOSPI W25Q128 communication****  ****OCTOSPI W25Q128 communication****  ****OCTOSPI W25Q128 communication**** ";
uint8_t aRxBuffer[BUFFERSIZE];

static void MPU_Config(void);
static void SystemClock_Config(void);
void Error_Handler(void);
static void CPU_CACHE_Enable(void);
static void OSPI_WriteEnable(OSPI_HandleTypeDef *hospi);
static void OSPI_AutoPollingMemReady(OSPI_HandleTypeDef *hospi);

int main(void)
{
  OSPI_RegularCmdTypeDef sCommand = {0};
  uint32_t address = 0;
  uint16_t index;
  __IO uint8_t step = 0;

  MPU_Config();
  CPU_CACHE_Enable();
  HAL_Init();
  SystemClock_Config();

  BSP_LED_Init(LED1);
  BSP_LED_Init(LED3);
  BSP_LED_Init(LED2);

  OSPIHandle.Instance = OCTOSPI1;
  HAL_OSPI_DeInit(&OSPIHandle);

  OSPIHandle.Init.FifoThreshold          = 1;
  OSPIHandle.Init.DualQuad               = HAL_OSPI_DUALQUAD_DISABLE;
  OSPIHandle.Init.MemoryType             = HAL_OSPI_MEMTYPE_MICRON;
  OSPIHandle.Init.DeviceSize             = 23;
  OSPIHandle.Init.ChipSelectHighTime     = 1;
  OSPIHandle.Init.FreeRunningClock       = HAL_OSPI_FREERUNCLK_DISABLE;
  OSPIHandle.Init.ClockMode              = HAL_OSPI_CLOCK_MODE_3;
  OSPIHandle.Init.WrapSize               = HAL_OSPI_WRAP_NOT_SUPPORTED;
  OSPIHandle.Init.ClockPrescaler         = 2;
  OSPIHandle.Init.SampleShifting         = HAL_OSPI_SAMPLE_SHIFTING_NONE;
  OSPIHandle.Init.DelayHoldQuarterCycle  = HAL_OSPI_DHQC_DISABLE;
  OSPIHandle.Init.ChipSelectBoundary     = 0;
  OSPIHandle.Init.DelayBlockBypass       = HAL_OSPI_DELAY_BLOCK_BYPASSED;
  OSPIHandle.Init.MaxTran                = 0;
  OSPIHandle.Init.Refresh                = 0;

  if (HAL_OSPI_Init(&OSPIHandle) != HAL_OK) Error_Handler();

  sCommand.OperationType      = HAL_OSPI_OPTYPE_COMMON_CFG;
  sCommand.FlashId            = HAL_OSPI_FLASH_ID_1;
  sCommand.InstructionMode    = HAL_OSPI_INSTRUCTION_1_LINE;
  sCommand.InstructionSize    = HAL_OSPI_INSTRUCTION_8_BITS;
  sCommand.InstructionDtrMode = HAL_OSPI_INSTRUCTION_DTR_DISABLE;
  sCommand.AddressSize        = HAL_OSPI_ADDRESS_24_BITS;
  sCommand.AddressDtrMode     = HAL_OSPI_ADDRESS_DTR_DISABLE;
  sCommand.AlternateBytesMode = HAL_OSPI_ALTERNATE_BYTES_NONE;
  sCommand.DataDtrMode        = HAL_OSPI_DATA_DTR_DISABLE;
  sCommand.DQSMode            = HAL_OSPI_DQS_DISABLE;
  sCommand.SIOOMode           = HAL_OSPI_SIOO_INST_EVERY_CMD;
  while (1)
  {
    switch (step)
    {
      case 0:
        CmdCplt = 0;
        for (index = 0; index < BUFFERSIZE; index++) { aRxBuffer[index] = 0; }

        OSPI_WriteEnable(&OSPIHandle);

        sCommand.Instruction = SECTOR_ERASE_CMD;
        sCommand.AddressMode = HAL_OSPI_ADDRESS_1_LINE;
        sCommand.Address     = address;
        sCommand.DataMode    = HAL_OSPI_DATA_NONE;
        sCommand.DummyCycles = 0;

        if (HAL_OSPI_Command_IT(&OSPIHandle, &sCommand) != HAL_OK) Error_Handler();
        step++;
        break;

      case 1:
        if (CmdCplt != 0)
        {
          CmdCplt = 0;
          StatusMatch = 0;
          OSPI_AutoPollingMemReady(&OSPIHandle);
          step++;
        }
        break;

      case 2:
        if (StatusMatch != 0)
        {
          StatusMatch = 0;
          TxCplt = 0;

          OSPI_WriteEnable(&OSPIHandle);

          sCommand.Instruction = QUAD_IN_FAST_PROG_CMD;
          sCommand.AddressMode = HAL_OSPI_ADDRESS_1_LINE;
          sCommand.Address     = address;
          sCommand.DataMode    = HAL_OSPI_DATA_4_LINES;
          sCommand.NbData      = BUFFERSIZE;

          if (HAL_OSPI_Command(&OSPIHandle, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK) Error_Handler();          if (HAL_OSPI_Transmit_DMA(&OSPIHandle, aTxBuffer) != HAL_OK) Error_Handler();          step++;
        }
        break;

      case 3:
        if (TxCplt != 0)
        {
          TxCplt = 0;
          StatusMatch = 0;
          OSPI_AutoPollingMemReady(&OSPIHandle);
          step++;
        }
        break;

      case 4:
        if (StatusMatch != 0)
        {
          StatusMatch = 0;
          RxCplt = 0;

          sCommand.Instruction = QUAD_OUT_FAST_READ_CMD;
          sCommand.AddressMode = HAL_OSPI_ADDRESS_1_LINE;
          sCommand.Address     = address;
          sCommand.DataMode    = HAL_OSPI_DATA_4_LINES;
          sCommand.NbData      = BUFFERSIZE;
          sCommand.DummyCycles = DUMMY_CLOCK_CYCLES_READ_QUAD;

          if (HAL_OSPI_Command(&OSPIHandle, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK) Error_Handler();          if (HAL_OSPI_Receive_DMA(&OSPIHandle, aRxBuffer) != HAL_OK) Error_Handler();          step++;
        }
        break;

      case 5:
        if (RxCplt != 0)
        {
          RxCplt = 0;
          for (index = 0; index < BUFFERSIZE; index++)
          {
            if (aRxBuffer[index] != aTxBuffer[index]) { BSP_LED_On(LED2); }
          }
          BSP_LED_Toggle(LED1);
          address += 256;
          if (address >= 0x800000) { address = 0; }
          step = 0;
        }
        break;

      default:
        Error_Handler();
    }
  }}

void HAL_OSPI_CmdCpltCallback(OSPI_HandleTypeDef *hospi)  { CmdCplt++; }
void HAL_OSPI_RxCpltCallback(OSPI_HandleTypeDef *hospi)  { RxCplt++; }
void HAL_OSPI_TxCpltCallback(OSPI_HandleTypeDef *hospi)  { TxCplt++; }
void HAL_OSPI_StatusMatchCallback(OSPI_HandleTypeDef *hospi) { StatusMatch++; }

static void OSPI_WriteEnable(OSPI_HandleTypeDef *hospi)
{
  OSPI_RegularCmdTypeDef  sCommand = {0};
  OSPI_AutoPollingTypeDef sConfig = {0};

  sCommand.OperationType      = HAL_OSPI_OPTYPE_COMMON_CFG;
  sCommand.FlashId            = HAL_OSPI_FLASH_ID_1;
  sCommand.Instruction        = WRITE_ENABLE_CMD;
  sCommand.InstructionMode    = HAL_OSPI_INSTRUCTION_1_LINE;
  sCommand.InstructionSize    = HAL_OSPI_INSTRUCTION_8_BITS;
  sCommand.InstructionDtrMode = HAL_OSPI_INSTRUCTION_DTR_DISABLE;
  sCommand.AddressMode        = HAL_OSPI_ADDRESS_NONE;
  sCommand.AlternateBytesMode = HAL_OSPI_ALTERNATE_BYTES_NONE;
  sCommand.DataMode           = HAL_OSPI_DATA_NONE;
  sCommand.DummyCycles        = 0;
  sCommand.DQSMode            = HAL_OSPI_DQS_DISABLE;
  sCommand.SIOOMode           = HAL_OSPI_SIOO_INST_EVERY_CMD;

  if (HAL_OSPI_Command(hospi, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK) Error_Handler();

  sCommand.Instruction = READ_STATUS_REG_CMD;
  sCommand.DataMode    = HAL_OSPI_DATA_1_LINE;
  sCommand.NbData      = 1;
  sCommand.DummyCycles = 0;

  if (HAL_OSPI_Command(hospi, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK) Error_Handler();

  sConfig.Match         = 0x02;
  sConfig.Mask          = 0x02;
  sConfig.MatchMode     = HAL_OSPI_MATCH_MODE_AND;
  sConfig.Interval      = 0x10;
  sConfig.AutomaticStop = HAL_OSPI_AUTOMATIC_STOP_ENABLE;

  if (HAL_OSPI_AutoPolling(hospi, &sConfig, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK) Error_Handler();
}

static void OSPI_AutoPollingMemReady(OSPI_HandleTypeDef *hospi)
{
  OSPI_RegularCmdTypeDef  sCommand = {0};
  OSPI_AutoPollingTypeDef sConfig = {0};

  sCommand.OperationType      = HAL_OSPI_OPTYPE_COMMON_CFG;
  sCommand.FlashId            = HAL_OSPI_FLASH_ID_1;
  sCommand.Instruction        = READ_STATUS_REG_CMD;
  sCommand.InstructionMode    = HAL_OSPI_INSTRUCTION_1_LINE;
  sCommand.InstructionSize    = HAL_OSPI_INSTRUCTION_8_BITS;
  sCommand.InstructionDtrMode = HAL_OSPI_INSTRUCTION_DTR_DISABLE;
  sCommand.AddressMode        = HAL_OSPI_ADDRESS_NONE;
  sCommand.AlternateBytesMode = HAL_OSPI_ALTERNATE_BYTES_NONE;
  sCommand.DataMode           = HAL_OSPI_DATA_1_LINE;
  sCommand.DataDtrMode        = HAL_OSPI_DATA_DTR_DISABLE;
  sCommand.NbData             = 1;
  sCommand.DummyCycles        = 0;
  sCommand.DQSMode            = HAL_OSPI_DQS_DISABLE;
  sCommand.SIOOMode           = HAL_OSPI_SIOO_INST_EVERY_CMD;

  if (HAL_OSPI_Command(hospi, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK) Error_Handler();

  sConfig.Match         = 0x00;
  sConfig.Mask          = 0x01;
  sConfig.MatchMode     = HAL_OSPI_MATCH_MODE_AND;
  sConfig.Interval      = 0x10;
  sConfig.AutomaticStop = HAL_OSPI_AUTOMATIC_STOP_ENABLE;

  if (HAL_OSPI_AutoPolling_IT(hospi, &sConfig) != HAL_OK) Error_Handler();
}

static void SystemClock_Config(void)
{
  RCC_ClkInitTypeDef RCC_ClkInitStruct;
  RCC_OscInitTypeDef RCC_OscInitStruct;
  HAL_StatusTypeDef ret = HAL_OK;

  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);
  while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSIState = RCC_HSI_OFF;
  RCC_OscInitStruct.CSIState = RCC_CSI_OFF;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 5;
  RCC_OscInitStruct.PLL.PLLN = 160;
  RCC_OscInitStruct.PLL.PLLFRACN = 0;
  RCC_OscInitStruct.PLL.PLLP = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1VCOWIDE;
  RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_2;
  ret = HAL_RCC_OscConfig(&RCC_OscInitStruct);
  if (ret != HAL_OK) { while(1) { ; } }

  RCC_ClkInitStruct.ClockType = (RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_D1PCLK1 | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2 | RCC_CLOCKTYPE_D3PCLK1);
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;
  RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;
  ret = HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4);
  if (ret != HAL_OK) { while(1) { ; } }

  __HAL_RCC_CSI_ENABLE();
  __HAL_RCC_SYSCFG_CLK_ENABLE();
  HAL_EnableCompensationCell();
}

void Error_Handler(void)
{
  BSP_LED_On(LED3);
  while(1) { }
}

static void CPU_CACHE_Enable(void)
{
  SCB_EnableICache();
  SCB_EnableDCache();
}

static void MPU_Config(void)
{
  MPU_Region_InitTypeDef MPU_InitStruct;

  HAL_MPU_Disable();

  MPU_InitStruct.Enable = MPU_REGION_ENABLE;
  MPU_InitStruct.BaseAddress = 0x00;
  MPU_InitStruct.Size = MPU_REGION_SIZE_4GB;
  MPU_InitStruct.AccessPermission = MPU_REGION_NO_ACCESS;
  MPU_InitStruct.IsBufferable = MPU_ACCESS_NOT_BUFFERABLE;
  MPU_InitStruct.IsCacheable = MPU_ACCESS_NOT_CACHEABLE;
  MPU_InitStruct.IsShareable = MPU_ACCESS_SHAREABLE;
  MPU_InitStruct.Number = MPU_REGION_NUMBER0;
  MPU_InitStruct.TypeExtField = MPU_TEX_LEVEL0;
  MPU_InitStruct.SubRegionDisable = 0x87;
  MPU_InitStruct.DisableExec = MPU_INSTRUCTION_ACCESS_DISABLE;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);

  MPU_InitStruct.Enable = MPU_REGION_ENABLE;
  MPU_InitStruct.BaseAddress = 0x24000000;
  MPU_InitStruct.Size = MPU_REGION_SIZE_512KB;
  MPU_InitStruct.AccessPermission = MPU_REGION_FULL_ACCESS;
  MPU_InitStruct.IsBufferable = MPU_ACCESS_NOT_BUFFERABLE;
  MPU_InitStruct.IsCacheable = MPU_ACCESS_NOT_CACHEABLE;
  MPU_InitStruct.IsShareable = MPU_ACCESS_NOT_SHAREABLE;
  MPU_InitStruct.Number = MPU_REGION_NUMBER1;
  MPU_InitStruct.TypeExtField = MPU_TEX_LEVEL1;
  MPU_InitStruct.SubRegionDisable = 0x00;
  MPU_InitStruct.DisableExec = MPU_INSTRUCTION_ACCESS_ENABLE;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);

  HAL_MPU_Enable(MPU_PRIVILEGED_DEFAULT);
}