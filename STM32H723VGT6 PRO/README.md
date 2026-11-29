# STM32H723VGT6 目录说明

简体中文 | [English](./README_EN.md)

> **开发板**：H7V_PRO
> **主控**：STM32H723VGT6（LQFP100 封装）

## 一、板卡介绍

### 主控
- STM32H723VGT6，Cortex-M7，550 MHz 主频
- 1 MB Flash，564 KB RAM

### 时钟
- 25MHz HSE 晶振 ×1，32.768KHz LSE 晶振 ×1

### 存储（选配）
- W25Q128 片外 QSPI Flash ×1

### 按键 & LED
- 复位按键 ×1，用户按键（PC13）×1
- 电源 LED ×1，用户 RGB LED ×1

### 接口
- USB TYPE-C 接口 ×1（直连芯片 PA11/PA12）
- LCD 接口 ×1（SPI 半双工驱动，彩色 IPS TFT）
- QSPI Flash 接口 ×1（W25Q128）
- SD 卡接口 ×1（SDMMC1，4-bit + 插卡检测）
- DCMI 摄像头接口 ×1（OV5640 / OV2640）
- SPI Flash 接口 ×1（W25Q）
- RTC 后备电池接口 ×1
- 调试/串口排针（SWD + USART1）

## 二、板级引脚映射（PinMap.md）

| 功能 | 引脚 | 说明 |
|------|------|------|
| RGB_LED - 红 (RED) | **PC0** | LED_RED |
| RGB_LED - 绿 (GREEN) | **PC1** | LED_GREEN |
| RGB_LED - 蓝 (BLUE) | **PC2** | LED_BLUE |
| 用户按键 (USER_KEY) | **PC13** | EXTI13 |
| UART1 - TX / RX | **PA9 / PA10** | USART1, AF7 |
| USB - DM / DP | PA11 / PA12 | — |
| SPI_LCD | PD3/PD4/PB4/PB5/PB3/PD7 | PWR/RST/DC/SDA/SCL/CS |
| QSPI_FLASH | PB2/PB10/PD11/PD12/PE2/PD13 | CLK/CS/D0/D1/D2/D3 |
| SPI_FLASH | PB13/PB12/PB14/PB15 | CLK/CS/MOSI/MISO |
| SD_CARD (SDMMC1) | PD2/PC12/PC8-11 + PD15 | CMD/CLK/D0-D3 + CD |
| DCMI | PA4/PB7/PA8/PA6 + PB8/PB9 + PC6/PC7/PE0/PE1/PE4/PB6/PE5/PE6/PE3 | HSYNC/VSYNC/XCLK/PCLK + SCL/SDA + D0-D8 |

## 三、顶层目录结构

| 路径 | 说明 |
|------|------|
| `SDK/` | 软件开发套件（Software Development Kit） |
| `SDK/Examples/` | 外设驱动例程（25 个外设分类，75 个独立外设驱动例程） |
| `SDK/Applications/` | 独立应用（DCMI2LCD_OV5640_OV2640 / ExtMem_XIP / FatFs / FreeRTOS / LCD / QSPI_FLASH / SPI_FLASH / USB_Device） |
| `SDK/hello_world/` | USART1 串口收发 |
| `PinMap.md` | 板级引脚定义 |
| `README.md` / `README_EN.md` | 本说明文档（中文 / 英文） |

## 四、Examples 例程库（25 类 / 共 75 个独立外设驱动例程）

| 分类 | 例程名称 |
|------|----------|
| ADC | ADC_AnalogWatchdog |
| ADC | ADC_DMA_Transfer |
| ADC | ADC_DifferentialMode |
| ADC | ADC_DualModeInterleaved |
| ADC | ADC_InternalChannelConversion |
| ADC | ADC_OverSampler |
| ADC | ADC_RegularConversion_Polling |
| ADC | ADC_Regular_injected_groups |
| CEC | CEC_DataExchange |
| COMP | COMP_AnalogWatchdog |
| COMP | COMP_Interrupt |
| COMP | COMP_OutputBlanking |
| Cortex | CORTEXM_Cache |
| CRC | CRC_Bytes_Stream_7bit_CRC |
| CRC | CRC_Example |
| CRC | CRC_UserDefinedPolynomial |
| DAC | DAC_SignalsGeneration |
| DAC | DAC_SimpleConversion |
| DMA | DMAMUX_RequestGen |
| DMA | DMAMUX_SYNC |
| DMA | DMA_FIFOMode |
| DMA | DMA_FLASHToRAM |
| FDCAN | FDCAN_Classic_Frame_Networking |
| FDCAN | FDCAN_Clock_calibration |
| FDCAN | FDCAN_Com_IT |
| FDCAN | FDCAN_Com_polling |
| FDCAN | FDCAN_Loopback |
| FLASH | FLASH_EraseProgram |
| GPIO | GPIO_EXTI |
| I2C | I2C_EEPROM_fast_mode_plus |
| I2C | I2C_WakeUpFromStop |
| IWDG | IWDG_WindowMode |
| LPTIM | LPTIM_Encoder |
| LPTIM | LPTIM_PWMExternalClock |
| LPTIM | LPTIM_PWM_LSE |
| LPTIM | LPTIM_PulseCounter |
| LPTIM | LPTIM_Timeout |
| MDMA | MDMA_GPDMA_Triggering |
| MDMA | MDMA_LinkedList |
| OPAMP | OPAMP_Follower |
| OPAMP | OPAMP_PGA_ExternalBias |
| PWR | PWR_Domain3SystemControl |
| PWR | PWR_STOP_RTC |
| QSPI | QSPI_MemoryMapped |
| QSPI | QSPI_ReadWrite_DMA |
| QSPI | QSPI_ReadWrite_IT |
| RCC | RCC_ClockConfig |
| RNG | RNG_MultiRNG |
| RTC | RTC_Alarm |
| RTC | RTC_Tamper |
| RTC | RTC_TimeStamp |
| SAI | SAI_AudioPlay |
| SAI | SAI_AudioPlayback |
| SD | SD_ReadWrite_DMA |
| SD | SD_ReadWrite_DMADoubleBuffer |
| SD | SD_ReadWrite_DMA_HS |
| SD | SD_ReadWrite_IT |
| TIM | TIM_6Steps |
| TIM | TIM_Asymetric |
| TIM | TIM_Combined |
| TIM | TIM_ComplementarySignals |
| TIM | TIM_DMA |
| TIM | TIM_DMABurst |
| TIM | TIM_InputCapture |
| TIM | TIM_OCToggle |
| TIM | TIM_OnePulse |
| TIM | TIM_PWMOutput |
| TIM | TIM_Synchronization |
| TIM | TIM_TimeBase |
| UART | LPUART_WakeUpFromStop |
| UART | UART_HyperTerminal_DMA |
| UART | UART_HyperTerminal_IT |
| UART | UART_Printf |
| UART | UART_WakeUpFromStopUsingFIFO |
| WWDG | WWDG_Example |

> 分类统计：ADC(8)、CEC(1)、COMP(3)、Cortex(1)、CRC(3)、DAC(2)、DMA(4)、FDCAN(5)、FLASH(1)、GPIO(1)、I2C(2)、IWDG(1)、LPTIM(5)、MDMA(2)、OPAMP(2)、PWR(2)、QSPI(3)、RCC(1)、RNG(1)、RTC(3)、SAI(2)、SD(4)、TIM(12)、UART(5)、WWDG(1)

## 五、独立工程（共 23 个）

| 工程 | 说明 | 工程数 |
|------|------|:---:|
| `SDK/hello_world/` | USART1 串口收发（printf 重定向 + 中断回显 + RGB LED 心跳） | 1 |
| `SDK/Applications/DCMI2LCD_OV5640_OV2640/` | DCMI 摄像头采集 + SPI LCD 显示（OV5640 / OV2640） | 1 |
| `SDK/Applications/ExtMem_XIP/` | 外部 QSPI Flash 代码执行（XIP）：Boot + 2 个 App + Keil 下载算法 | 4 |
| `SDK/Applications/FatFs/` | FatFs 文件系统（uSD DMA 独立工程） | 1 |
| `SDK/Applications/FreeRTOS/` | FreeRTOS：Mail / MPU / Mutexes / Queues / Semaphore / SemaphoreFromISR / Signal / ThreadCreation | 8 |
| `SDK/Applications/LCD/` | SPI LCD 显示 | 1 |
| `SDK/Applications/QSPI_FLASH/` | QSPI Flash 读写（W25Q128） | 1 |
| `SDK/Applications/SPI_FLASH/` | SPI Flash 读写（W25Q64） | 1 |
| `SDK/Applications/USB_Device/` | USB Device：CDC / CustomHID / DFU / HID / HID_LPM | 5 |

> 工程总数：Examples **75** 个 + 独立工程 **23** 个 = **98** 个
