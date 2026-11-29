# H7V_PRO 开发板 SDK / H7V_PRO Board SDK

本仓库是 **H7V_PRO** 开发板（STM32H7，LQFP100）的完整 Keil MDK 工程树，包含三个主控版本。

This repository holds the complete Keil MDK project trees for the **H7V_PRO** board (STM32H7, LQFP100)
in three MCU variants.

## 一、主控版本 / MCU variants

| 目录 Folder | 主控 MCU | 内核 Core | Flash | RAM | Keil 工程 Projects |
| --- | --- | --- | --- | --- | --- |
| `STM32H723VGT6 PRO` | STM32H723VGT6 | Cortex-M7 @ 550 MHz | 1 MB | 564 KB | 98 |
| `STM32H743VIT6 PRO` | STM32H743VIT6 | Cortex-M7 @ 480 MHz | 2 MB | 1 MB | 115 |
| `STM32H750VBT6 PRO` | STM32H750VBT6 | Cortex-M7 @ 480 MHz | 128 KB | 1 MB | 115 |

> 三个目录的**引脚、时钟、板级外设完全一致**，只有主控型号与存储容量不同，可互换烧写同一套例程。
> All three share the same pinout, clock tree and board peripherals — only the MCU and memory differ.

## 二、目录说明 / Layout

```
H7V_PRO/
├─ README.md                              ← 本文件 / this file
├─ .gitignore
├─ PinMap.md                              ← 板级引脚定义 / board pin map（H7V_PRO 三块板共用）
├─ STM32H723VGT6 PRO/
│  ├─ README.md / README_EN.md            板卡说明 / board guide
│  ├─ PinMap.md                           引脚映射 / pin map
│  └─ SDK/
│     ├─ README.md / README_EN.md         SDK 说明（例程清单 / 移植改动）
│     ├─ Examples/<分类>/<例程>/            ST 官方外设例程
│     └─ Applications/                    独立应用（+ 部分型号的 hello_world）
├─ STM32H743VIT6 PRO/
└─ STM32H750VBT6 PRO/
```

每个工程目录都是**自包含**的：`Drivers/`（CMSIS + STM32H7xx_HAL_Driver + 本板 BSP + Components）、
`Middlewares/`（FreeRTOS / USB Device Library / FatFs）随工程一起提交，`git clone` 后无需任何额外依赖，
直接用 Keil 打开 `.uvprojx` 即可编译。

Every project folder is self-contained: `Drivers/` (CMSIS + HAL + board BSP + components) and
`Middlewares/` (FreeRTOS / USB / FatFs) are committed, so a fresh clone builds with Keil as-is.

## 三、编译 / Build

1. Keil MDK 5（ARMCC V5.06 update 7）+ `Keil.STM32H7xx_DFP` 支持包；
2. 打开 `SDK/Examples/<分类>/<例程>/MDK-ARM/*.uvprojx` 或 `SDK/Applications/<工程>/MDK-ARM/*.uvprojx`；
3. 编译产物默认输出到 `MDK-ARM/<工程名>/`（已在 `.gitignore` 中忽略）；
4. 清理中间文件可用 Keil 的 *Project → Clean*，或删除 `MDK-ARM/<工程名>/` 目录。

## 四、外设与板级资源 / Peripherals

详见 [PinMap.md](./PinMap.md)：

- RGB LED：PC0 / PC1 / PC2
- 用户按键：PC13（EXTI13）
- 调试串口：USART1 PA9 / PA10
- USB：PA11 / PA12（USB Device）
- SPI LCD：PD3/PD4/PB4/PB5/PB3/PD7（PWR/RST/DC/SDA/SCL/CS）
- QSPI Flash：PB2/PB10/PD11/PD12/PE2/PD13（W25Q128）
- SD 卡：SDMMC1（PD2/PC12/PC8-PC11 + PD15 卡检测）
- DCMI 摄像头：OV5640 / OV2640

## 五、重新生成 / Regeneration

本仓库的工程树由 CubeMX/Keil 工程按 ST 官方例程适配而来，移植与适配记录见各目录下的
`README.md` / `SDK/README.md`；如需按 ST 固件包重新生成，可参考其中的“移植说明”章节。
