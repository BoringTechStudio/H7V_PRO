# SPI LCD 显示示例 / SPI LCD demo

SPI1 驱动 1.47 英寸 IPS 屏（ST7789，320×172）：上电清屏、打印板级信息，然后每 500 ms 刷新一次计数并轮换 RGB 灯。

SPI1 driven 1.47" IPS panel (ST7789, 320x172): clears the screen, shows a board banner, then refreshes a counter every 500 ms while cycling the RGB LED.

## 硬件 / Hardware

| 项目 | 说明 |
| --- | --- |
| MCU | STM32H723VGT6，SYSCLK 550 MHz / HCLK 275 MHz |
| 屏 | 1.47" IPS，ST7789，**320×172**，旋转 90° |
| 总线 | SPI1，主机，`BaudRatePrescaler = 4` |
| 串口 | USART1，PA9 / PA10，115200 8N1（打印启动信息） |
| 库 | MicroLIB |

| LCD 引脚 | MCU 引脚 | 说明 |
| --- | --- | --- |
| LCD_SCL | **PB3** | SPI1_SCK，AF5 |
| LCD_SDA | **PB5** | SPI1_MOSI，AF5 |
| LCD_DC | **PB4** | 数据 / 命令 |
| LCD_CS | **PG14** | 片选 |
| LCD_RST | **PG15** | 复位 |
| LCD_PWR | **PG13** | 电源 / 背光使能 |

| LED | 引脚 |
| --- | --- |
| RED / GREEN / BLUE | PF3 / PF4 / PF5 |

## 编译 / Build

- Keil MDK：`MDK-ARM/STM32H723VGT6.uvprojx`
- 命令行：`UV4.exe -b MDK-ARM\STM32H723VGT6.uvprojx -j0 -o build.log`
- 当前状态：**0 Error / 0 Warning**

## 运行 / Expected output

串口：

```
Boring-TECH STM32H723VGT6 / SPI LCD demo
```

屏幕（自上而下）：

```
> Boring_TECH
> IPS LCD 1.47inch 320x172
> STM32H723VGT6
> 2025/4/15
> count:0        <- 每 500 ms 递增
```

同时 RGB LED 交替点亮。

- 白屏 / 花屏 → 先确认 `LCD_PWR` 与 `LCD_RST` 时序，再检查 SPI 时钟是否过高；
- 全部偏移 / 反色 → 修改 `lcd_init_dev()` 的型号与旋转参数（`LCD_1_47_INCH`、`LCD_ROTATE_90`）。

## 代码结构 / Files

| 文件 | 作用 |
| --- | --- |
| `Core/Src/main.c` | 版面宏（`LCD_TEXT_X / LCD_TEXT_Y0 / LCD_LINE_STEP / LCD_REFRESH_MS`）、`Lcd_ShowBanner()`、计数刷新循环 |
| `Core/Src/spi.c` | SPI1 初始化（PB3 / PB5，AF5） |
| `Components/Devices/SPI_LCD/lcd_core.c` | 画点、填充、字符与字符串绘制 |
| `Components/Devices/SPI_LCD/lcd_font.c` | ASCII 字库 |
| `Components/Devices/SPI_LCD/lcd_port.c/.h` | SPI + GPIO 底层接口（`lcd_io`） |

## 说明 / Notes

- 版面参数全部集中在文件头的宏里，调整行距或起点位置只要改 `LCD_TEXT_Y0` 与 `LCD_LINE_STEP`。
- `Lcd_ShowBanner()` 返回下一条可用的 y 坐标，计数行直接写在横幅下面，无需再写死坐标。
- `fputc()` 用寄存器直写 `USART1->TDR`，屏幕刷新期间串口打印不会拖慢显示。
