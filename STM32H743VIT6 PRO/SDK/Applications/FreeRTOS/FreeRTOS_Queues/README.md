# FreeRTOS 消息队列（Queue）示例 / FreeRTOS Queue demo

演示消息队列（Queue）。创建生产者 / 消费者两个线程，通过 `osMessageQueueNew(1, sizeof(uint16_t))` 传递 16 位数值，演示队列的阻塞与同步语义。

Demonstrates a message queue: a producer sends 16-bit values and a consumer receives them.

## 硬件 / Hardware

| 项目 | 说明 |
| --- | --- |
| MCU | STM32H743VIT6（H7V_PRO 板） |
| RTOS | FreeRTOS + CMSIS-RTOS v2 |
| 系统时钟 | 400 MHz（见 `main.c` 中 `SystemClock_Config()`） |
| RGB LED | 红 **PC0**(LED3) / 绿 **PC1**(LED1) / 蓝 **PC2**(LED4)，由 `BSP_LED_*` 控制 |
| 用户按键 | **PC13**（EXTI13，`BUTTON_TAMPER` / `USER_KEY` 别名） |

## 编译 / Build

- Keil MDK：`MDK-ARM/FreeRTOS_Queues.uvprojx`  
- 命令行：`UV4.exe -b MDK-ARM\FreeRTOS_Queues.uvprojx -j0 -o build.log`  
- 状态：已编译通过并生成 `FreeRTOS_Queues.axf`

## 运行现象 / Expected

收发成功后分别翻转 LED_RED / LED_GREEN（PC0 / PC1），表示队列工作正常。

## 代码结构 / Files

| 文件 | 作用 |
| --- | --- |
| `Core/Src/main.c` | HAL / BSP 初始化、RTOS 对象创建、线程函数 |
| `Core/Src/stm32h7xx_hal_msp.c` | 外设 MSP（GPIO / 时钟）配置 |
| `Core/Src/stm32h7xx_it.c` | 内核与 FreeRTOS 中断入口 |
| `Middlewares/Third_Party/FreeRTOS` | FreeRTOS 内核 + CMSIS-RTOS v2 适配（`cmsis_os2.c`） |
| `Drivers/BSP/STM32H7xx_H7V_NANO` | 板级 BSP（LED / 按键 / 串口） |
| `MDK-ARM/FreeRTOS_Queues.uvprojx` | Keil MDK 工程 |

## 说明 / Notes

- 队列长度 1、元素 `uint16_t`；生产者写满阻塞、消费者取空阻塞。
- 与 `FreeRTOS_Mail` 的区别：Mail 传指针型「邮件」，Queue 传值。

---
> 移植自 STM32H743I-EVAL 官方示例，已适配 H7V_PRO 板（STM32H743VIT6）。
