# USART1 串口回显示例 / USART1 echo demo

USART1 以 115200 8N1 输出板级横幅，并开启 1 字节中断接收，收到的每个字符原样回显。

USART1 runs at 115200 8N1: it prints a board banner and echoes every received byte back through a 1-byte interrupt driven reception.

## 硬件 / Hardware

| 项目 | 说明 |
| --- | --- |
| MCU | STM32H723VGT6，HSE 25 MHz → PLL1（M=2 N=44 P=1）→ SYSCLK 550 MHz，HCLK 275 MHz |
| 串口 | USART1，**PA9 (TX) / PA10 (RX)**，AF7，115200 8N1 |
| 库 | MicroLIB（`<useUlib>1</useUlib>`），`printf` 只需重定向 `fputc` |
| 调试口 | 板载 ST-LINK / DAP，SWD |

## 编译 / Build

- Keil MDK：`MDK-ARM/STM32H723VGT6.uvprojx`
- 命令行：`UV4.exe -b MDK-ARM\STM32H723VGT6.uvprojx -j0 -o build.log`
- 当前状态：**0 Error / 0 Warning**

## 运行 / Expected output

串口助手（115200 8N1，建议勾选“发送新行”）上电后看到：

```
=====================================
 Boring-TECH  STM32H723VGT6
 USART1 : PA9(TX) / PA10(RX) 115200 8N1
 UID    : 00210041-32355105-30383933
 Type any character, it is echoed back.
=====================================
```

随后输入的每个字符都会立即被回显（例如输入 `abc` 得到 `abc`）。

- 无任何输出 → 检查 TX 是否接在 PA9、波特率是否为 115200、`MX_USART1_UART_Init()` 是否被调用；
- 有横幅但无回显 → 检查 RX 是否接在 PA10，或中断优先级 / `HAL_UART_Receive_IT()` 是否被提前打断。

## 代码结构 / Files

| 文件 | 作用 |
| --- | --- |
| `Core/Src/main.c` | `fputc()` 重定向（直接写 `USART1->TDR`）、`PrintBanner()`、回显回调 `HAL_UART_RxCpltCallback()` |
| `Core/Src/usart.c` | USART1 初始化（115200 8N1）与 NVIC 配置 |
| `Core/Src/stm32h7xx_it.c` | 中断向量，`USART1_IRQHandler()` 调用 HAL 处理函数 |
| `Core/Src/gpio.c` | PA9 / PA10 复用为 AF7 |

## 说明 / Notes

- `fputc()` 采用寄存器直写 `USART1->TDR`（等待 `USART_ISR_TXE_TXFNF`），比每字符调用一次 `HAL_UART_Transmit()` 更省开销，日志打印不会明显拖慢主循环。
- 回显回调用 `HAL_UART_Transmit()` 发送（超时 `BSP_USART_TX_TIMEOUT_MS = 1000 ms`），发送完成后立刻重新挂上 `HAL_UART_Receive_IT()`，因此可以连续接收。
- 如需接收整行命令，可把 1 字节接收改为定长 DMA 接收 + 空闲中断（IDLE）。
