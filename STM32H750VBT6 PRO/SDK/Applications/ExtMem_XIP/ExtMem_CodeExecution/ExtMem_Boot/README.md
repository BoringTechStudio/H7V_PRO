# ExtMem_Boot — 从 QSPI 外部 Flash 执行（引导程序）

烧到内部 Flash 的引导程序：初始化板载 QSPI NOR Flash 并切换到内存映射(XIP)模式，
随后跳到 `0x90000000` 执行外部 Flash 里的应用。

## 硬件

| 项目 | 值 |
| --- | --- |
| MCU | STM32H750VBT6 |
| 内部 Flash | 128 KB（本引导程序约 7 KB） |
| 外部 QSPI Flash | W25Q128 (16 MB) |
| XIP 窗口 | `0x90000000`，16 MB（QUADSPI `FlashSize = 23`） |
| QSPI 引脚 | CLK PB2 / NCS PB10 / IO0 PD11 / IO1 PD12 / IO2 PE2 / IO3 PD13（AF9） |
| 应用入口 | `APPLICATION_ADDRESS = 0x90000000` |

## 文件

| 文件 | 说明 |
| --- | --- |
| `Core/Src/main.c` | 内存初始化 → 关 Cache/SysTick → 取 SP 与复位向量跳到应用 |
| `Core/Src/qspi_xip.c` | QUADSPI 初始化 + `0x6B` 四线快速读（8 dummy）→ 内存映射模式 |
| `Core/Inc/memory.h` | `CODE_AREA = USE_QSPI`、`DATA_AREA = USE_INTERNAL_SRAM` |

## 编译

Keil：`MDK-ARM/ExtMem_Boot.uvprojx`，**0 Error / 0 Warning**
`UV4.exe -b MDK-ARM\ExtMem_Boot.uvprojx -j0 -o build.log`

## 运行步骤

1. 编译 `ExtMem_App_LedToggling` / `ExtMem_App_FreeRTOS`，得到链接在 `0x90000000` 的镜像
2. 把该镜像烧到 QSPI Flash `0x90000000`
3. 把本 `ExtMem_Boot.hex` 烧到内部 Flash `0x08000000`
4. 复位 → 引导程序切 QSPI 内存映射 → 跳转执行应用

> 若板上是 8 MB 的 GD25Q64，可把 `qspi_xip.c` 中 `QSPI_FLASH_SIZE` 由 `23` 改为 `22`。
