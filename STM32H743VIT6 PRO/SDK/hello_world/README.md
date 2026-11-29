# USART 串口示例 / USART echo demo

面向 **STM32H743VIT6 PRO** 板（LQFP100）的最小串口工程：`printf` 重定向、中断接收回显、RGB LED 心跳、启动时打印 MCU UID。

A minimal USART demo for the **STM32H743VIT6 PRO** board: `printf` retarget, interrupt driven echo, RGB LED heartbeat and MCU UID printout at start-up.

## 硬件 / Hardware

| 项目 | 说明 |
| --- | --- |
| MCU | STM32H743VIT6（Cortex-M7，HSE 25 MHz，SYSCLK 400 MHz，AXI 200 MHz） |
| 串口 | USART1，TX = **PA9**（AF7），RX = **PA10**（AF7），**115200 8N1** |
| 指示灯 | RGB LED：RED = PC0，GREEN = PC1，BLUE = PC2（低电平点亮） |
| 按键 | USER_KEY = PC13 |

## 编译 / Build

- Keil MDK（ARM Compiler 5）：打开 `MDK-ARM/hello_world.uvprojx`，F7 编译，F8 下载。
- 命令行：`UV4.exe -b MDK-ARM\hello_world.uvprojx -j0 -o build.log`
- 当前状态：**0 Error / 0 Warning**（Code 18074 / RO 810 / RW 28 / ZI 4340）

## 运行 / Expected output

打开串口助手（115200 8N1，建议勾选“发送新行”），复位后看到：

```
=====================================
 Boring-TECH  STM32H743VIT6 PRO
 USART1 : PA9(TX) / PA10(RX) 115200 8N1
 UID    : 002B0048-33385112-38383434
 Type any character, it is echoed back.
=====================================
```

之后**输入任意字符都会被回显**；红色 LED 每 500 ms 翻转一次。

## 代码结构 / Files

| 文件 | 作用 |
| --- | --- |
| `Core/Src/main.c` | 初始化 + `PrintBanner()` + 主循环（LED 心跳） |
| `Core/Src/usart.c` | CubeMX 生成的 USART1 配置（115200 8N1、NVIC） |
| `Components/BSP/BSP_USART.c` | `fputc` 重定向到 USART1；`HAL_UART_RxCpltCallback()` 回显并重新开启接收 |
| `Components/BSP/BSP_GPIO.h` | `LED_R/G/B()`、`LED_x_TogglePin` 宏 |

## 说明 / Notes

- 回显在中断里做：先发送再 `HAL_UART_Receive_IT()` 重新武装，避免丢字节。
- 串口打印使用 `fputc` 钩子，MicroLIB 与标准库都可用（本项目未开 MicroLIB）。
- 若想改用其它波特率，修改 `usart.c` 中的 `huart1.Init.BaudRate` 即可。
