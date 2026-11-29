# ExtMem_App_FreeRTOS（STM32H723VGT6 PRO）

XIP 应用例程：FreeRTOS 双线程（LED 闪烁 + 打印）。

- 链接地址：QSPI Flash `0x90000000`（scatter 中使用 16 MB 空间，RW/ZI 放在 DTCM `0x20000000`）
- 工程：`MDK-ARM\ExtMem_App_FreeRTOS.uvprojx`
- Middlewares：复用 SDK 的 `Applications\FreeRTOS\FreeRTOS_ThreadCreation`（FreeRTOS 内核 + `FreeRTOSConfig.h` + TIM 时基）
- 下载：先安装 `..\..\MDK_FLM\H7_W25Q128_H723VGT6.FLM` 下载算法，再烧写到 `0x90000000`
- 运行：由 `ExtMem_Boot` 初始化 OCTOSPI1 并跳转过来

编译结果：**0 Error / 0 Warning**。
