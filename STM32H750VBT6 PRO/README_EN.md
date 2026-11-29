# STM32H750VBT6 Directory Guide

English | [简体中文](./README.md)

> **Board**: H7V_PRO
> **MCU**: STM32H750VBT6 (LQFP100 package)

## 1. Board Introduction

### MCU
- STM32H750VBT6, Cortex-M7, 480 MHz core clock
- 128 KB Flash, 1 MB RAM (external QSPI / SPI flash optional, not included)
- LQFP100 package, all 82 I/Os are routed to the dual-row headers; I/Os shared with onboard peripherals are listed in the pin map

### Clock
- 25 MHz HSE crystal ×1, 32.768 kHz LSE crystal ×1

### External Storage (optional, not included)
- W25Q64 external QSPI Flash ×1
- W25Q64 external SPI Flash ×1

### Buttons & LEDs
- Reset button ×1, user key (PC13) ×1
- BOOT button ×1 (pressing drives BOOT high, for entering DFU / serial bootloader)
- Power LED ×1, user RGB LED ×1 (PC0 / PC1 / PC2)

### Interfaces
- USB Type-C connector ×1 (directly connected to PA11/PA12)
- LCD header ×1 (SPI half-duplex driven, color IPS TFT)
- QSPI Flash header ×1 (W25Q64)
- SPI Flash header ×1 (W25Q64)
- SD card slot ×1 (SDMMC1, 4-bit + card detect)
- DCMI camera header ×1 (OV7725)
- RTC backup battery header ×1
- Debug/serial headers (SWD + USART1)

## 2. Board-Level Pin Map (PinMap.md)

| Function | Pin | Notes |
|------|------|------|
| RGB LED - Red | **PC0** | LED_RED |
| RGB LED - Green | **PC1** | LED_GREEN |
| RGB LED - Blue | **PC2** | LED_BLUE |
| User key (USER_KEY) | **PC13** | EXTI13 |
| UART1 - TX / RX | **PA9 / PA10** | USART1, AF7 |
| USB - DM / DP | PA11 / PA12 | — |
| SPI_LCD | PD3/PD4/PB4/PB5/PB3/PD7 | PWR/RST/DC/SDA/SCL/CS |
| QSPI_FLASH | PB2/PB10/PD11/PD12/PE2/PD13 | CLK/CS/D0/D1/D2/D3 |
| SPI_FLASH | PB13/PB12/PB14/PB15 | CLK/CS/MOSI/MISO |
| SD_CARD (SDMMC1) | PD2/PC12/PC8-11 + PD15 | CMD/CLK/D0-D3 + CD |
| DCMI | PA4/PB7/PA8/PA6 + PB8/PB9 + PC6/PC7/PE0/PE1/PE4/PB6/PE5/PE6/PE3 | HSYNC/VSYNC/XCLK/PCLK + SCL/SDA + D0-D8 |

## 3. Top-Level Directory Structure

| Path | Description |
|------|------|
| `SDK/` | Software Development Kit |
| `SDK/Examples/` | Peripheral driver examples (27 peripheral categories, 91 standalone peripheral driver examples) |
| `SDK/Applications/` | Standalone applications (DCMI2LCD_OV7725 / ExtMem_XIP / FatFs / FreeRTOS / OPENMV4 / QSPI_FLASH / SD+FATFS / SPI_FLASH / SPI_LCD / USB_Device) |
| `SDK/hello_world/` | USART1 serial demo (printf retarget + interrupt echo + RGB LED heartbeat) |
| `PinMap.md` | Board-level pin map |
| `README.md` / `README_EN.md` | This document (Chinese / English) |

## 4. Examples Library (27 categories / 91 standalone peripheral driver examples)

| Category | Example |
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

> Category stats: ADC(9), CEC(1), COMP(3), Cortex(1), CRC(3), DAC(3), DMA(4), FDCAN(5), FLASH(2), GPIO(1), HRTIM(6), HSEM(2), I2C(2), IWDG(1), LPTIM(5), MDMA(2), OPAMP(2), PWR(5), QSPI(5), RCC(1), RNG(1), RTC(3), SAI(2), SD(4), TIM(12), UART(5), WWDG(1)

## 5. Standalone Projects (24 in total)

| Project | Description | Count |
|------|------|:---:|
| `SDK/hello_world/` | USART1 serial transmit/receive (printf retarget + interrupt echo + RGB LED heartbeat) | 1 |
| `SDK/Applications/DCMI2LCD_OV7725/` | DCMI camera capture + SPI LCD display (OV7725) | 1 |
| `SDK/Applications/ExtMem_XIP/` | Execute-in-place from external QSPI flash: boot + 2 apps + Keil flash algorithm | 4 |
| `SDK/Applications/FatFs/` | FatFs file system (uSD DMA standalone project) | 1 |
| `SDK/Applications/FreeRTOS/` | FreeRTOS: Mail / MPU / Mutexes / Queues / Semaphore / SemaphoreFromISR / Signal / ThreadCreation | 8 |
| `SDK/Applications/OPENMV4/` | OpenMV4 machine-vision firmware (`openmv.bin`, not a Keil project) | — |
| `SDK/Applications/QSPI_FLASH/` | QSPI flash read/write (W25Q64) | 1 |
| `SDK/Applications/SD+FATFS/` | SD card + FatFs demo | 1 |
| `SDK/Applications/SPI_FLASH/` | SPI flash read/write (W25Q64) | 1 |
| `SDK/Applications/SPI_LCD/` | SPI LCD display (1.47 / 2.0 / 2.4 inch) | 1 |
| `SDK/Applications/USB_Device/` | USB Device: CDC / CustomHID / DFU / HID / HID_LPM | 5 |

> Total projects: Examples **91** + standalone **24** = **115** (`OPENMV4/` only stores firmware and is not counted)

## 6. OpenMV4 Support

The board can run the **OpenMV4** machine-vision firmware. The official image does not match this board's hardware (25 MHz HSE crystal), so the vendor-rebuilt binary is required:

- Firmware: `SDK/Applications/OPENMV4/openmv.bin` (~1.91 MB, flash address **`0x08000000`**)
- Use an **OV7725** camera on the DCMI header, mind pin-1 orientation
- **STM32H750VBT6 has only 128 KB of on-chip flash**; check the real die capacity before flashing (see that folder's README)
- Everything else matches official OpenMV4; full steps in `SDK/Applications/OPENMV4/README.md`
