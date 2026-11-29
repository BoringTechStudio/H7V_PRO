# FatFs + microSD（DMA）示例 / FatFs + microSD (DMA) demo

基于 SDMMC1 + DMA 访问 microSD 卡，使用 FatFs 挂载 / 格式化 FAT 卷，创建 `STM32.TXT` 写入内容后读回校验。

microSD + FatFs demo over SDMMC1 DMA: mount / format, write a file and read it back for verification.

## 硬件 / Hardware

| 项目 | 说明 |
| --- | --- |
| MCU | STM32H743VIT6（H7V_PRO 板） |
| 存储介质 | microSD 卡（SDMMC1，4-bit + DMA） |
| SD 引脚 | CMD **PD2** / CLK **PC12** / D0-D3 **PC8-PC11** / 卡检测 **PD15** |
| 文件系统 | FatFs（配置见 `ffconf.h`） |
| 指示 LED | 成功点亮 LED_GREEN(PC1)，失败点亮 LED_RED(PC0) |

## 编译 / Build

- Keil MDK：`MDK-ARM/FatFs_uSD_DMA_Standalone.uvprojx`  
- 命令行：`UV4.exe -b MDK-ARM\FatFs_uSD_DMA_Standalone.uvprojx -j0 -o build.log`  
- 状态：已编译通过并生成 `FatFs_uSD_DMA_Standalone.axf`

## 运行现象 / Expected

插入 SD 卡上电：成功时点亮 LED_GREEN（PC1），失败时点亮 LED_RED（PC0）。

## 代码结构 / Files

| 文件 | 作用 |
| --- | --- |
| `Core/Src/main.c` | SD 初始化、FatFs 挂载 / 格式化 / 读写校验 |
| `Core/Src/sd_diskio_dma.c` | FatFs 的 SD 磁盘 I/O（DMA） |
| `Core/Src/stm32h7xx_hal_msp.c` | SDMMC1 / DMA MSP 配置 |
| `Middlewares/Third_Party/FatFs` | FatFs 文件系统 |
| `Drivers/BSP/STM32H7xx_H7V_NANO` | 板级 BSP（SD / LED） |
| `MDK-ARM/FatFs_uSD_DMA_Standalone.uvprojx` | Keil MDK 工程 |

## 说明 / Notes

- 若卡未格式化，会先用 `f_mkfs()` 建立 FAT 卷。
- SD 卡检测为高电平有效（PD15）。
- FatFs 选项见 `ffconf.h`（如 `_USE_LFN`）。

---
> 移植自 STM32H743I-EVAL 官方示例，已适配 H7V_PRO 板（STM32H743VIT6）。
