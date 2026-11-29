# FreeRTOS 线程标志（Thread Flags）示例 / FreeRTOS Thread Flags demo

演示线程标志（Thread Flags / 事件）。`Signal_Gen_Thread` 周期性置位标志 `BIT_0` 与 `BIT_1|BIT_2`；`LED_Thread1` 等待 `BIT_0`、`LED_Thread2` 等待 `BIT_1|BIT_2`，分别翻转 LED_GREEN / LED_BLUE。

Demonstrates thread flags: a signal generator sets flags, and two LED threads wait on different flag sets.

## 硬件 / Hardware

| 项目 | 说明 |
| --- | --- |
| MCU | STM32H750VBT6（H7V_PRO 板） |
| RTOS | FreeRTOS + CMSIS-RTOS v2 |
| 系统时钟 | 400 MHz（见 `main.c` 中 `SystemClock_Config()`） |
| RGB LED | 红 **PC0**(LED3) / 绿 **PC1**(LED1) / 蓝 **PC2**(LED4)，由 `BSP_LED_*` 控制 |
| 用户按键 | **PC13**（EXTI13，`BUTTON_TAMPER` / `USER_KEY` 别名） |

## 编译 / Build

- Keil MDK：`MDK-ARM/FreeRTOS_Signal.uvprojx`  
- 命令行：`UV4.exe -b MDK-ARM\FreeRTOS_Signal.uvprojx -j0 -o build.log`  
- 状态：已编译通过并生成 `FreeRTOS_Signal.axf`

## 运行现象 / Expected

两个 LED 线程在收到对应标志后翻转 LED_GREEN / LED_BLUE（PC1 / PC2）。

## 代码结构 / Files

| 文件 | 作用 |
| --- | --- |
| `Core/Src/main.c` | HAL / BSP 初始化、RTOS 对象创建、线程函数 |
| `Core/Src/stm32h7xx_hal_msp.c` | 外设 MSP（GPIO / 时钟）配置 |
| `Core/Src/stm32h7xx_it.c` | 内核与 FreeRTOS 中断入口 |
| `Middlewares/Third_Party/FreeRTOS` | FreeRTOS 内核 + CMSIS-RTOS v2 适配（`cmsis_os2.c`） |
| `Drivers/BSP/STM32H7xx_H7V_NANO` | 板级 BSP（LED / 按键 / 串口） |
| `MDK-ARM/FreeRTOS_Signal.uvprojx` | Keil MDK 工程 |

## 说明 / Notes

- 使用 `osThreadFlagsSet` / `osThreadFlagsWait`。
- `osFlagsWaitAll` 表示需同时满足全部标志位。

---
> 移植自 STM32H743I-EVAL 官方示例，已适配 H7V_PRO 板（STM32H750VBT6）。
