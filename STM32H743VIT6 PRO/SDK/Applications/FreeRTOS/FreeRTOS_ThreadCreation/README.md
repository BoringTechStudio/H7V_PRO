# FreeRTOS 线程创建示例 / FreeRTOS Thread Creation demo

最基本的线程创建示例。使用 `osThreadNew()` 创建两个线程 `LED_Thread1/2`，各自以不同周期翻转 LED1 / LED2，演示多线程并发调度。

The simplest thread-creation demo: two threads toggle LED1/LED2 at different periods.

## 硬件 / Hardware

| 项目 | 说明 |
| --- | --- |
| MCU | STM32H743VIT6（H7V_PRO 板） |
| RTOS | FreeRTOS + CMSIS-RTOS v2 |
| 系统时钟 | 400 MHz（见 `main.c` 中 `SystemClock_Config()`） |
| RGB LED | 红 **PC0**(LED3) / 绿 **PC1**(LED1) / 蓝 **PC2**(LED4)，由 `BSP_LED_*` 控制 |
| 用户按键 | **PC13**（EXTI13，`BUTTON_TAMPER` / `USER_KEY` 别名） |

## 编译 / Build

- Keil MDK：`MDK-ARM/FreeRTOS_ThreadCreation.uvprojx`  
- 命令行：`UV4.exe -b MDK-ARM\FreeRTOS_ThreadCreation.uvprojx -j0 -o build.log`  
- 状态：已编译通过并生成 `FreeRTOS_ThreadCreation.axf`

## 运行现象 / Expected

两个 LED 以不同频率闪烁，直观体现线程调度。

## 代码结构 / Files

| 文件 | 作用 |
| --- | --- |
| `Core/Src/main.c` | HAL / BSP 初始化、RTOS 对象创建、线程函数 |
| `Core/Src/stm32h7xx_hal_msp.c` | 外设 MSP（GPIO / 时钟）配置 |
| `Core/Src/stm32h7xx_it.c` | 内核与 FreeRTOS 中断入口 |
| `Middlewares/Third_Party/FreeRTOS` | FreeRTOS 内核 + CMSIS-RTOS v2 适配（`cmsis_os2.c`） |
| `Drivers/BSP/STM32H7xx_H7V_NANO` | 板级 BSP（LED / 按键 / 串口） |
| `MDK-ARM/FreeRTOS_ThreadCreation.uvprojx` | Keil MDK 工程 |

## 说明 / Notes

- 两个线程共用同一套 `osThreadAttr_t` 属性。
- LED1 = 绿(PC1)，LED2 = 橙 / 红。

---
> 移植自 STM32H743I-EVAL 官方示例，已适配 H7V_PRO 板（STM32H743VIT6）。
