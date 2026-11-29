# FreeRTOS 互斥量（Mutex）示例 / FreeRTOS Mutex demo

演示互斥量（Mutex）与优先级继承。创建高 / 中 / 低三个不同优先级的线程，共享同一把 `osMutex`；验证在互斥保护下高优先级线程不会被中优先级线程长时间阻塞（优先级继承缓解优先级反转）。

Demonstrates a mutex shared by three threads of different priorities, showing priority inheritance and avoidance of priority inversion.

## 硬件 / Hardware

| 项目 | 说明 |
| --- | --- |
| MCU | STM32H743VIT6（H7V_PRO 板） |
| RTOS | FreeRTOS + CMSIS-RTOS v2 |
| 系统时钟 | 400 MHz（见 `main.c` 中 `SystemClock_Config()`） |
| RGB LED | 红 **PC0**(LED3) / 绿 **PC1**(LED1) / 蓝 **PC2**(LED4)，由 `BSP_LED_*` 控制 |
| 用户按键 | **PC13**（EXTI13，`BUTTON_TAMPER` / `USER_KEY` 别名） |

## 编译 / Build

- Keil MDK：`MDK-ARM/FreeRTOS_Mutexes.uvprojx`  
- 命令行：`UV4.exe -b MDK-ARM\FreeRTOS_Mutexes.uvprojx -j0 -o build.log`  
- 状态：已编译通过并生成 `FreeRTOS_Mutexes.axf`

## 运行现象 / Expected

三个线程通过 LED_RED / LED_GREEN / LED_BLUE（PC0 / PC1 / PC2）指示执行顺序与互斥保护结果，正常时按预期节奏交替闪烁。

## 代码结构 / Files

| 文件 | 作用 |
| --- | --- |
| `Core/Src/main.c` | HAL / BSP 初始化、RTOS 对象创建、线程函数 |
| `Core/Src/stm32h7xx_hal_msp.c` | 外设 MSP（GPIO / 时钟）配置 |
| `Core/Src/stm32h7xx_it.c` | 内核与 FreeRTOS 中断入口 |
| `Middlewares/Third_Party/FreeRTOS` | FreeRTOS 内核 + CMSIS-RTOS v2 适配（`cmsis_os2.c`） |
| `Drivers/BSP/STM32H7xx_H7V_NANO` | 板级 BSP（LED / 按键 / 串口） |
| `MDK-ARM/FreeRTOS_Mutexes.uvprojx` | Keil MDK 工程 |

## 说明 / Notes

- 线程优先级与节奏见 `main.c` 中 `osThreadAttr_t.priority` 与线程内 `osDelay`。
- 线程挂起状态判断使用 CMSIS-RTOS v2 的 `osThreadBlocked`（挂起即处于 Blocked）。

---
> 移植自 STM32H743I-EVAL 官方示例，已适配 H7V_PRO 板（STM32H743VIT6）。
