# USB HID + LPM（链路电源管理）示例 / USB HID with LPM demo

带链路电源管理（LPM）的 USB HID 示例。在 HID 基础上支持 USB 挂起（L2）与微秒级快速唤醒，用于降低系统功耗。

USB HID demo with Link Power Management (LPM) for lower power and fast wake-up.

## 硬件 / Hardware

| 项目 | 说明 |
| --- | --- |
| MCU | STM32H750VBT6（H7V_PRO 板） |
| USB | USB OTG（Device 模式），DM **PA11** / DP **PA12** |
| 时钟晶振 | 25 MHz HSE |
| RGB LED | 红 **PC0** / 绿 **PC1** / 蓝 **PC2** |
| USB Class | HID + LPM |

## 编译 / Build

- Keil MDK：`MDK-ARM/HID_LPM_Standalone.uvprojx`  
- 命令行：`UV4.exe -b MDK-ARM\HID_LPM_Standalone.uvprojx -j0 -o build.log`  
- 状态：已编译通过并生成 `HID_LPM_Standalone.axf`

## 运行现象 / Expected

接入 PC 后枚举为 HID 设备；主机进入 LPM / L2 后可快速唤醒。

## 代码结构 / Files

| 文件 | 作用 |
| --- | --- |
| `Core/Src/main.c` | 外设与 USB 设备初始化、主循环 |
| `Core/Src/usb_device.c` | USB 设备类初始化（`MX_USB_DEVICE_Init`） |
| `Core/Src/usbd_conf.c` | USB 低层驱动（PCD MSP、FIFO、回调） |
| `Core/Src/usbd_desc.c` | 设备 / 配置 / 字符串描述符 |
| `Middlewares/ST/STM32_USB_Device_Library` | USB Device 库 + 对应类驱动 |
| `MDK-ARM/HID_LPM_Standalone.uvprojx` | Keil MDK 工程 |

## 说明 / Notes

- 需在 USB 库中启用 LPM（`USB_DEVICE_LPM_SUPPORT`）。
- 唤醒时间可达微秒级。

---
> 移植自 STM32H743I-EVAL 官方示例，已适配 H7V_PRO 板（STM32H750VBT6）。
