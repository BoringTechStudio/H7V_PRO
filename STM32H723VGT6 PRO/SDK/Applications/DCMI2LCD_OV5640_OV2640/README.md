# DCMI 摄像头转 LCD 显示 / DCMI camera to LCD demo

DCMI 采集摄像头（OV5640 / OV2640 / OV7725 / OV7670 自动识别）的 HQVGA 图像（240×160，RGB565），经 DMA 写入帧缓存，主循环再整屏刷到 1.47 英寸 IPS 屏，并在右侧显示实时帧率。

Captures HQVGA (240x160, RGB565) frames from an OV5640 / OV2640 / OV7725 / OV7670 camera through DCMI + DMA, then pushes each frame to the 1.47" IPS panel and shows the live FPS.

## 硬件 / Hardware

| 项目 | 说明 |
| --- | --- |
| MCU | STM32H723VGT6，SYSCLK 550 MHz / HCLK 275 MHz |
| 摄像头 | OV5640 / OV2640 / OV7725 / OV7670（I2C 自动探测 ID） |
| 分辨率 | **HQVGA 240×160**，RGB565，帧缓存 `240 × 160 × 2 = 76800` 字节，32 字节对齐 |
| 屏 | ST7789：**1.47" / 2.0" / 2.4"** 均由 `CAM_LCD_TYPE` 选择（2.0 与 2.4 寸分辨率相同，均 320×240）；当前 `LCD_ROTATE_0`（不旋转） |
| 显示 | 三种模式可选（`CAM_SCALE_MODE`）：**0=cover 铺满** / 1=fit 完整可见 / **2=1:1 不缩放（最清晰，默认）** |
| 串口 | USART1，PA9 / PA10，115200 8N1 |
| 库 | MicroLIB |

| 功能 | MCU 引脚 |
| --- | --- |
| DCMI_HSYNC / VSYNC | PA4 / PG9 |
| DCMI_PCLK / XCLK | PA6 / **PA8（TIM1_CH1 PWM 输出）** |
| DCMI_D0…D3 | PC6 / PC7 / PG10 / PG11 |
| DCMI_D4…D8 | PE4 / PB6 / PE5 / PE6 / PE3 |
| 摄像头 I2C（SCCB） | PB8 (SCL) / PB9 (SDA) |
| LCD SPI1 | PB3 (SCK) / PB5 (MOSI) |
| LCD DC / CS / RST / PWR | PB4 / PG14 / PG15 / PG13 |

## 编译 / Build

- Keil MDK：`MDK-ARM/STM32H723VGT6.uvprojx`
- 命令行：`UV4.exe -b MDK-ARM\STM32H723VGT6.uvprojx -j0 -o build.log`
- 当前状态：**0 Error / 0 Warning**

## 运行 / Expected output

串口：

```
Boring-TECH STM32H723VGT6 / DCMI camera demo
```

屏幕：**驱动不旋转**，摄像头画面等比放大**铺满整屏**，底部黑底显示 `xxFPS`（每秒刷新，窗口 `CAM_FPS_WINDOW_MS = 1000 ms`）。

屏是竖屏、摄像头是横屏（240×160），`CAM_ROTATE_90` 决定是否把画面软件转 90°：

| 屏 | `CAM_ROTATE_90 = 1`（默认，转 90°） | `CAM_ROTATE_90 = 0`（不转） |
| --- | --- | --- |
| 1.47" 172×320 | 1.33× 放大，可见 129/160 列（81% 宽） | 2.0× 放大，仅中间 86/240 列（36% 宽） |
| 2.0"/2.4" 240×320 | 1.50× 放大，可见 213/240 行（89% 高） | 2.0× 放大，仅中间 120/240 列（50% 宽） |

换屏 / 换方向 / 换缩放 / 换分辨率只需改这些宏：

```c
#define CAM_LCD_TYPE       LCD_1_47_INCH   /* 或 LCD_2_00_INCH / LCD_2_40_INCH */
#define CAM_LCD_ROTATE     LCD_ROTATE_0    /* 驱动不旋转，否则 1.47" 屏会有斜纹 */
#define CAM_ROTATE_90      1               /* 1 = 图像数据软件转 90° */
#define CAM_SCALE_MODE     2               /* 0=cover 铺满 / 1=fit 完整 / 2=1:1 最清晰 */
#define CAM_USE_QVGA       1               /* 0=HQVGA 240x160 / 1=QVGA 320x240 */
#define CAM_FRAME_IN_SRAM  1               /* 帧缓存放 AXI SRAM（QVGA 必须开） */
```

三种缩放模式（以 2.4" 240×320 + `CAM_ROTATE_90 = 1`，有效源 160×240 为例）：

| `CAM_SCALE_MODE` | 含义 | 放大倍率 | 画面大小 |
| --- | --- | --- | --- |
| 0 | cover：铺满整屏，裁掉多余 | 1.50× | 240×320 全屏 |
| 1 | fit：整幅可见，四周黑边 | 1.00× | 160×240 居中 |
| **2** | **1:1：不做任何缩放，逐像素直拷** | **1×（无插值）** | 160×240 居中 |

> 模式 2 是**清晰度最高**的选项：每个屏幕像素严格对应一个传感器像素，没有放大插值、没有重复行/列。配合 `CAM_USE_QVGA = 1`（QVGA 320×240 → 转 90° 后正好 240×320）就能在 2.0"/2.4" 屏上做到**满屏 + 零缩放**。
- 纯色 / 花屏 → 检查 DCMI 数据线顺序与 PCLK 极性；
- 无图像但 FPS 有变化 → 屏驱动或 `lcd_show_picture()` 的宽高参数不对；
- `FPS = 0` 且无图像 → 摄像头未识别成功（I2C 地址 / 排线方向），或 `HAL_TIM_PWM_Start()` 没有启动 XCLK。

## 代码结构 / Files

| 文件 | 作用 |
| --- | --- |
| `Core/Src/main.c` | 帧参数宏（`CAM_FRAME_WIDTH/HEIGHT`、`CAM_FRAMESIZE`、`CAM_FPS_WINDOW_MS`）、帧回调与显示循环 |
| `Core/Src/dcmi.c` / `dma.c` | DCMI 与 DMA（`sizeof(s_frame)/4` 个字）初始化 |
| `Core/Src/tim.c` | TIM1_CH1 PWM，为摄像头提供 XCLK |
| `Core/Src/i2c.c` | SCCB（I2C1）用于摄像头寄存器配置 |
| `Components/Devices/Camera/camera.c` | `Camera_Init_Device()`，自动识别 OV5640 / OV2640 / OV7725 / OV7670 |
| `Components/Devices/SPI_LCD/*` | LCD 驱动与字符显示 |

## 说明 / Notes

- `HAL_DCMI_FrameEventCallback()` 里用 `SCB_InvalidateDCache_by_Addr()` 让 D-Cache 失效：DCMI DMA 直接写内存，CPU 读之前必须丢弃缓存副本，否则会刷出旧的或错位的图像。
- 帧缓存 `s_frame` 加 `__attribute__((aligned(32)))`，满足 D-Cache 行对齐要求（32 字节）。
- 采集用 `DCMI_MODE_CONTINUOUS` + 循环 DMA：DCMI 持续往 `s_frame` 写，主循环每帧读一次同一块缓存，帧率最高；快速摇动镜头时可能出现轻微撕裂/斜纹，这是「单缓冲 + 无 TE 同步」的固有限制（彻底消除需要双缓冲或接 TE 引脚做同步）。
- **铺满屏幕的实现**（`Cam_SetupDisplay()` + `Cam_DrawFrame()`）：从 `lcd_desc.hw->width/height` 读当前面板与方向的实际分辨率，按 **cover** 取 `max(屏宽/帧宽, 屏高/帧高)` 的缩放，然后把超出部分居中裁切。采样表 `s_col_map / s_row_map` 启动时算好（带裁剪偏移），每行拼到 `s_line[]` 后 `lcd_write_bulk()` 一次发出，全程整数运算。
- **软件转 90°**（`CAM_ROTATE_90 = 1`）：不动 LCD 驱动（仍然是 `LCD_ROTATE_0`，所以没有斜纹），只把采样转成转置方式——一条目标行对应一列源数据（`rotated(u,v) = frame(v, CAM_FRAME_HEIGHT-1-u)`，即顺时针 90°）。有效源尺寸变成 160×240，竖屏只需 1.3~1.5× 缩放就能铺满，画面保留得更多。
- **帧缓存位置**（`CAM_FRAME_IN_SRAM`）：QVGA 一帧 320×240×2 = **153.6 KB**，DTCM 只有 128 KB，所以开启时用 `__attribute__((section("CAM_FRAME_SRAM")))` 把它放进 **AXI SRAM 0x24000000**，由项目里的分散加载文件 `MDK-ARM/cam_frame_sram.sct` 定位（uvprojx 已设为 `umfTarg=0` + `ScatterFile=.\cam_frame_sram.sct`）。编译后 map 里可以看到 `s_frame 0x24000000 153600`，DTCM 只占几 KB。AXI SRAM 默认是 Cacheable，帧中断里的 `SCB_InvalidateDCache_by_Addr()` 保证读到的永远是 DMA 新写入的数据。
- **缩放模式**（`CAM_SCALE_MODE`）：`Cam_SetupDisplay()` 里统一算出「画面尺寸 `s_img_w/h` + 屏上起点 `s_img_x/y` + 采样表」。cover = 裁切边填满；fit = 整幅可见；1:1 = 采样表为恒等映射（`s_col_map[i] == off_x + i`），逐像素直拷。
- **切换屏幕**：只要改两个宏——`CAM_LCD_TYPE`（`LCD_1_47_INCH` / `LCD_2_00_INCH` / `LCD_2_40_INCH`）和 `CAM_LCD_ROTATE`，布局会自动重算。2.0/2.4 寸在驱动里是同一套参数（320×240、MADCTL `0x00/0xC0/0x70/0xA0`、地址偏移全 0）。
- 绘制时 `lcd_set_address()` 只对整个屏开一次窗口，之后每行拼好 `s_line[320]` 再 `lcd_write_bulk()`，比逐点 `lcd_draw_point()` 快几十倍，也比 `lcd_show_picture()` 整帧 110 KB 一次性拷贝更省 RAM（不需要 320×172 的整帧缓存）。
- 如果更喜欢「不裁切、整幅可见」，把 `Cam_DrawFrameFill()` 里的 `DISP_SRC_X/DISP_SRC_Y` 换成拉伸公式（X、Y 各自独立缩放）即可，画面会被轻微横向拉伸。
- 帧率统计用「1 s 窗口内的帧数」，比相邻两帧时间差更稳定。
- 想提分辨率改 `CAM_FRAMESIZE`（如 `FRAMESIZE_QVGA`）时，必须同步修改 `CAM_FRAME_WIDTH / CAM_FRAME_HEIGHT`，两者要保持一致；放大系数 `DISP_VISIBLE_ROWS` 等宏会自动跟着变。
