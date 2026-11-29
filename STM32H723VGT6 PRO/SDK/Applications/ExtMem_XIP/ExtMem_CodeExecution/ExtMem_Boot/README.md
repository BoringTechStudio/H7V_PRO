# ExtMem_Boot（STM32H723VGT6 PRO）

ExtMem 引导程序：让外部 QSPI Flash 变成可执行内存（XIP）。

- 链接地址：内部 Flash `0x08000000`（1 MB）
- 工程：`MDK-ARM\ExtMem_Boot.uvprojx`
- 启动流程：`OSPI_Startup()` → 初始化 OCTOSPI1 → 读指令 `0x6B` 切换内存映射 →
  `Memory_Startup()` 成功后将 MSP 设为 `*(0x90000000)` 并跳转到 `*(0x90000000 + 4)`
- OCTOSPI1 引脚：CLK PB2 / NCS PB10 / IO0 PD11 / IO1 PD12 / IO2 PE2 / IO3 PD13 (AF9)
- 外部 Flash：W25Q128，16 MB（`DeviceSize = 24`）

编译结果：**0 Error / 0 Warning**。
