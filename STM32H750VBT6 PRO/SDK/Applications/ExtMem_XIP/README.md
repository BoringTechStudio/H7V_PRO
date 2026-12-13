# ExtMem_XIP — 外部 QSPI Flash 执行方案 / Execute-in-place from the QSPI NOR flash

把程序放进板载 QSPI NOR Flash（`0x90000000`）并在那里直接执行。三部分配合使用：

| 目录 | 作用 |
| --- | --- |
| `MDK_FLM\` | Keil 下载算法（`H7_W25Q64_H750VBT6.FLM`），用于把程序直接烧进 QSPI Flash |
| `ExtMem_CodeExecution\ExtMem_Boot\` | 引导程序，烧在**内部 Flash** `0x08000000`；初始化 QSPI 并切内存映射后跳到应用 |
| `ExtMem_CodeExecution\ExtMem_App_LedToggling\` | 应用例程（LED 闪烁），链接在 `0x90000000` |
| `ExtMem_CodeExecution\ExtMem_App_FreeRTOS\` | 应用例程（FreeRTOS 双线程），链接在 `0x90000000` |

## 使用流程

1. 安装下载算法：把 `MDK_FLM\H7_W25Q64_H750VBT6.FLM` 拷到 `C:\Keil_v5\ARM\Flash\`，
   在 Options → Debug → Settings → Flash Download → Add 里选中 `H7_W25Q64_H750VBT6`
2. 编译 `ExtMem_App_*`，下载到 QSPI Flash（`0x90000000`）
3. 编译 `ExtMem_Boot`，下载到内部 Flash（`0x08000000`）
4. 复位：Boot 初始化 QSPI → 切内存映射 → 跳转到 `0x90000000` 执行应用

## 相关参数

- MCU：STM32H750VBT6
- QSPI 引脚：CLK PB2 / NCS PB10 / IO0 PD11 / IO1 PD12 / IO2 PE2 / IO3 PD13（AF9）
- 外部 Flash：W25Q64 8 MB 几何（64 KB 扇区、256 B 页）；换成 W25Q128 16 MB 见 `MDK_FLM\README.md`

各子工程都有独立 `README.md`，编译均为 **0 Error / 0 Warning**。
