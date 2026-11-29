# STM32H750VBT6 目录说明

简体中文 | [English](./README_EN.md)

> **开发板**：H7V_PRO
> **主控**：STM32H750VBT6（LQFP100 封装）

## 一、板卡介绍

### 主控
- STM32H750VBT6，Cortex-M7，480 MHz 主频
- 128 KB Flash，1 MB RAM（片外 QSPI / SPI Flash 为选配，不标配）
- LQFP100 封装，82 个 I/O 全部引出到双排排针；与板载外设复用的 I/O 见引脚映射

### 时钟
- 25MHz HSE 晶振 ×1，32.768KHz LSE 晶振 ×1

### 外部存储（选配，不标配）
- W25Q64 片外 QSPI Flash ×1
- W25Q64 片外 SPI Flash ×1

### 按键 & LED
- 复位按键 ×1，用户按键（PC13）×1
- BOOT 按键 ×1（按下 BOOT 置高，用于进入 DFU / 串口下载）
- 电源 LED ×1，用户 RGB LED ×1（PC0 / PC1 / PC2）

### 接口
- USB TYPE-C 接口 ×1（直连芯片 PA11/PA12）
- LCD 接口 ×1（SPI 半双工驱动，彩色 IPS TFT）
- QSPI Flash 接口 ×1（W25Q64）
- SPI Flash 接口 ×1（W25Q64）
- SD 卡接口 ×1（SDMMC1，4-bit + 插卡检测）
- DCMI 摄像头接口 ×1（OV7725）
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
| `SDK/Examples/` | 外设驱动例程（27 个外设分类，91 个独立外设驱动例程） |
| `SDK/Applications/` | 独立应用（DCMI2LCD_OV7725 / ExtMem_XIP / FatFs / FreeRTOS / OPENMV4 / QSPI_FLASH / SD+FATFS / SPI_FLASH / SPI_LCD / USB_Device） |
| `SDK/hello_world/` | USART1 串口示例（printf 重定向 + 中断回显 + RGB LED 心跳） |
| `PinMap.md` | 板级引脚定义 |
| `README.md` / `README_EN.md` | 本说明文档（中文 / 英文） |

## 四、Examples 例程库（27 类 / 共 91 个独立外设驱动例程）

| 分类 | 例程名称 |
|------|----------|
| ADC | ADC_AnalogWatchdog |
| ADC | ADC_DAC_Interconnect |
| ADC | ADC_DifferentialMode |
| ADC | ADC_DMA_Transfer |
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
| DAC | DAC_DualConversion |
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
| FLASH | FLASH_SwapBank |
| GPIO | GPIO_EXTI |
| HRTIM | HRTIM_Arbitrary_Waveform |
| HRTIM | HRTIM_DAC_ADC_Interconnect |
| HRTIM | HRTIM_ExternalEvents |
| HRTIM | HRTIM_FaultEvent |
| HRTIM | HRTIM_MultiplePWM |
| HRTIM | HRTIM_PWM_DifferentFrequencies |
| HSEM | HSEM_ProcessSync |
| HSEM | HSEM_ReadLock |
| I2C | I2C_EEPROM_fast_mode_plus |
| I2C | I2C_WakeUpFromStop |
| IWDG | IWDG_WindowMode |
| LPTIM | LPTIM_Encoder |
| LPTIM | LPTIM_PulseCounter |
| LPTIM | LPTIM_PWM_LSE |
| LPTIM | LPTIM_PWMExternalClock |
| LPTIM | LPTIM_Timeout |
| MDMA | MDMA_GPDMA_Triggering |
| MDMA | MDMA_LinkedList |
| OPAMP | OPAMP_Follower |
| OPAMP | OPAMP_PGA_ExternalBias |
| PWR | PWR_Domain3SystemControl |
| PWR | PWR_STANDBY |
| PWR | PWR_STANDBY_RTC |
| PWR | PWR_STOP_DataRetain |
| PWR | PWR_STOP_RTC |
| QSPI | QSPI_MemoryMapped |
| QSPI | QSPI_MemoryMappedDual |
| QSPI | QSPI_ReadWriteDual_DMA |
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

> 分类统计：ADC(9)、CEC(1)、COMP(3)、Cortex(1)、CRC(3)、DAC(3)、DMA(4)、FDCAN(5)、FLASH(2)、GPIO(1)、HRTIM(6)、HSEM(2)、I2C(2)、IWDG(1)、LPTIM(5)、MDMA(2)、OPAMP(2)、PWR(5)、QSPI(5)、RCC(1)、RNG(1)、RTC(3)、SAI(2)、SD(4)、TIM(12)、UART(5)、WWDG(1)

## 五、独立工程（共 24 个）

| 工程 | 说明 | 工程数 |
|------|------|:---:|
| `SDK/hello_world/` | USART1 串口收发（printf 重定向 + 中断回显 + RGB LED 心跳） | 1 |
| `SDK/Applications/DCMI2LCD_OV7725/` | DCMI 摄像头采集 + SPI LCD 显示（OV7725） | 1 |
| `SDK/Applications/ExtMem_XIP/` | 外部 QSPI Flash 代码执行（XIP）：Boot + 2 个 App + Keil 下载算法 | 4 |
| `SDK/Applications/FatFs/` | FatFs 文件系统（uSD DMA 独立工程） | 1 |
| `SDK/Applications/FreeRTOS/` | FreeRTOS：Mail / MPU / Mutexes / Queues / Semaphore / SemaphoreFromISR / Signal / ThreadCreation | 8 |
| `SDK/Applications/OPENMV4/` | OpenMV4 机器视觉固件（`openmv.bin`，非 Keil 工程） | — |
| `SDK/Applications/QSPI_FLASH/` | QSPI Flash 读写（W25Q64） | 1 |
| `SDK/Applications/SD+FATFS/` | SD 卡 + FatFs 综合示例 | 1 |
| `SDK/Applications/SPI_FLASH/` | SPI Flash 读写（W25Q64） | 1 |
| `SDK/Applications/SPI_LCD/` | SPI LCD 显示（1.47 / 2.0 / 2.4 寸） | 1 |
| `SDK/Applications/USB_Device/` | USB Device：CDC / CustomHID / DFU / HID / HID_LPM | 5 |

> 工程总数：Examples **91** 个 + 独立工程 **24** 个 = **115** 个（`OPENMV4/` 只存放固件，不计入工程数）

## 六、OpenMV4 支持

本板可运行 **OpenMV4** 机器视觉固件。官方固件与本板硬件不一致（25 MHz HSE 晶振），需使用厂家重新编译的 bin：

- 固件：`SDK/Applications/OPENMV4/openmv.bin`（约 1.91 MB，烧写地址 **`0x08000000`**）
- 摄像头使用 **OV7725**，接 DCMI 接口时注意 1 脚方向
- **H750VBT6 原厂片内 Flash 仅 128 KB**，烧写前请先确认芯片实际容量，详见该目录 README
- 其余操作与官方 OpenMV4 一致，完整步骤见 `SDK/Applications/OPENMV4/README.md`
