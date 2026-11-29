/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "FreeRTOS.h"
#include "cmsis_os2.h"
#define mutexSHORT_DELAY     ((uint32_t) 20)
#define mutexNO_DELAY        ((uint32_t) 0)
#define mutexTWO_TICK_DELAY  ((uint32_t) 2)

osMutexId_t osMutexHandle;
osThreadId_t MutHighHandle, MutMediumHandle, MutLowHandle;
__IO uint32_t HighPriorityThreadCycles = 0, MediumPriorityThreadCycles = 0, LowPriorityThreadCycles = 0;

static void MPU_Config(void);
static void SystemClock_Config(void);
static void CPU_CACHE_Enable(void);
void Error_Handler(void);
static void MutexHighPriorityThreadr(void *argument);
static void MutexMediumPriorityThread(void *argument);
static void MutexLowPriorityThread(void *argument);

int main(void)
{
  MPU_Config();
  CPU_CACHE_Enable();
  HAL_Init();
  SystemClock_Config();

  BSP_LED_Init(LED_GREEN);
  BSP_LED_Init(LED_BLUE);
  BSP_LED_Init(LED_RED);

  osKernelInitialize();

  osMutexHandle = osMutexNew(NULL);
  if (osMutexHandle == NULL) { Error_Handler(); }

  const osThreadAttr_t highAttr   = { .name = "MutHigh",   .priority = (osPriority_t)osPriorityBelowNormal, .stack_size = 128 * 4 };
  const osThreadAttr_t mediumAttr = { .name = "MutMedium", .priority = (osPriority_t)osPriorityLow,         .stack_size = 128 * 4 };
  const osThreadAttr_t lowAttr    = { .name = "MutLow",    .priority = (osPriority_t)osPriorityIdle,        .stack_size = 128 * 4 };
  MutHighHandle   = osThreadNew(MutexHighPriorityThreadr,   NULL, &highAttr);
  MutMediumHandle = osThreadNew(MutexMediumPriorityThread, NULL, &mediumAttr);
  MutLowHandle    = osThreadNew(MutexLowPriorityThread,    NULL, &lowAttr);
  if ((MutHighHandle == NULL) || (MutMediumHandle == NULL) || (MutLowHandle == NULL)) { Error_Handler(); }

  osKernelStart();
  while (1) { }
}

static void MutexHighPriorityThreadr(void *argument)
{
  (void)argument;
  for (;;)
  {
    if (osMutexAcquire(osMutexHandle, mutexTWO_TICK_DELAY) != osOK)
    {
      BSP_LED_Toggle(LED_RED);
    }
    osDelay(mutexSHORT_DELAY);
    if (osMutexRelease(osMutexHandle) != osOK)
    {
      BSP_LED_Toggle(LED_RED);
    }
    HighPriorityThreadCycles++;
    BSP_LED_Toggle(LED_GREEN);
    osThreadSuspend(osThreadGetId());
  }
}

static void MutexMediumPriorityThread(void *argument)
{
  (void)argument;
  for (;;)
  {
    if (osMutexAcquire(osMutexHandle, osWaitForever) == osOK)
    {
      if (osThreadGetState(MutHighHandle) != osThreadBlocked)
      {
        BSP_LED_Toggle(LED_RED);
      }
      else
      {
        if (osMutexRelease(osMutexHandle) != osOK)
        {
          BSP_LED_Toggle(LED_RED);
        }
        osThreadSuspend(osThreadGetId());
      }
    }
    else
    {
      BSP_LED_Toggle(LED_RED);
    }

    if (HighPriorityThreadCycles != (MediumPriorityThreadCycles + 1))
    {
      BSP_LED_Toggle(LED_RED);
    }
    MediumPriorityThreadCycles++;
    BSP_LED_Toggle(LED_BLUE);
  }
}

static void MutexLowPriorityThread(void *argument)
{
  (void)argument;
  for (;;)
  {
    if (osMutexAcquire(osMutexHandle, mutexNO_DELAY) == osOK)
    {
      if ((osThreadGetState(MutHighHandle) != osThreadBlocked) || (osThreadGetState(MutMediumHandle) != osThreadBlocked))
      {
        BSP_LED_Toggle(LED_RED);
      }
      else
      {
        LowPriorityThreadCycles++;
        BSP_LED_Toggle(LED_RED);
        osThreadResume(MutMediumHandle);
        osThreadResume(MutHighHandle);
        if ((osThreadGetState(MutHighHandle) == osThreadBlocked) || (osThreadGetState(MutMediumHandle) == osThreadBlocked))
        {
          BSP_LED_Toggle(LED_RED);
        }
        if (osMutexRelease(osMutexHandle) != osOK)
        {
          BSP_LED_Toggle(LED_RED);
        }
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