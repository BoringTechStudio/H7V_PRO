# USB HID（人机接口）示例 / USB HID demo

USB 人机接口（HID）示例。设备枚举为 HID 鼠标，使用 PC 原生 HID 驱动，并支持远程唤醒（Remote Wakeup）。

USB HID device demo (enumerates as a HID mouse, supports remote wake-up).

## 硬件 / Hardware

| 项目 | 说明 |
| --- | --- |
| MCU | STM32H743VIT6（H7V_PRO 板） |
| USB | USB OTG（Device 模式），DM **PA11** / DP **PA12** |
| 时钟晶振 | 25 MHz HSE |
| RGB LED | 红 **PC0** / 绿 **PC1** / 蓝 **PC2** |
| USB Class | HID（Human Interface Device） |

## 编译 / Build

- Keil MDK：`MDK-ARM/HID_Standalone.uvprojx`  
- 命令行：`UV4.exe -b MDK-ARM\HID_Standalone.uvprojx -j0 -o build.log`  
- 状态：已编译通过并生成 `HID_Standalone.axf`

## 运行现象 / Expected

接入 PC 后在设备管理器可见 HID-compliant mouse（VID/PID = 0x0483 / 0x5710）。

## 代码结构 / Files

| 文件 | 作用 |
| --- | --- |
| `Core/Src/main.c` | 外设与 USB 设备初始化、主循环 |
| `Core/Src/usb_device.c` | USB 设备类初始化（`MX_USB_DEVICE_Init`） |
| `Core/Src/usbd_conf.c` | USB 低层驱动（PCD MSP、FIFO、回调） |
| `Core/Src/usbd_desc.c` | 设备 / 配置 / 字符串描述符 |
| `Middlewares/ST/STM32_USB_Device_Library` | USB Device 库 + 对应类驱动 |
| `MDK-ARM/HID_Standalone.uvprojx` | Keil MDK 工程 |

## 说明 / Notes

- 支持 USB 远程唤醒。
- 自定义行为可修改 `usbd_hid.c` 的报表发送逻辑。

---
> 移植自 STM32H743I-EVAL 官方示例，已适配 H7V_PRO 板（STM32H743VIT6）。
