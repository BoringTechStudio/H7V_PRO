# USB 自定义 HID 示例 / USB Custom HID demo

USB 自定义 HID 类示例。设备使用 PC 原生 HID 驱动枚举，配合 ST「USB HID Demonstrator」工具收发自定义 HID 报告。

USB Custom HID device demo, usable with the ST USB HID Demonstrator.

## 硬件 / Hardware

| 项目 | 说明 |
| --- | --- |
| MCU | STM32H750VBT6（H7V_PRO 板） |
| USB | USB OTG（Device 模式），DM **PA11** / DP **PA12** |
| 时钟晶振 | 25 MHz HSE |
| RGB LED | 红 **PC0** / 绿 **PC1** / 蓝 **PC2** |
| USB Class | Custom HID |

## 编译 / Build

- Keil MDK：`MDK-ARM/CustomHID_Standalone.uvprojx`  
- 命令行：`UV4.exe -b MDK-ARM\CustomHID_Standalone.uvprojx -j0 -o build.log`  
- 状态：已编译通过并生成 `CustomHID_Standalone.axf`

## 运行现象 / Expected

接入 PC 后可在 HID Demonstrator 中识别设备，选择 SET_REPORT / SET_FEATURE 方式收发报告。

## 代码结构 / Files

| 文件 | 作用 |
| --- | --- |
| `Core/Src/main.c` | 外设与 USB 设备初始化、主循环 |
| `Core/Src/usb_device.c` | USB 设备类初始化（`MX_USB_DEVICE_Init`） |
| `Core/Src/usbd_conf.c` | USB 低层驱动（PCD MSP、FIFO、回调） |
| `Core/Src/usbd_desc.c` | 设备 / 配置 / 字符串描述符 |
| `Middlewares/ST/STM32_USB_Device_Library` | USB Device 库 + 对应类驱动 |
| `MDK-ARM/CustomHID_Standalone.uvprojx` | Keil MDK 工程 |

## 说明 / Notes

- 报告描述符见 `usbd_customhid.c` / `usbd_desc.c`。

---
> 移植自 STM32H743I-EVAL 官方示例，已适配 H7V_PRO 板（STM32H750VBT6）。
