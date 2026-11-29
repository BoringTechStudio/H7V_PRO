# SPI Flash 读写例程 / SPI Flash read-write demo

基于 **SFUD**（Serial Flash Universal Driver）的 W25Q SPI NOR Flash 读写例程：自动识别芯片（SFDP + 内置芯片表），完成 **擦除 → 写入 → 回读 → 校验**，串口打印全过程，并用 RGB 指示灯给出结果。

A W25Q SPI NOR flash read/write demo built on **SFUD** (Serial Flash Universal Driver). The flash is auto-detected (SFDP first, built-in chip table as fallback), then an **erase → write → read → verify** pass runs with progress printed on the UART and the result shown on the RGB LED.

## 硬件 / Hardware

| 项目 | 说明 |
| --- | --- |
| MCU | **STM32H723VGT6**（PRO 板，H7V_PRO） |
| Flash | **W25Q128**，16 MB（128 Mbit）SPI NOR |
| 接口 | **SPI2**，主机模式，8 bit，Mode 0，12.5 MHz（PCLK1 100 MHz ÷ 8） |
| 片选 | **PB12**，软件控制（GPIO 推挽输出，空闲高电平） |
| 串口 | **USART1**，PA9（TX）/ PA10（RX），115200 8N1 |
| 指示灯 | 指示灯：串口输出（本板例程未驱动指示灯） |

### 引脚 / Pins

| 信号 | MCU 引脚 | 复用 |
| --- | --- | --- |
| SPI2_SCK | **PB13** | AF5 |
| SPI2_MISO | **PB15** | AF5 |
| SPI2_MOSI | **PB14** | AF5 |
| SPI2_CS | **PB12** | GPIO 输出（软件片选） |

> 与 PRO 板新增的 SPI Flash 硬件一致；完整板级定义见 [`../pinmap.md`](../pinmap.md)。

## 编译 / Build

- Keil MDK：`MDK-ARM/SPI_FLASH.uvprojx`
- 命令行：`UV4.exe -b MDK-ARM\SPI_FLASH.uvprojx -j0 -o build.log`
- 当前状态：**0 Error / 0 Warning**（Code ≈ 35 KB）

## 运行 / Expected output

上电后串口（115200 8N1）输出类似：

```
===== STM32 SPI Flash (W25Q) test =====
Pins: SCK PB13 / MISO PB15 / MOSI PB14 / CS PB12
[...SFUD 识别日志...]
Flash name       : W25Q_Flash
Capacity         : 16384 KB (16 MB)
Erase granularity: 4096 bytes
JEDEC ID         : EF 40 18
Erase OK  : addr 0x00000000 size 256
Write OK  : addr 0x00000000 size 256
[00000000] 00 01 02 03 ... FF
===== SPI Flash test PASS =====
```

结果同时通过串口打印。若识别不到 Flash（例如 SPI 接线错误、CS 未接），会打印 `SFUD init failed: no flash detected on SPI2!` 并点亮 **红灯**。

## 代码结构 / Files

| 文件 | 作用 |
| --- | --- |
| `Core/Src/main.c` | 时钟 / 缓存 / MPU 初始化，printf 重定向，`SPI_Flash_Test()` 测试流程 |
| `Core/Src/spi.c` / `Core/Inc/spi.h` | SPI2 初始化 + MSP（PB13/PB14/PB15 复用、PB12 片选） |
| `Components/sfud/src/sfud.c` / `sfud_sfdp.c` | SFUD 主库与 SFDP 解析 |
| `Components/sfud/port/sfud_port.c` | SFUD 的 SPI 移植层（HAL SPI 收发 + 片选时序） |
| `Components/sfud/inc/sfud_cfg.h` | SFUD 配置：设备索引、`SFUD_USING_SFDP`、调试开关 |

## 说明 / Notes

- **SFDP 优先**：`SFUD_USING_SFDP` 打开后，只要芯片支持 SFDP 就能自动识别容量与擦除粒度，无需手工加表；不支持 SFDP 的老片会回落到 `SFUD_USING_FLASH_INFO_TABLE`。
- **片选时序**：`sfud_port.c` 中 `SPI_FLASH_CS_LOW()` → `HAL_SPI_Transmit/Receive` → `SPI_FLASH_CS_HIGH()`，收发之间保持 CS 有效，符合 W25Q 的 8-bit 命令格式（0x03/0x02/0x20/0x06…）。
- **与 QSPI_FLASH 例程的区别**：`QSPI_FLASH` 走硬件 QSPI/OSPI 外设 + 内存映射；本例程走普通 SPI，占用引脚少（4 根），速度较低（12.5 MHz），代码更通用、便于移植。
- **修改 SPI 速度**：调 `Core/Src/spi.c` 里的 `hspi2.Init.BaudRatePrescaler`（`SPI_BAUDRATEPRESCALER_8` = 12.5 MHz，`_4` = 25 MHz，`_2` = 50 MHz）。
- **更换芯片**：把 `Components/sfud/inc/sfud_cfg.h` 的 `SFUD_W25_DEVICE_INDEX` 与设备表按需扩展即可支持多片 Flash。
