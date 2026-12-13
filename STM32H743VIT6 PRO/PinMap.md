# STM32H743VIT6 板级引脚映射 / Board Pin Map（PinMap）

> 本文件定义 H7V_PRO 板级引脚与功能映射，供查阅与开发参考。
> This file defines the H7V_PRO board pin / function mapping for reference and development.

## RGB LED 三色灯 / RGB LED

| 功能 Function | 引脚 Pin | 说明 Description |
|------|------|------|
| RED 红 | **PC0** | 红色 LED / Red LED |
| GREEN 绿 | **PC1** | 绿色 LED / Green LED |
| BLUE 蓝 | **PC2** | 蓝色 LED / Blue LED |

## 按键 / Key

| 功能 Function | 引脚 Pin | 说明 Description |
|------|------|------|
| USER_KEY | **PC13** | 用户按键 / User key |

## 串口 USART1 / UART USART1

| 功能 Function | 引脚 Pin | 说明 Description |
|------|------|------|
| TX | **PA9** | USART1_TX，AF7 |
| RX | **PA10** | USART1_RX，AF7 |

## SPI LCD 屏 / SPI LCD

| 功能 Function | 引脚 Pin | 说明 Description |
|------|------|------|
| LCD_PWR | **PD3** | 电源 / Power（**高电平点亮** / active-high） |
| LCD_RST | **PD4** | 复位 / Reset |
| LCD_DC | **PB4** | 数据/命令 / Data / Command |
| LCD_SDA | **PB5** | 数据 / Data (MOSI) |
| LCD_SCL | **PB3** | 时钟 / Clock |
| LCD_CS | **PD7** | 片选 / Chip select |

## USB

| 功能 Function | 引脚 Pin | 说明 Description |
|------|------|------|
| DM | **PA11** | USB DM |
| DP | **PA12** | USB DP |

## QSPI Flash 闪存 / QSPI Flash

| 功能 Function | 引脚 Pin | 说明 Description |
|------|------|------|
| CLK | **PB2** | 时钟 / Clock |
| CS | **PB10** | 片选 / Chip select |
| D0 | **PD11** | 数据 0 / Data 0 |
| D1 | **PD12** | 数据 1 / Data 1 |
| D2 | **PE2** | 数据 2 / Data 2 |
| D3 | **PD13** | 数据 3 / Data 3 |
| 芯片 Chip | **W25Q64** | 8 MB / 64 Mbit SPI NOR Flash |

## SPI Flash 闪存 / SPI Flash

| 功能 Function | 引脚 Pin | 说明 Description |
|------|------|------|
| CLK | **PB13** | 时钟 / Clock |
| CS | **PB12** | 片选 / Chip select |
| MOSI | **PB14** | 主机输出 / Master out |
| MISO | **PB15** | 主机输入 / Master in |
| 芯片 Chip | **W25Q64** | 8 MB / 64 Mbit SPI NOR Flash |

## SD 卡 / SD Card

| 功能 Function | 引脚 Pin | 说明 Description |
|------|------|------|
| SDIO_CMD | **PD2** | 命令线 / Command |
| SDIO_CLK | **PC12** | 时钟 / Clock |
| SDIO_D0 | **PC8** | 数据 0 / Data 0 |
| SDIO_D1 | **PC9** | 数据 1 / Data 1 |
| SDIO_D2 | **PC10** | 数据 2 / Data 2 |
| SDIO_D3 | **PC11** | 数据 3 / Data 3 |
| CD | **PD15** | 卡检测（插入时为高电平）/ Card detect (high when inserted) |

## DCMI 摄像头 / DCMI Camera

| 功能 Function | 引脚 Pin | 说明 Description |
|------|------|------|
| DCMI_HSYNC | **PA4** | 行同步 / Horizontal sync |
| DCMI_VSYNC | **PB7** | 帧同步 / Vertical sync |
| DCMI_XCLK | **PA8** | 外部时钟（输出给摄像头）/ External clock (output to camera) |
| DCMI_PCLK | **PA6** | 像素时钟 / Pixel clock |
| DCMI_SCL | **PB8** | 摄像头 I2C 时钟（SCCB）/ Camera I2C clock (SCCB) |
| DCMI_SDA | **PB9** | 摄像头 I2C 数据（SCCB）/ Camera I2C data (SCCB) |
| DCMI_D0 | **PC6** | 数据 0 / Data 0 |
| DCMI_D1 | **PC7** | 数据 1 / Data 1 |
| DCMI_D2 | **PE0** | 数据 2 / Data 2 |
| DCMI_D3 | **PE1** | 数据 3 / Data 3 |
| DCMI_D4 | **PE4** | 数据 4 / Data 4 |
| DCMI_D5 | **PB6** | 数据 5 / Data 5 |
| DCMI_D6 | **PE5** | 数据 6 / Data 6 |
| DCMI_D7 | **PE6** | 数据 7 / Data 7 |
| DCMI_D8 | **PE3** | 数据 8 / Data 8 |
