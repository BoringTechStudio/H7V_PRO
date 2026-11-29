# SPI LCD 示例 / SPI LCD (ST7789) demo

通过 SPI6 驱动 1.47 寸 ST7789 IPS 屏（320 × 172），显示板卡信息与一个每秒递增的计数器。

Drives a 1.47" ST7789 IPS panel (320 × 172) over SPI6 and shows board information plus a 1 Hz counter.

## 硬件 / Hardware

| 项目 | 说明 |
| --- | --- |
| MCU | STM32H750VBT6 |
| 屏幕 | ST7789 / ST7789V，1.47 寸，320 × 172，RGB565 |
| 接口 | SPI6（单向 MOSI，速度见 `spi.c`） |
| 背光 | `LCD_PWR` 直接控制（低电平点亮，见 `lcd_io_desc.bl.invert`） |

| LCD 引脚 | MCU 引脚 | 说明 |
| --- | --- | --- |
| LCD_SCL | **PB3** | SPI 时钟 |
| LCD_SDA | **PB5** | SPI 数据 (MOSI) |
| LCD_CS | **PD7** | 片选 |
| LCD_DC | **PB4** | 数据 / 命令 |
| LCD_RST | **PD4** | 复位 |
| LCD_PWR | **PD3** | 电源 / 背光 |

## 支持的屏幕型号 / Supported panels

驱动按「型号 + 旋转方向」查表生成 ST7789 初始化参数（MADCTL、显存偏移、Gamma），下表为 BSP 中已内置的型号（控制器均为 ST7789 / ST7789V，RGB565，4 线 SPI 只需 MOSI）：

| `lcd_type` 枚举 | 尺寸 | 分辨率 (W × H) | 列 / 行偏移 | 说明 |
| --- | --- | --- | --- | --- |
| `LCD_0_96_INCH` | 0.96" | 160 × 80 | 26 / 1 | MADCTL 基值 `0x08`（RGB/BGR 对调） |
| `LCD_1_14_INCH` | 1.14" | 240 × 135 | 52 / 40 | 偏移随旋转方向互换 |
| `LCD_1_47_INCH` | 1.47" | 320 × 172 | 34 / 0 | **本示例默认型号** |
| `LCD_2_00_INCH` | 2.0" | 320 × 240 | 0 / 0 | 与 2.4" 共用 Gamma |
| `LCD_2_40_INCH` | 2.4" | 320 × 240 | 0 / 0 | — |

旋转方向（`lcd_rotate`）：

| 枚举值 | 角度 | 写入 `0x36` (MADCTL) | 实际绘图区 |
| --- | --- | --- | --- |
| `LCD_ROTATE_0` | 0° | `0x00` | 宽高互换（H × W） |
| `LCD_ROTATE_180` | 180° | `0xC0` | 宽高互换（H × W） |
| `LCD_ROTATE_90` | 90° | `0x70` | 保持原生（W × H） |
| `LCD_ROTATE_270` | 270° | `0xA0` | 保持原生（W × H） |

> 驱动默认 `rotate` 字段写的是 `LCD_ROTATE_270`，但 `lcd_init_dev()` 传入的旋转参数会覆盖它。示例传的是 `LCD_ROTATE_90`，所以 1.47" 屏实际显示为 320 × 172 横屏。

## 切换屏幕型号 / Switching panels

只改 `Core/Src/main.c` 里 `USER CODE BEGIN 2` 的一句初始化即可：

```c
lcd_init_dev(&lcd_desc, LCD_1_47_INCH, LCD_ROTATE_90);
/*                   ↑ 型号           ↑ 旋转方向 */
```

- 第 2 个参数换成上表任一 `lcd_type`，例如 `LCD_2_00_INCH`、`LCD_1_14_INCH`。
- 第 3 个参数控制方向：竖屏用 `LCD_ROTATE_0` / `LCD_ROTATE_180`，横屏用 `LCD_ROTATE_90` / `LCD_ROTATE_270`。

换屏后建议同步调整的内容：

| 位置 | 说明 |
| --- | --- |
| `kBannerLines[]`（`main.c`） | 横幅里写死了 `IPS LCD 1.47inch 320x172`，改成实际型号与分辨率 |
| `LCD_LINE_STEP` / `LCD_TEXT_X`（`main.c` `USER CODE BEGIN PD`） | 0.96" / 1.14" 等小屏行距、左边距可适当调小 |
| `line_buffer[320]`（`main.c`） | 行缓冲长度需 ≥ 屏幕长边像素，320 已覆盖上表全部型号 |
| SPI 速率（`Core/Src/spi.c`） | 若换屏后出现花屏 / 撕裂，可适当降低 SPI6 分频后再试 |

注意事项：

- `lcd_init_dev()` 每块屏只调一次：它会就地把 `lcd_hw` 描述符里的 `width/height` 改写为旋转后的值，重复初始化（尤其换旋转方向）会把宽高叠加错，需复位后重来。
- 型号或旋转选错的典型现象是画面整体偏移、边缘花屏或颜色反相，先核对 `lcd_cfg_address`（偏移）与 `lcd_cfg_order`（MADCTL）两张表。

### 新增其它型号 / Adding a new panel

| 步骤 | 文件 | 内容 |
| --- | --- | --- |
| 1 | `BSP/LCD_ST7789/lcd.h` | 在 `lcd_type` 枚举**末尾**追加新值（下标必须与描述符/参数表一致），并 `extern` 新的 `lcd_hw` |
| 2 | `BSP/LCD_ST7789/lcd_core.c` | 定义 `lcd_hw lcd_hw_xxx = { .name, .type, .rotate, .width, .height };` |
| 3 | `BSP/LCD_ST7789/lcd_core.c` | 把新描述符加入 `lcd_hw_desc[]` |
| 4 | `BSP/LCD_ST7789/lcd_core.c` | `lcd_cfg_order[][]` 追加一行 4 个 MADCTL 值（0° / 180° / 90° / 270°） |
| 5 | `BSP/LCD_ST7789/lcd_core.c` | `lcd_cfg_address[][4][]` 追加一行，每个旋转方向一份 `{x1,x2,y1,y2}` 显存偏移 |
| 6 | `BSP/LCD_ST7789/lcd_core.c` | `lcd_init_hw()` 的 `switch` 中补该型号的 `0xE0` / `0xE1` Gamma（无特殊要求可直接复用 2.0" 那组） |

## 编译 / Build

- Keil MDK：`MDK-ARM/SPI_LCD.uvprojx`
- 命令行：`UV4.exe -b MDK-ARM\SPI_LCD.uvprojx -j0 -o build.log`
- 当前状态：**0 Error / 0 Warning**

## 运行 / Expected

屏幕（旋转 90°，横屏）自上而下显示：

```
> Boring_TECH
> IPS LCD 1.47inch 320x172
> STM32H750VBT6
> 2024/4/1
> count:0        <- 每秒 +1
```

## 代码结构 / Files

| 文件 | 作用 |
| --- | --- |
| `Core/Src/main.c` | 屏幕对象初始化、横幅（`Lcd_ShowBanner()`）、计数器刷新 |
| `BSP/LCD_ST7789/lcd.h` | 公共 API：`lcd_init_dev / lcd_print / lcd_clear / lcd_fill / lcd_show_picture`，以及 `lcd_type` / `lcd_rotate` 枚举 |
| `BSP/LCD_ST7789/lcd_core.c` | ST7789 初始化序列、窗口、绘图原语；型号参数表 `lcd_hw_desc[]` / `lcd_cfg_order[][]` / `lcd_cfg_address[][4][]` |
| `BSP/LCD_ST7789/lcd_port.c` | SPI + GPIO 底层（`lcd_io` 描述符，含背光极性 `invert`） |
| `BSP/LCD_ST7789/lcd_font.c` | 字库 |

## 说明 / Notes

- 布局参数集中在 `main.c` 的 `USER CODE BEGIN PD`：`LCD_TEXT_X / LCD_TEXT_Y0 / LCD_LINE_STEP / LCD_REFRESH_MS`，改这里即可调整排版。
- 换屏 / 换方向见上文「切换屏幕型号」，只改 `lcd_init_dev()` 的第 2、3 个参数；型号分辨率与旋转的对应关系在 `lcd_core.c` 的三张参数表里。
- 背光约定：`gpio_io.invert = 0` + `lcd_io_bl(io, 0)`，即引脚拉低点亮（与 H743ZIT6 / G474 各板一致）。
- `lcd_print()` 走的是自定义 `vsnprintf` 风格格式化，支持 `%d / %u / %s / %c / %x`。
