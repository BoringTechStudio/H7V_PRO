/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2021 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under Ultimate Liberty license
  * SLA0044, the "License"; You may not use this file except in compliance with
  * the License. You may obtain a copy of the License at:
  *                             www.st.com/SLA0044
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "fatfs.h"
#include "sdmmc.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
#include "BSP_GPIO.h"
#include "BSP_USART.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define SD_TEST_FILE    "sdtest.txt"
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/* ======================= SD card / FatFs test helpers ======================= */

static HAL_SD_CardInfoTypeDef s_card_info;

/* Human readable card type */
static const char *SD_CardTypeString(uint32_t card_type)
{
  switch (card_type)
  {
    case CARD_SDSC:      return "SDSC";
    case CARD_SDHC_SDXC: return "SDHC/SDXC";
    default:             return "unknown";
  }
}

/* Print CID / capacity of the inserted card.
   NOTE: MX_SDMMC1_SD_Init() only fills the handle, HAL_SD_Init() runs inside
   BSP_SD_Init()/disk_initialize(), i.e. when the volume is mounted. Call this
   after SD_MountVolume(), otherwise every field reads back as 0. */
static void SD_PrintCardInfo(void)
{
  HAL_SD_CardCIDTypeDef cid;
  uint64_t capacity;

  if (HAL_SD_GetCardCID(&hsd1, &cid) != HAL_OK)
  {
    printf("SD: CID read failed\r\n");
    return;
  }
  if (HAL_SD_GetCardInfo(&hsd1, &s_card_info) != HAL_OK)
  {
    printf("SD: card info read failed\r\n");
    return;
  }

  if (s_card_info.LogBlockNbr == 0U)
  {
    printf("SD: card not initialised yet, mount the volume first\r\n");
    return;
  }

  capacity = (uint64_t)s_card_info.LogBlockNbr * (uint64_t)s_card_info.LogBlockSize;

  printf("\r\n---- SD card information ----\r\n");
  printf("Card type        : %s\r\n", SD_CardTypeString(s_card_info.CardType));
  printf("Card version     : %lu\r\n", (unsigned long)s_card_info.CardVersion);
  printf("Manufacturer ID  : %u\r\n", (unsigned int)cid.ManufacturerID);
  printf("RCA              : %lu\r\n", (unsigned long)s_card_info.RelCardAdd);
  printf("Class            : %lu\r\n", (unsigned long)s_card_info.Class);
  printf("Block count      : %lu\r\n", (unsigned long)s_card_info.BlockNbr);
  printf("Block size       : %lu\r\n", (unsigned long)s_card_info.BlockSize);
  printf("Log block count  : %lu\r\n", (unsigned long)s_card_info.LogBlockNbr);
  printf("Log block size   : %lu\r\n", (unsigned long)s_card_info.LogBlockSize);
  printf("Capacity         : %lu MB\r\n", (unsigned long)(capacity >> 20));
}

/* Mount the volume and report the free space */
static FRESULT SD_MountVolume(void)
{
  FATFS  *fs = NULL;
  DWORD   free_clusters = 0;
  FRESULT res;

  res = f_mount(&SDFatFS, (TCHAR const *)SDPath, 1);
  if (res != FR_OK)
  {
    printf("f_mount          : failed (%d)\r\n", (int)res);
    return res;
  }
  printf("f_mount          : OK (%s)\r\n", SDPath);

  if (f_getfree((TCHAR const *)SDPath, &free_clusters, &fs) == FR_OK && fs != NULL)
  {
    uint64_t free_bytes = (uint64_t)free_clusters * (uint64_t)fs->csize * (uint64_t)_MAX_SS;
    printf("Free space       : %lu MB\r\n", (unsigned long)(free_bytes >> 20));
  }

  return FR_OK;
}

/* Write a file, read it back and verify the content */
static void SD_FileTest(void)
{
  static const char payload[] = "SD CARD TEST\r\n";
  char    read_buf[sizeof(payload)] = {0};
  UINT    written = 0;
  UINT    read    = 0;
  UINT    len     = (UINT)strlen(payload);
  uint8_t verify  = 0U;
  FRESULT res;

  printf("\r\n---- FatFs file test ----\r\n");

  res = f_open(&SDFile, (TCHAR const *)SD_TEST_FILE, FA_CREATE_ALWAYS | FA_WRITE);
  if (res == FR_OK)
  {
    res = f_write(&SDFile, payload, len, &written);
    if (res == FR_OK)
    {
      res = f_close(&SDFile);
    }
    else
    {
      (void)f_close(&SDFile);
    }
  }
  if (res != FR_OK || written != len)
  {
    printf("f_write          : failed (%d)\r\n", (int)res);
    return;
  }
  printf("f_write          : %u bytes -> %s\r\n", (unsigned int)written, SD_TEST_FILE);

  res = f_open(&SDFile, (TCHAR const *)SD_TEST_FILE, FA_READ);
  if (res == FR_OK)
  {
    res = f_read(&SDFile, read_buf, (UINT)(sizeof(read_buf) - 1U), &read);
    (void)f_close(&SDFile);
  }
  if (res != FR_OK)
  {
    printf("f_read           : failed (%d)\r\n", (int)res);
    return;
  }
  printf("f_read           : %u bytes\r\n", (unsigned int)read);

  verify = (read == len) && (memcmp(payload, read_buf, read) == 0);

  /* strip the trailing CR/LF so the log stays on one line */
  while ((read > 0U) && ((read_buf[read - 1U] == '\r') || (read_buf[read - 1U] == '\n')))
  {
    read_buf[--read] = '\0';
  }
  printf("Content          : \"%s\"\r\n", read_buf);
  printf("Verify           : %s\r\n", verify ? "PASS" : "FAIL");
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

/* USER CODE END 1 */

  /* Enable I-Cache---------------------------------------------------------*/
  SCB_EnableICache();

  /* Enable D-Cache---------------------------------------------------------*/
  SCB_EnableDCache();

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART1_UART_Init();
  MX_SDMMC1_SD_Init();
  MX_FATFS_Init();
  /* USER CODE BEGIN 2 */
  /* card information is only valid after the volume has been mounted */
  if (SD_MountVolume() == FR_OK)
  {
    SD_PrintCardInfo();
    SD_FileTest();
  }
/* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Supply configuration update enable
  */
  HAL_PWREx_ConfigSupply(PWR_LDO_SUPPLY);
  /** Configure the main internal regulator output voltage
  */
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE0);

  while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}
  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 5;
  RCC_OscInitStruct.PLL.PLLN = 192;
  RCC_OscInitStruct.PLL.PLLP = 2;
  RCC_OscInitStruct.PLL.PLLQ = 6;
  RCC_OscInitStruct.PLL.PLLR = 2;
  RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_2;
  RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1VCOWIDE;
  RCC_OscInitStruct.PLL.PLLFRACN = 0;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_D3PCLK1|RCC_CLOCKTYPE_D1PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;
  RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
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
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

