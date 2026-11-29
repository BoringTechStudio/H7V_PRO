# MDK_FLM —— Keil 下载算法（H7_W25Q128_H723VGT6.FLM）

把程序直接烧写进板载 QSPI NOR Flash（W25Q128，16 MB），供 `..\ExtMem_CodeExecution`
的 XIP 方案使用。

- 工程：`MDK-ARM\STM32H723VGT6-FLM.uvprojx`（ARMCC AC5，RWPI 位置无关）
- 输出：`H7_W25Q128_H723VGT6.FLM`（构建后自动拷贝到本目录）
- 器件描述：`Flash\FlashDev.c` —— 16 MB / 扇区 4 KB / 页 256 B，算法名 `H7_W25Q128_H723VGT6`
- 驱动：`Drivers\BSP\Src\QSPI_Flash.c` —— 基于 **HAL_OCTOSPI1**（H723 无 QUADSPI）：
  间接模式 `0x03` 读 / `0x02` 页编程 / `0x20`-`0x52`-`0xD8` 擦除，内存映射 `0x6B`
- 引脚：CLK PB2 / NCS PB10 / IO0 PD11 / IO1 PD12 / IO2 PE2 / IO3 PD13 (AF9)
- 时钟：`RCC_PERIPHCLK_OSPI` + `RCC_OSPICLKSOURCE_D1HCLK`，`ClockPrescaler = 2`

安装：把本目录的 `H7_W25Q128_H723VGT6.FLM` 拷到 `C:\Keil_v5\ARM\Flash\`，然后在
Options → Debug → Settings → Flash Download → Add 中选择 `H7_W25Q128_H723VGT6`。

编译结果：**0 Error / 0 Warning**。
