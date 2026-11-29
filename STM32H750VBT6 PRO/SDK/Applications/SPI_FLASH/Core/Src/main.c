/**
  ******************************************************************************
  * @file    main.c
  * @brief   SPI Flash (W25Q) demo for H7V_PRO board, based on SFUD.
  *
  *          Hardware: W25Q128 connected to SPI2
  *                    SCK PB13 / MISO PB15 / MOSI PB14 / CS PB12
  *          Console : USART1 PA9 (TX) / PA10 (RX), 115200 8N1
  *
  *          The demo detects the flash through SFDP (falls back to the built-in
  *          chip table), then runs an erase / write / read / verify pass on the
  *          first sector and reports the result on the UART and the RGB LED.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "spi.h"

#include <stdio.h>
#include <string.h>

#include <sfud.h>

/* Private define ------------------------------------------------------------*/
#define SFUD_DEMO_TEST_BUFFER_SIZE      256U
#define SFUD_DEMO_TEST_ADDR             0x000000U

/* Private macro -------------------------------------------------------------*/
#ifdef __GNUC__
#define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#else
#define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
#endif /* __GNUC__ */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef UartHandle;

static uint8_t sfud_demo_test_buf[SFUD_DEMO_TEST_BUFFER_SIZE];

/* Private function prototypes -----------------------------------------------*/
static void MPU_Config(void);
static void SystemClock_Config(void);
static void CPU_CACHE_Enable(void);
static void SPI_Flash_Test(void);
void Error_Handler(void);

/* Private user code ---------------------------------------------------------*/

/**
  * @brief  Dump a buffer as 16-byte rows through printf.
  */
static void dump_buffer(uint32_t addr, const uint8_t *buf, uint32_t len)
{
  uint32_t i;

  for (i = 0U; i < len; i++)
  {
    if ((i % 16U) == 0U)
    {
      printf("[%08lX] ", (unsigned long)(addr + i));
    }
    printf("%02X ", (unsigned)buf[i]);
    if (((i + 1U) % 16U) == 0U || (i == (len - 1U)))
    {
      printf("\r\n");
    }
  }
}

/**
  * @brief  Detect the SPI flash and run an erase / write / read / verify pass.
  */
static void SPI_Flash_Test(void)
{
  sfud_err result;
  const sfud_flash *flash;
  uint32_t i;
  uint32_t error = 0U;

  printf("\r\n===== STM32 SPI Flash (W25Q) test =====\r\n");
  printf("Pins: SCK PB13 / MISO PB15 / MOSI PB14 / CS PB12\r\n");

  if (sfud_init() != SFUD_SUCCESS)
  {
    printf("SFUD init failed: no flash detected on SPI2!\r\n");
    BSP_LED_On(LED_RED);
    return;
  }

  flash = sfud_get_device(SFUD_W25_DEVICE_INDEX);
  if (flash == NULL)
  {
    printf("SFUD device handle is NULL!\r\n");
    BSP_LED_On(LED_RED);
    return;
  }

  printf("Flash name       : %s\r\n", flash->name);
  printf("Capacity         : %lu KB (%lu MB)\r\n",
         (unsigned long)(flash->chip.capacity / 1024U),
         (unsigned long)(flash->chip.capacity / (1024U * 1024U)));
  printf("Erase granularity: %lu bytes\r\n", (unsigned long)flash->chip.erase_gran);
  printf("JEDEC ID         : %02X %02X %02X\r\n",
         (unsigned)flash->chip.mf_id, (unsigned)flash->chip.type_id,
         (unsigned)flash->chip.capacity_id);

  for (i = 0U; i < SFUD_DEMO_TEST_BUFFER_SIZE; i++)
  {
    sfud_demo_test_buf[i] = (uint8_t)(i & 0xFFU);
  }

  /* 1. erase */
  result = sfud_erase(flash, SFUD_DEMO_TEST_ADDR, SFUD_DEMO_TEST_BUFFER_SIZE);
  if (result == SFUD_SUCCESS)
  {
    printf("Erase OK  : addr 0x%08lX size %lu\r\n",
           (unsigned long)SFUD_DEMO_TEST_ADDR,
           (unsigned long)SFUD_DEMO_TEST_BUFFER_SIZE);
  }
  else
  {
    printf("Erase FAIL: err %d\r\n", (int)result);
    BSP_LED_On(LED_RED);
    return;
  }

  /* 2. write */
  result = sfud_write(flash, SFUD_DEMO_TEST_ADDR, SFUD_DEMO_TEST_BUFFER_SIZE,
                      sfud_demo_test_buf);
  if (result == SFUD_SUCCESS)
  {
    printf("Write OK  : addr 0x%08lX size %lu\r\n",
           (unsigned long)SFUD_DEMO_TEST_ADDR,
           (unsigned long)SFUD_DEMO_TEST_BUFFER_SIZE);
  }
  else
  {
    printf("Write FAIL: err %d\r\n", (int)result);
    BSP_LED_On(LED_RED);
    return;
  }

  /* 3. read back */
  memset(sfud_demo_test_buf, 0, sizeof(sfud_demo_test_buf));
  result = sfud_read(flash, SFUD_DEMO_TEST_ADDR, SFUD_DEMO_TEST_BUFFER_SIZE,
                     sfud_demo_test_buf);
  if (result != SFUD_SUCCESS)
  {
    printf("Read FAIL : err %d\r\n", (int)result);
    BSP_LED_On(LED_RED);
    return;
  }

  dump_buffer(SFUD_DEMO_TEST_ADDR, sfud_demo_test_buf, SFUD_DEMO_TEST_BUFFER_SIZE);

  /* 4. verify */
  for (i = 0U; i < SFUD_DEMO_TEST_BUFFER_SIZE; i++)
  {
    if (sfud_demo_test_buf[i] != (uint8_t)(i & 0xFFU))
    {
      printf("Verify FAIL at offset %lu: got 0x%02X, expect 0x%02X\r\n",
             (unsigned long)i, (unsigned)sfud_demo_test_buf[i],
             (unsigned)(i & 0xFFU));
      error++;
      break;
    }
  }

  if (error == 0U)
  {
    printf("===== SPI Flash test PASS =====\r\n");
    BSP_LED_On(LED_GREEN);
  }
  else
  {
    BSP_LED_On(LED_RED);
  }
}

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* Configure the MPU attributes */
  MPU_Config();

  /* Enable the CPU Cache */
  CPU_CACHE_Enable();

  /* STM32H7xx HAL library initialization */
  HAL_Init();

  /* Configure the system clock */
  SystemClock_Config();

  /* Initialize BSP LEDs (LED_GREEN / LED_RED) */
  BSP_LED_Init(LED_GREEN);
  BSP_LED_Init(LED_RED);

  /*##-1- Configure the UART peripheral (printf console) ####################*/
  UartHandle.Instance          = USARTx;
  UartHandle.Init.BaudRate     = 115200;
  UartHandle.Init.WordLength   = UART_WORDLENGTH_8B;
  UartHandle.Init.StopBits     = UART_STOPBITS_1;
  UartHandle.Init.Parity       = UART_PARITY_NONE;
  UartHandle.Init.HwFlowCtl    = UART_HWCONTROL_NONE;
  UartHandle.Init.Mode         = UART_MODE_TX_RX;
  UartHandle.Init.OverSampling = UART_OVERSAMPLING_16;

  if (HAL_UART_Init(&UartHandle) != HAL_OK)
  {
    Error_Handler();
  }

  /*##-2- Configure SPI2 and run the flash test #############################*/
  MX_SPI2_Init();
  SPI_Flash_Test();

  /* Infinite loop */
  while (1)
  {
  }
}

/**
  * @brief  Retargets the C library printf function to the USART.
  * @param  ch character to send
  * @retval The character sent
  */
PUTCHAR_PROTOTYPE
{
  HAL_UART_Transmit(&UartHandle, (uint8_t *)&ch, 1, 0xFFFFU);

  return ch;
}

/**
  * @brief  System Clock Configuration
  *         SYSCLK = 400 MHz (CPU), HCLK = 200 MHz, APBx = 100 MHz, HSE = 25 MHz
  * @param  None
  * @retval None
  */
static void SystemClock_Config(void)
{
  RCC_ClkInitTypeDef RCC_ClkInitStruct;
  RCC_OscInitTypeDef RCC_OscInitStruct;
  HAL_StatusTypeDef ret = HAL_OK;

  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  while (!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY))
  {
  }

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState       = RCC_HSE_ON;
  RCC_OscInitStruct.HSIState       = RCC_HSI_OFF;
  RCC_OscInitStruct.CSIState       = RCC_CSI_OFF;
  RCC_OscInitStruct.PLL.PLLState   = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource  = RCC_PLLSOURCE_HSE;

  RCC_OscInitStruct.PLL.PLLM      = 5;
  RCC_OscInitStruct.PLL.PLLN      = 160;
  RCC_OscInitStruct.PLL.PLLFRACN  = 0;
  RCC_OscInitStruct.PLL.PLLP      = 2;
  RCC_OscInitStruct.PLL.PLLR      = 2;
  RCC_OscInitStruct.PLL.PLLQ      = 4;

  RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1VCOWIDE;
  RCC_OscInitStruct.PLL.PLLRGE    = RCC_PLL1VCIRANGE_2;
  ret = HAL_RCC_OscConfig(&RCC_OscInitStruct);
  if (ret != HAL_OK)
  {
    while (1)
    {
    }
  }

  RCC_ClkInitStruct.ClockType      = (RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK  |
                                      RCC_CLOCKTYPE_D1PCLK1 | RCC_CLOCKTYPE_PCLK1 |
                                      RCC_CLOCKTYPE_PCLK2  | RCC_CLOCKTYPE_D3PCLK1);

  RCC_ClkInitStruct.SYSCLKSource   = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.SYSCLKDivider  = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.AHBCLKDivider  = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;
  RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;
  ret = HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4);
  if (ret != HAL_OK)
  {
    while (1)
    {
    }
  }
}

/**
  * @brief  CPU L1-Cache enable.
  * @param  None
  * @retval None
  */
static void CPU_CACHE_Enable(void)
{
  /* Enable I-Cache */
  SCB_EnableICache();

  /* Enable D-Cache */
  SCB_EnableDCache();
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @param  None
  * @retval None
  */
void Error_Handler(void)
{
  /* Turn LED_RED on */
  BSP_LED_On(LED_RED);
  while (1)
  {
  }
}

/**
  * @brief  Configure the MPU attributes
  * @param  None
  * @retval None
  */
static void MPU_Config(void)
{
  MPU_Region_InitTypeDef MPU_InitStruct;

  /* Disable the MPU */
  HAL_MPU_Disable();

  /* Configure the MPU as Strongly ordered for not defined regions */
  MPU_InitStruct.Enable           = MPU_REGION_ENABLE;
  MPU_InitStruct.BaseAddress      = 0x00;
  MPU_InitStruct.Size             = MPU_REGION_SIZE_4GB;
  MPU_InitStruct.AccessPermission = MPU_REGION_NO_ACCESS;
  MPU_InitStruct.IsBufferable     = MPU_ACCESS_NOT_BUFFERABLE;
  MPU_InitStruct.IsCacheable      = MPU_ACCESS_NOT_CACHEABLE;
  MPU_InitStruct.IsShareable      = MPU_ACCESS_SHAREABLE;
  MPU_InitStruct.Number           = MPU_REGION_NUMBER0;
  MPU_InitStruct.TypeExtField     = MPU_TEX_LEVEL0;
  MPU_InitStruct.SubRegionDisable = 0x87;
  MPU_InitStruct.DisableExec      = MPU_INSTRUCTION_ACCESS_DISABLE;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);

  /* Enable the MPU */
  HAL_MPU_Enable(MPU_PRIVILEGED_DEFAULT);
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* Infinite loop */
  while (1)
  {
  }
}
#endif /* USE_FULL_ASSERT */
