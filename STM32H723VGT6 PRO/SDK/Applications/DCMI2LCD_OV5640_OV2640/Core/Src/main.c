/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "dcmi.h"
#include "dma.h"
#include "i2c.h"
#include "memorymap.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <string.h>
#include <stdlib.h>
#include "stdio.h"	
#include "lcd.h"
#include "camera.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MPU_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* Retarget printf() to USART1 (direct register access) */
int fputc(int ch, FILE *f)
{
  (void)f;

  while ((USART1->ISR & USART_ISR_TXE_TXFNF) == 0U)
  {
  }
  USART1->TDR = (uint32_t)((uint8_t)ch);

  return ch;
}

static uint16_t line_buffer[320];

lcd_io lcd_io_desc = {
    .spi = &hspi1,
    .rst = {LCD_RST_GPIO_Port, LCD_RST_Pin, 0},
    .bl  = {LCD_PWR_GPIO_Port, LCD_PWR_Pin, 1},
    .cs  = {LCD_CS_GPIO_Port, LCD_CS_Pin, 0},
    .dc  = {LCD_DC_GPIO_Port,  LCD_DC_Pin,  0},
    .te  = { /* TE */ }
};

lcd lcd_desc = {
    .io = &lcd_io_desc,
    .line_buffer = line_buffer,
};

/* Panel in use: LCD_1_47_INCH / LCD_2_00_INCH / LCD_2_40_INCH
   (2.0 inch and 2.4 inch modules are both 320 x 240) */
#define CAM_LCD_TYPE       LCD_2_40_INCH
/* Keep the panel un-rotated: LCD_ROTATE_90 produced slanted stripes on the 1.47" panel */
#define CAM_LCD_ROTATE     LCD_ROTATE_90

/* 1 = rotate the camera picture by 90 degrees in software.
   The LCD driver itself stays un-rotated (no slanted stripes), only the pixel
   sampling is transposed, so a landscape sensor can fill a portrait panel:
     1.47"    -> scale 1.33x, 129/160 columns visible
     2.0/2.4" -> scale 1.50x, 213/240 rows visible
   0 = show the picture the way the sensor delivers it. */
#define CAM_ROTATE_90      0

/* Effective source size seen by the scaler (rotated when CAM_ROTATE_90 is set) */
#if CAM_ROTATE_90
#define CAM_SRC_W          CAM_FRAME_HEIGHT
#define CAM_SRC_H          CAM_FRAME_WIDTH
#else
#define CAM_SRC_W          CAM_FRAME_WIDTH
#define CAM_SRC_H          CAM_FRAME_HEIGHT
#endif

/* How the picture is mapped on the panel:
     0 = COVER : scale up until the panel is filled, crop the overflow (no bars)
     1 = FIT   : scale so the whole frame is visible (black bars)
     2 = 1:1   : no scaling at all, centre crop - the sharpest possible picture
   Mode 2 copies source pixels straight to the panel, so nothing is interpolated
   or duplicated; when the panel is bigger than the frame the rest stays black. */
#define CAM_SCALE_MODE     2

/* ============================== Camera ==============================  */
/* Capture resolution:
     0 = HQVGA 240x160 - 76.8 KB frame buffer, fits in DTCM
     1 = QVGA  320x240 - 153.6 KB frame buffer, needs CAM_FRAME_IN_SRAM = 1
   With CAM_ROTATE_90 = 1 the QVGA frame becomes 240x320, which is exactly the
   resolution of the 2.0"/2.4" panels -> CAM_SCALE_MODE 2 gives a 1:1 full screen. */
#define CAM_USE_QVGA       1

#if CAM_USE_QVGA
#define CAM_FRAME_WIDTH    320U
#define CAM_FRAME_HEIGHT   240U
#define CAM_FRAMESIZE      FRAMESIZE_QVGA
#else
#define CAM_FRAME_WIDTH    240U
#define CAM_FRAME_HEIGHT   160U
#define CAM_FRAMESIZE      FRAMESIZE_HQVGA
#endif

/* Where the frame buffer lives:
     0 = DTCM (0x20000000, plain .bss) - fastest, but only 128 KB (HQVGA only)
     1 = AXI SRAM at 0x24000000 - required for QVGA. The scatter file
         MDK-ARM\cam_frame_sram.sct places the CAM_FRAME_SRAM section there. */
#define CAM_FRAME_IN_SRAM  1

#if CAM_FRAME_IN_SRAM
#define CAM_FRAME_ATTR     __attribute__((section("CAM_FRAME_SRAM"), aligned(32)))
#else
#define CAM_FRAME_ATTR     __attribute__((aligned(32)))
#endif

#define CAM_FPS_WINDOW_MS  1000U   /* FPS measurement window */
#define CAM_STATUS_H       16U     /* bottom status bar reserved from the picture */

/* Largest panel dimension, used to size the scaling tables */
#define CAM_MAP_MAX        320U
/* LCD line buffer must live in AXI SRAM: DMA1/DMA2 cannot reach DTCM */
#define CAM_LINE_ATTR      __attribute__((section("CAM_LINE_SRAM"), aligned(32)))

/* The picture is scaled (aspect ratio kept) so that it COVERS the whole panel; the
   pixels that do not fit are cropped symmetrically, so nothing is stretched.
   The panel geometry comes from the LCD driver: every panel / orientation works. */
static uint16_t s_img_w;                    /* picture width on the panel        */
static uint16_t s_img_h;                    /* picture height on the panel       */
static uint16_t s_img_x;                    /* picture origin on the panel       */
static uint16_t s_img_y;
static uint16_t s_col_map[CAM_MAP_MAX];     /* dest column -> source column      */
static uint16_t s_row_map[CAM_MAP_MAX];     /* dest row    -> source row         */

/* RGB565 frame buffer, 32-byte aligned for the DCMI DMA (optionally in AXI SRAM) */
static uint16_t s_frame[CAM_FRAME_WIDTH][CAM_FRAME_HEIGHT] CAM_FRAME_ATTR;

/* One scaled output line, rebuilt for every picture row */
static uint16_t s_line[CAM_MAP_MAX] CAM_LINE_ATTR;

static void Cam_SetupDisplay(void);
static void Cam_DrawFrame(void);

/* Set by the DCMI frame event, cleared after the frame has been drawn */
static volatile uint32_t s_frame_ready;
/* Frames counted in the last CAM_FPS_WINDOW_MS */
/* camera frame rate (DCMI frame IRQ) and panel refresh rate (drawn frames) */
static uint32_t s_camera_fps;
static uint32_t s_draw_fps;
static uint32_t s_drawn;
static uint32_t s_draw_tick;
/* last values pushed to the status bar (redraw only on change) */
static uint32_t s_shown_cam;
static uint32_t s_shown_draw;



/**
  * @brief  Work out the scaled picture size / position and the sampling tables.
  * @note   Call once after lcd_init_dev().
  */
static void Cam_SetupDisplay(void)
{
  uint32_t panel_w = lcd_desc.hw->width;
  uint32_t panel_h = (uint32_t)lcd_desc.hw->height - CAM_STATUS_H;  /* keep the status bar free */
  uint32_t src_w;                 /* source columns that stay visible */
  uint32_t src_h;                 /* source rows that stay visible    */
  uint32_t off_x;
  uint32_t off_y;
  uint32_t i;

  uint32_t img_w;                 /* picture size drawn on the panel   */
  uint32_t img_h;

#if (CAM_SCALE_MODE == 2)
  /* 1:1 - copy native pixels, centre crop what does not fit */
  img_w = (panel_w < CAM_SRC_W) ? panel_w : CAM_SRC_W;
  img_h = (panel_h < CAM_SRC_H) ? panel_h : CAM_SRC_H;
  src_w = img_w;
  src_h = img_h;
#elif (CAM_SCALE_MODE == 1)
  /* fit - the whole frame visible */
  if ((panel_w * CAM_SRC_H) <= (panel_h * CAM_SRC_W))
  {
    img_w = panel_w;
    img_h = (panel_w * CAM_SRC_H) / CAM_SRC_W;
  }
  else
  {
    img_h = panel_h;
    img_w = (panel_h * CAM_SRC_W) / CAM_SRC_H;
  }
  src_w = CAM_SRC_W;
  src_h = CAM_SRC_H;
#else
  /* cover - fill the panel and crop the overflow */
  img_w = panel_w;
  img_h = panel_h;
  if ((panel_w * CAM_SRC_H) >= (panel_h * CAM_SRC_W))
  {
    src_w = CAM_SRC_W;
    src_h = (panel_h * CAM_SRC_W) / panel_w;
  }
  else
  {
    src_h = CAM_SRC_H;
    src_w = (panel_w * CAM_SRC_H) / panel_h;
  }
#endif

  off_x = (CAM_SRC_W - src_w) / 2U;
  off_y = (CAM_SRC_H - src_h) / 2U;

  s_img_w = (uint16_t)img_w;
  s_img_h = (uint16_t)img_h;
  s_img_x = (uint16_t)((panel_w - img_w) / 2U);
  s_img_y = (uint16_t)((panel_h - img_h) / 2U);

  /* nearest neighbour sampling tables */
  for (i = 0U; i < s_img_w; i++)
  {
    s_col_map[i] = (uint16_t)(off_x + ((i * src_w) / s_img_w));
  }

  for (i = 0U; i < s_img_h; i++)
  {
    s_row_map[i] = (uint16_t)(off_y + ((i * src_h) / s_img_h));
  }
}

/**
  * @brief  Scale the captured frame into the panel and stream it out.
  * @note   Nearest neighbour scaling: the LCD window is opened once for the whole
  *         picture, then one bulk write per line keeps the SPI at full speed.
  */
static void Cam_DrawFrame(void)
{
  const uint16_t *src = (const uint16_t *)s_frame;
  uint16_t y;
  uint16_t x;

  if ((s_img_w == 0U) || (s_img_h == 0U))
  {
    return;
  }

  lcd_set_address(&lcd_desc, s_img_x, s_img_y,
                  (uint16_t)(s_img_x + s_img_w - 1U),
                  (uint16_t)(s_img_y + s_img_h - 1U));

  for (y = 0U; y < s_img_h; y++)
  {
    const uint16_t v = s_row_map[y];

#if CAM_ROTATE_90
    /* the picture is scanned transposed: one destination row is one source column
       (90 degrees clockwise: rotated(u,v) = frame(v, CAM_FRAME_HEIGHT-1-u)) */
    for (x = 0U; x < s_img_w; x++)
    {
      uint32_t u = (uint32_t)(CAM_FRAME_HEIGHT - 1U) - s_col_map[x];
      s_line[x] = src[(u * CAM_FRAME_WIDTH) + v];
    }
#else
    const uint16_t *row = &src[(uint32_t)v * CAM_SRC_W];

    for (x = 0U; x < s_img_w; x++)
    {
      s_line[x] = row[s_col_map[x]];
    }
#endif

    /* hand the line to SPI through DMA (the CPU wrote it into a cacheable
       AXI SRAM buffer, so flush that line before the DMA reads memory) */
    SCB_CleanDCache_by_Addr((uint32_t *)s_line, (uint32_t)s_img_w * 2U);
    lcd_write_bulk_dma(lcd_desc.io, (uint8_t *)s_line, (uint32_t)s_img_w * 2U);
  }
}

/**
  * @brief  DCMI frame event: refresh the FPS counter and flag the new frame.
  */
void HAL_DCMI_FrameEventCallback(DCMI_HandleTypeDef *hdcmi)
{
  static uint32_t frames;
  static uint32_t window_start;

  (void)hdcmi;

  frames++;
  if ((HAL_GetTick() - window_start) >= CAM_FPS_WINDOW_MS)
  {
    window_start = HAL_GetTick();
    s_camera_fps = frames;
    frames = 0U;
  }

  s_frame_ready = 1U;

  /* the DCMI DMA wrote into the frame buffer behind the D-Cache */
  SCB_InvalidateDCache_by_Addr((uint32_t *)s_frame, sizeof(s_frame));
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

  /* MPU Configuration--------------------------------------------------------*/
  MPU_Config();

  /* Enable the CPU Cache */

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
  MX_DMA_Init();
  MX_USART1_UART_Init();
  MX_SPI1_Init();
  MX_DCMI_Init();
  MX_I2C1_Init();
  MX_TIM1_Init();
  /* USER CODE BEGIN 2 */
  printf("\r\nBoring-TECH STM32H723VGT6 / DCMI camera demo\r\n");

  /* camera XCLK is generated by TIM1_CH1 */
  (void)HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);

  lcd_init_dev(&lcd_desc, CAM_LCD_TYPE, CAM_LCD_ROTATE);
  lcd_clear(&lcd_desc, BLACK);

  Cam_SetupDisplay();

  /* status bar: painted once, the picture is drawn above it from now on */
  lcd_fill(&lcd_desc, 0U, (uint16_t)(lcd_desc.hw->height - CAM_STATUS_H), 85U,
           (uint16_t)(lcd_desc.hw->height - 1U), BLACK);

  Camera_Init_Device(&hi2c1, CAM_FRAMESIZE);
  HAL_Delay(500);
  (void)HAL_DCMI_Start_DMA(&hdcmi, DCMI_MODE_CONTINUOUS, (uint32_t)s_frame, sizeof(s_frame) / 4U);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    if (s_frame_ready != 0U)
    {
      s_frame_ready = 0U;
      Cam_DrawFrame();

      /* count frames actually pushed to the panel (SPI is the bottleneck) */
      s_drawn++;
      if ((HAL_GetTick() - s_draw_tick) >= CAM_FPS_WINDOW_MS)
      {
        s_draw_tick = HAL_GetTick();
        s_draw_fps  = s_drawn;
        s_drawn     = 0U;
      }

      /* status bar sits outside the picture area: refresh the text only when the
         value changes, fixed width so the old digits are simply overwritten */
      if ((s_camera_fps != s_shown_cam) || (s_draw_fps != s_shown_draw))
      {
        s_shown_cam  = s_camera_fps;
        s_shown_draw = s_draw_fps;
        lcd_print(&lcd_desc, 2U, (uint16_t)(lcd_desc.hw->height - CAM_STATUS_H),
                  "%3lu/%3luFPS",
                  (unsigned long)s_shown_cam, (unsigned long)s_shown_draw);
      }
    }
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
  RCC_OscInitStruct.PLL.PLLM = 2;
  RCC_OscInitStruct.PLL.PLLN = 44;
  RCC_OscInitStruct.PLL.PLLP = 1;
  RCC_OscInitStruct.PLL.PLLQ = 5;
  RCC_OscInitStruct.PLL.PLLR = 2;
  RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_3;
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

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

 /* MPU Configuration */

void MPU_Config(void)
{
  MPU_Region_InitTypeDef MPU_InitStruct = {0};

  /* Disables the MPU */
  HAL_MPU_Disable();

  /** Initializes and configures the Region and the memory to be protected
  */
  MPU_InitStruct.Enable = MPU_REGION_ENABLE;
  MPU_InitStruct.Number = MPU_REGION_NUMBER0;
  MPU_InitStruct.BaseAddress = 0x0;
  MPU_InitStruct.Size = MPU_REGION_SIZE_4GB;
  MPU_InitStruct.SubRegionDisable = 0x87;
  MPU_InitStruct.TypeExtField = MPU_TEX_LEVEL0;
  MPU_InitStruct.AccessPermission = MPU_REGION_NO_ACCESS;
  MPU_InitStruct.DisableExec = MPU_INSTRUCTION_ACCESS_DISABLE;
  MPU_InitStruct.IsShareable = MPU_ACCESS_SHAREABLE;
  MPU_InitStruct.IsCacheable = MPU_ACCESS_NOT_CACHEABLE;
  MPU_InitStruct.IsBufferable = MPU_ACCESS_NOT_BUFFERABLE;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);
  /* Enables the MPU */
  HAL_MPU_Enable(MPU_PRIVILEGED_DEFAULT);

}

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
