# FreeRTOS 邮箱（Mailbox）示例 / FreeRTOS Mailbox demo

演示 FreeRTOS 邮箱（Mailbox，基于消息队列实现）。创建生产者 `MailQueueProducer` 与消费者 `MailQueueConsumer` 两个线程，通过 `osMessageQueueNew()` 建立的消息队列传递指针型「邮件」`Amail_TypeDef*`。

FreeRTOS mailbox demo built on a message queue: a producer thread posts pointers and a consumer thread receives them.

## 硬件 / Hardware

| 项目 | 说明 |
| --- | --- |
| MCU | STM32H750VBT6（H7V_PRO 板） |
| RTOS | FreeRTOS + CMSIS-RTOS v2 |
| 系统时钟 | 400 MHz（见 `main.c` 中 `SystemClock_Config()`） |
| RGB LED | 红 **PC0**(LED3) / 绿 **PC1**(LED1) / 蓝 **PC2**(LED4)，由 `BSP_LED_*` 控制 |
| 用户按键 | **PC13**（EXTI13，`BUTTON_TAMPER` / `USER_KEY` 别名） |

## 编译 / Build

- Keil MDK：`MDK-ARM/FreeRTOS_Mail.uvprojx`  
- 命令行：`UV4.exe -b MDK-ARM\FreeRTOS_Mail.uvprojx -j0 -o build.log`  
- 状态：已编译通过并生成 `FreeRTOS_Mail.axf`

## 运行现象 / Expected

生产者发送、消费者接收成功后分别翻转 LED_RED / LED_GREEN（PC0 / PC1），两灯交替闪烁表示 mailbox 收发正常。

## 代码结构 / Files

| 文件 | 作用 |
| --- | --- |
| `Core/Src/main.c` | HAL / BSP 初始化、RTOS 对象创建、线程函数 |
| `Core/Src/stm32h7xx_hal_msp.c` | 外设 MSP（GPIO / 时钟）配置 |
| `Core/Src/stm32h7xx_it.c` | 内核与 FreeRTOS 中断入口 |
| `Middlewares/Third_Party/FreeRTOS` | FreeRTOS 内核 + CMSIS-RTOS v2 适配（`cmsis_os2.c`） |
| `Drivers/BSP/STM32H7xx_H7V_NANO` | 板级 BSP（LED / 按键 / 串口） |
| `MDK-ARM/FreeRTOS_Mail.uvprojx` | Keil MDK 工程 |

## 说明 / Notes

- 队列长度由 `MAIL_SIZE` 决定，消息大小为指针 `sizeof(Amail_TypeDef *)`。
- 生产 / 消费者可配置不同优先级，便于观察调度顺序。

---
> 移植自 STM32H743I-EVAL 官方示例，已适配 H7V_PRO 板（STM32H750VBT6）。
