/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "FreeRTOS.h"
#include "cmsis_os2.h"
osSemaphoreId_t osSemaphoreHandle;
osThreadId_t SEM_Thread1Handle, SEM_Thread2Handle;
__IO uint32_t OsStatus = 0;

static void MPU_Config(void);
static void SystemClock_Config(void);
static void CPU_CACHE_Enable(void);
void Error_Handler(void);
static void SemaphoreThread1(void *argument);
static void SemaphoreThread2(void *argument);

int main(void)
{
  MPU_Config();
  CPU_CACHE_Enable();
  HAL_Init();
  SystemClock_Config();

  BSP_LED_Init(LED_GREEN);
  BSP_LED_Init(LED_BLUE);

  osKernelInitialize();

  osSemaphoreHandle = osSemaphoreNew(1U, 1U, NULL);
  if (osSemaphoreHandle == NULL) { Error_Handler(); }

  const osThreadAttr_t t1Attr = { .name = "SEM_Thread1", .priority = (osPriority_t)osPriorityLow,  .stack_size = 128 * 4 };
  const osThreadAttr_t t2Attr = { .name = "SEM_Thread2", .priority = (osPriority_t)osPriorityIdle, .stack_size = 128 * 4 };
  SEM_Thread1Handle = osThreadNew(SemaphoreThread1, (void *)osSemaphoreHandle, &t1Attr);
  SEM_Thread2Handle = osThreadNew(SemaphoreThread2, (void *)osSemaphoreHandle, &t2Attr);
  if ((SEM_Thread1Handle == NULL) || (SEM_Thread2Handle == NULL)) { Error_Handler(); }

  osKernelStart();
  while (1) { }
}

static void SemaphoreThread1(void *argument)
{
  uint32_t count = 0;
  osSemaphoreId_t semaphore = (osSemaphoreId_t)argument;
  for (;;)
  {
    if (semaphore != NULL)
    {
      OsStatus = osSemaphoreAcquire(semaphore, 100U);
      if (OsStatus == osOK)
      {
        count = osKernelGetTickCount() + 5000U;
        while (count > osKernelGetTickCount())
        {
          BSP_LED_Toggle(LED_GREEN);
          osDelay(200);
        }
        BSP_LED_Off(LED_GREEN);
        OsStatus = osSemaphoreRelease(semaphore);
        OsStatus = osThreadSuspend(osThreadGetId());
      }
    }
  }
}

static void SemaphoreThread2(void *argument)
{
  uint32_t count = 0;
  osSemaphoreId_t semaphore = (osSemaphoreId_t)argument;
  for (;;)
  {
    if (semaphore != NULL)
    {
      if (osSemaphoreAcquire(semaphore, 0U) == osOK)
      {
        OsStatus = osThreadResume(SEM_Thread1Handle);
        count = osKernelGetTickCount() + 5000U;
        while (count > osKernelGetTickCount())
        {
          BSP_LED_Toggle(LED_BLUE);
          osDelay(200);
        }
        BSP_LED_Off(LED_BLUE);
        OsStatus = osSemaphoreRelease(semaphore);
      }
    }
  }
}
/* ===================== platform boilerplate (H7) ===================== */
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
  if(ret != HAL_OK) { while(1) { ; } }

  RCC_ClkInitStruct.ClockType = (RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_D1PCLK1 | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2 | RCC_CLOCKTYPE_D3PCLK1);
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;
  RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;
  ret = HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4);
  if(ret != HAL_OK) { while(1) { ; } }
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
  HAL_MPU_Enable(MPU_PRIVILEGED_DEFAULT);
}

void Error_Handler(void)
{
  while (1) { }
}