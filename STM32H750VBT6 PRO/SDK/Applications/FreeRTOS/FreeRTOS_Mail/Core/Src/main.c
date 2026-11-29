/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "FreeRTOS.h"
#include "cmsis_os2.h"
/* Private typedef -----------------------------------------------------------*/
typedef struct
{
  uint32_t var1;
  uint32_t var2;
  uint8_t  var3;
} Amail_TypeDef;

#define MAIL_SIZE 1U

/* Private variables ---------------------------------------------------------*/
osMessageQueueId_t mailQueueHandle;
osMemoryPoolId_t   mailPoolHandle;
osThreadId_t MailQueueProducHandle;
osThreadId_t MailQueueConsumHandle;
uint32_t ProducerValue1 = 0, ProducerValue2 = 0;
uint8_t  ProducerValue3 = 0;
__IO uint32_t ProducerErrors = 0;
uint32_t ConsumerValue1 = 0, ConsumerValue2 = 0;
uint8_t  ConsumerValue3 = 0;
__IO uint32_t ConsumerErrors = 0;

static void MPU_Config(void);
static void SystemClock_Config(void);
static void CPU_CACHE_Enable(void);
void Error_Handler(void);
static void MailQueueProducer(void *argument);
static void MailQueueConsumer(void *argument);

int main(void)
{
  MPU_Config();
  CPU_CACHE_Enable();
  HAL_Init();
  SystemClock_Config();

  BSP_LED_Init(LED_GREEN);
  BSP_LED_Init(LED_RED);

  osKernelInitialize();

  mailPoolHandle  = osMemoryPoolNew(MAIL_SIZE, sizeof(Amail_TypeDef), NULL);
  mailQueueHandle = osMessageQueueNew(MAIL_SIZE, sizeof(Amail_TypeDef *), NULL);
  if ((mailPoolHandle == NULL) || (mailQueueHandle == NULL)) { Error_Handler(); }

  const osThreadAttr_t prodAttr = { .name = "MailQueueProduc", .priority = (osPriority_t)osPriorityBelowNormal, .stack_size = 128 * 4 };
  const osThreadAttr_t consAttr = { .name = "MailQueueConsum", .priority = (osPriority_t)osPriorityBelowNormal, .stack_size = 128 * 4 };
  MailQueueProducHandle = osThreadNew(MailQueueProducer, NULL, &prodAttr);
  MailQueueConsumHandle = osThreadNew(MailQueueConsumer, NULL, &consAttr);
  if ((MailQueueProducHandle == NULL) || (MailQueueConsumHandle == NULL)) { Error_Handler(); }

  osKernelStart();
  while (1) { }
}

static void MailQueueProducer(void *argument)
{
  Amail_TypeDef *pTMail;
  (void)argument;
  for (;;)
  {
    pTMail = (Amail_TypeDef *)osMemoryPoolAlloc(mailPoolHandle, osWaitForever);
    if (pTMail != NULL)
    {
      pTMail->var1 = ProducerValue1;
      pTMail->var2 = ProducerValue2;
      pTMail->var3 = ProducerValue3;

      if (osMessageQueuePut(mailQueueHandle, &pTMail, 0U, 0U) != osOK)
      {
        ++ProducerErrors;
        BSP_LED_Toggle(LED_RED);
      }
      else
      {
        ++ProducerValue1;
        ProducerValue2 += 2;
        ProducerValue3 += 3;
        BSP_LED_Toggle(LED_GREEN);
        osDelay(250);
      }
    }
  }
}

static void MailQueueConsumer(void *argument)
{
  Amail_TypeDef *pRMail;
  (void)argument;
  for (;;)
  {
    if (osMessageQueueGet(mailQueueHandle, &pRMail, NULL, osWaitForever) == osOK)
    {
      if ((pRMail->var1 != ConsumerValue1) || (pRMail->var2 != ConsumerValue2) || (pRMail->var3 != ConsumerValue3))
      {
        ConsumerValue1 = pRMail->var1;
        ConsumerValue2 = pRMail->var2;
        ConsumerValue3 = pRMail->var3;
        ++ConsumerErrors;
        BSP_LED_Toggle(LED_RED);
      }
      else
      {
        ++ConsumerValue1;
        ConsumerValue2 += 2;
        ConsumerValue3 += 3;
      }
      (void)osMemoryPoolFree(mailPoolHandle, pRMail);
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