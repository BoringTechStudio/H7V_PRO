# DCMI 摄像头取图显示（OV7725）/ DCMI camera to LCD demo (OV7725)

通过 DCMI + DMA 采集摄像头图像，按屏的实际尺寸等比缩放后居中显示在 SPI 接口的 ST7789 屏上，并在底部显示帧率。**PRO 板标配 OV7725 摄像头**，逐行扫描、QVGA 320×240 RGB565 输出；工程内同时保留 OV2640 / OV7670 / OV5640 驱动作为兼容回退。

Captures frames from a camera through DCMI + DMA, scales them to fit the SPI ST7789 panel and shows an FPS read-out at the bottom. The **PRO board ships with an OV7725 sensor** (progressive scan, QVGA 320×240 RGB565). OV2640 / OV7670 / OV5640 drivers are kept as fallbacks.

## 硬件 / Hardware

| 项目 | 说明 |
| --- | --- |
| MCU | STM32H750VBT6（PRO 板，H7V_PRO） |
| 摄像头 | **OV7725**（SCCB 配置，**QVGA 320×240** RGB565，`CAM_USE_QVGA` 可切回 HQVGA 240×160） |
| 屏幕 | ST7789：**1.47" / 2.0" / 2.4"** 由 `CAM_LCD_TYPE` 选择（2.0 与 2.4 寸同为 320×240），当前 `LCD_ROTATE_0`（不旋转） |
| 显示方式 | 三种模式可选：`CAM_SCALE_MODE` 0=cover 铺满 / 1=fit 完整 / **2=1:1 不缩放（最清晰，默认）** |
| XCLK | TIM1_CH1 PWM 输出（PA8），**12 MHz**（`Prescaler=2-1`、`Period=10-1` @ TIM1=240 MHz，与原厂例程的 MCO = HSI48/4 一致） |
| LCD SPI | **SPI1，60 MBit/s**（`BaudRatePrescaler=2`，PB3/PB5 引脚 `VERY_HIGH`）；一帧 110 KB ≈ 15 ms → 屏刷新 ≈ 68 fps（贴近 ST7789 的 62.5 MHz 上限，排线长时可能花屏，可退回 30 Mbit/s） |
| 刷屏方式 | 每行 `lcd_write_bulk_dma()`（SPI1_TX = **DMA1_Stream1**）；行缓冲 `s_line[]` 放在 AXI SRAM 段 `CAM_LINE_SRAM`（DMA 访问不到 DTCM），每次启动 DMA 前 `SCB_CleanDCache_by_Addr()` 刷 cache |
| DCMI | `VSPolarity = HIGH`，DMA **FIFO 使能 + FULL 阈值 + single burst**（原厂设置，避免 QVGA 下溢出） |
| 串口 | USART1，PA9 / PA10，115200 8N1 |

> 摄像头识别顺序：**OV7725 → OV2640 → OV7670 → OV5640**（见 `BSP/Camera/camera.c` 的 `Camera_Init_Device()`）。插上 PRO 板标配的 OV7725 时会直接命中第一个分支。

### 摄像头 / DCMI 引脚

| 信号 | MCU | 信号 | MCU |
| --- | --- | --- | --- |
| DCMI_HSYNC | **PA4** | DCMI_PCLK | **PA6** |
| DCMI_VSYNC | **PB7** | DCMI_XCLK | **PA8**（TIM1_CH1） |
| DCMI_D0 / D1 | **PC6 / PC7** | DCMI_D2 / D3 | **PE0 / PE1** |
| DCMI_D4 | **PE4** | DCMI_D5 | **PB6** |
| DCMI_D6 / D7 | **PE5 / PE6** | DCMI_D8 | **PE3** |
| SCCB_SCL | **PB8**（I2C1） | SCCB_SDA | **PB9**（I2C1） |

### LCD 引脚（SPI1）

| LCD_SCL | LCD_SDA | LCD_DC | LCD_CS | LCD_RST | LCD_PWR |
| --- | --- | --- | --- | --- | --- |
| **PB3** | **PB5** | **PB4** | **PD7** | **PD4** | **PD3** |

## 编译 / Build

- Keil MDK：`MDK-ARM/DCMI2LCD_OV7725.uvprojx`
- 命令行：`UV4.exe -b MDK-ARM\DCMI2LCD_OV7725.uvprojx -j0 -o build.log`
- 当前状态：**0 Error / 0 Warning**

## 运行 / Expected

上电后屏幕持续显示摄像头画面：**驱动不旋转**，画面等比放大**铺满整屏**，底部黑底白字显示 `<摄像头帧率>/<刷屏帧率>FPS`。

> **状态栏不与图像重叠**：`CAM_STATUS_H`（默认 16 行）从画面高度里让出来，图像只画到 `height-16`；状态栏底色只刷一次，文字仅在数值变化时（约 1 次/秒）用定宽格式 `%3lu/%3luFPS` 覆盖，所以不会闪屏、也不需要每帧擦除。

> 例：`75/17FPS` = 摄像头出 75 帧/秒，但屏上实际只刷新 17 次/秒——瓶颈是 SPI：一屏 172x320x2 = 110 KB，15 Mbit/s 要 59 ms（17 fps）、30 Mbit/s 要 29 ms（34 fps）。当前用 60 Mbit/s（`BaudRatePrescaler=2`，≈68 fps）；若出现花屏/错位，退到 30 Mbit/s（`BaudRatePrescaler=4`，≈34 fps）即稳定。

`CAM_ROTATE_90` 控制是否把图像数据软件转 90°（驱动仍为 `LCD_ROTATE_0`，不会引入斜纹），`CAM_SCALE_MODE` 控制缩放：

| `CAM_SCALE_MODE` | 含义 | 2.4" 240×320 + `CAM_ROTATE_90=1` 时 |
| --- | --- | --- |
| 0 | cover：铺满，裁掉多余 | 1.50×，全屏 |
| 1 | fit：整幅可见 | 1.00×，160×240 居中 |
| **2** | **1:1：无缩放，最清晰** | 1×，160×240 居中（无插值） |

## 代码结构 / Files

| 文件 | 作用 |
| --- | --- |
| `Core/Src/main.c` | 外设初始化、LCD 初始化、摄像头初始化、DCMI 连续模式 DMA 启动、刷屏主循环 |
| `Core/Src/dcmi.c` / `dma.c` / `tim.c` / `i2c.c` / `spi.c` | CubeMX 外设配置 |
| `BSP/Camera/camera.c` | 统一摄像头接口（识别、寄存器读写、帧率统计） |
| `BSP/Camera/ov7725.c` | **OV7725 初始化序列**（`ov7725_regs.c` 为寄存器表） |
| `BSP/Camera/ov2640.c` / `ov7670.c` / `ov5640.c` | 兼容传感器驱动（回退用） |
| `BSP/LCD_ST7789/*` | ST7789 驱动（`lcd_show_picture()` 直接刷 RGB565 图像） |

## 说明 / Notes

- **OV7725 输出格式**：初始化序列已把传感器配置为 **QVGA RGB565**，与 DCMI 的 RGB565 数据宽度匹配，无需在软件里做 YUV 转换。
- **识别失败怎么办**：若画面全黑，先在串口确认 `Camera_read_id()` 是否读到 `manuf_id = 0x7FA2`、`device_id ≈ 0x7721`；读不到就查 SCCB（PB8/PB9）与 XCLK（PA8）是否有波形。
- 帧缓存 `s_frame[240][160]`（RGB565）按 **32 字节对齐**，DCMI 帧中断里做 `SCB_InvalidateDCache_by_Addr()`，因此开了 D-Cache 也不会花屏。
- 采集用 `DCMI_MODE_CONTINUOUS` + 循环 DMA：DCMI 持续往 `s_frame` 写，主循环每帧读一次同一块缓存，帧率最高；快速摇动镜头时可能出现轻微撕裂/斜纹，这是「单缓冲 + 无 TE 同步」的固有限制（彻底消除需要双缓冲或接 TE 引脚做同步）。
- **帧缓存位置**：QVGA 一帧 153.6 KB，DTCM 只有 128 KB → `CAM_FRAME_IN_SRAM = 1` 时用 `__attribute__((section("CAM_FRAME_SRAM")))` 把它放到 **AXI SRAM 0x24000000**，由 `MDK-ARM/cam_frame_sram.sct`（uvprojx 中 `umfTarg=0` + `ScatterFile`）定位。
- **切换屏幕**：改 `CAM_LCD_TYPE`（`LCD_1_47_INCH` / `LCD_2_00_INCH` / `LCD_2_40_INCH`）、`CAM_LCD_ROTATE`、`CAM_ROTATE_90`、`CAM_SCALE_MODE` 四个宏即可，布局自动重算。
- 分辨率由 `CAM_FRAME_WIDTH / CAM_FRAME_HEIGHT / CAM_FRAMESIZE` 统一控制；改大时注意 DTCM 128 KB 的限制（QVGA 就要 150 KB，放不下，需要把缓存搬到 AXI SRAM）。
- 帧率统计窗口固定 1000 ms（`CAM_FPS_WINDOW_MS`），主循环只在 `s_frame_ready` 置位时刷一次屏。
