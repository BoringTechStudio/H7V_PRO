# ExtMem_App_FreeRTOS — FreeRTOS 双线程（代码运行在 QSPI 外部 Flash）

两个线程分别翻转 LED，验证内核运行在 XIP 代码上。

## 内存布局

| 区域 | 地址 | 大小 | 说明 |
| --- | --- | --- | --- |
| 代码（LR_IROM1/ER_IROM1） | `0x90000000` | 16 MB 窗口 | 外部 QSPI Flash，XIP 执行 |
| 数据/栈/堆（RW_IRAM1） | `0x20000000` | 128 KB | 内部 DTCM |
| 向量表 | `0x90000000` | — | `SCB->VTOR = APPLICATION_ADDRESS` |

- MCU：STM32H750VBT6（内部 Flash 128 KB，本应用不占用）
- 外部 QSPI Flash：W25Q128 (16 MB)
- 工程已定义 `APPLICATION_ADDRESS=0x90000000U`

## 文件

| 文件 | 说明 |
| --- | --- |
| `Core/Src/main.c` | 应用主体 |
| `Core/Src/stm32h7xx_it.c` | 中断入口 |
| `Core/Src/system_stm32h7xx.c` | 时钟配置 + 向量表重定位到 `APPLICATION_ADDRESS` |
| `MDK-ARM/SCT/ExtMem_App_FreeRTOS.sct` | XIP 分散加载文件 |
| `Middlewares/Third_Party/FreeRTOS` | FreeRTOS 内核 + CMSIS-RTOS2（沿用仓库中已验证版本） |

## 编译

Keil：`MDK-ARM/ExtMem_App_FreeRTOS.uvprojx`，**0 Error / 0 Warning**
`UV4.exe -b MDK-ARM\ExtMem_App_FreeRTOS.uvprojx -j0 -o build.log`

## 运行

1. 把本工程镜像烧到 QSPI Flash `0x90000000`
2. 把 `ExtMem_Boot` 烧到内部 Flash `0x08000000`
3. 复位后引导程序跳转过来，LED 开始闪烁

> 也可在 Keil 里把下载算法换成本板 QSPI 算法，直接把本工程下载到外部 Flash 调试。
