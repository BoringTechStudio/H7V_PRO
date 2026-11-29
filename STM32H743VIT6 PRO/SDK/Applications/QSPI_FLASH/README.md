# QSPI Flash 读写示例 / QSPI Flash demo

使用 QUADSPI 外接 SPI NOR Flash，上电自动识别芯片、打印容量，并做一次「擦除 → 编程 → 回读校验」自检。

QUADSPI external SPI NOR flash demo: identifies the fitted chip at start-up and runs an erase / program / read-back self test.

## 硬件 / Hardware

| 项目 | 说明 |
| --- | --- |
| MCU | STM32H743VIT6（QUADSPI，时钟来自 HCLK / 默认 200 MHz，Prescaler 2） |
| Flash | **W25Q64（8 MB / 64 Mbit，JEDEC `EF4017`）**；驱动按 JEDEC ID 识别容量，同时兼容 W25Q128、GD25Q64、GD25Q128 |
| 串口 | USART1，PA9 / PA10，115200 8N1 |

| Flash 引脚 | MCU 引脚 | 复用 |
| --- | --- | --- |
| CLK | **PB2** | AF9 |
| NCS | **PB10** | AF9 |
| IO0 | **PD11** | AF9 |
| IO1 | **PD12** | AF9 |
| IO2 | **PE2** | AF9 |
| IO3 | **PD13** | AF9 |

## 编译 / Build

- Keil MDK：`MDK-ARM/QSPI_FLASH.uvprojx`
- 命令行：`UV4.exe -b MDK-ARM\QSPI_FLASH.uvprojx -j0 -o build.log`
- 当前状态：**0 Error / 0 Warning**

## 运行 / Expected output

```
=====================================
 Boring-TECH  STM32H743VIT6 PRO
 QUADSPI : PB2 CLK, PB10 NCS, PD11..PD13 + PE2 IO0..IO3
=====================================
Flash   : W25Q64    8 MB  ID = EF4017
QSPI    : erase + write + read back ... PASS
```

- `Flash : unknown` → 检查芯片是否焊接 / 片选与 IO 引脚；
- `FAIL` → 通信能通但数据不对，通常是时序（dummy cycle）或电源问题。

## 代码结构 / Files

| 文件 | 作用 |
| --- | --- |
| `Core/Src/quadspi.c` | QUADSPI 初始化（`FlashSize = 22` → 2^23 = 8 MB，24 位地址）与引脚配置 |
| `Components/Devices/bsp_flash.h` | 命令与 JEDEC ID 定义（0x20 擦除 / 0x32 四线编程 / 0xEB 四线读） |
| `Components/Devices/bsp_flash_qspi.c` | `QSPI_ReadID / EraseSector / WriteBuffer / ReadBuffer / MemoryMapped` |
| `Core/Src/main.c` | 横幅、型号识别、256 字节擦写读校验 |

## 说明 / Notes

- 驱动按 **24 位地址** 命令集实现，W25Q64 的 8 MB 在 24 位地址范围内，驱动同样兼容 16 MB 器件（按 JEDEC ID 识别并打印容量）。
- 校验使用 256 字节递增图样，逐字节比对（第一扇区 0x000000 会被擦除，请勿在该地址存放数据）。
- 需要内存映射（XIP）时调用 `QSPI_MemoryMapped()`，映射基址 `0x90000000`。
