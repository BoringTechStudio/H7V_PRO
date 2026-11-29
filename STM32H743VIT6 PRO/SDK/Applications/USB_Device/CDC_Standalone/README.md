# USB CDC（虚拟串口）示例 / USB CDC demo

USB 设备通信类（CDC，虚拟串口）示例。设备枚举为主机上的 COM 口，使用三个端点（控制 + 批量 IN + 批量 OUT）实现双向数据收发。

USB CDC (virtual COM port) device demo.

## 硬件 / Hardware

| 项目 | 说明 |
| --- | --- |
| MCU | STM32H743VIT6（H7V_PRO 板） |
| USB | USB OTG（Device 模式），DM **PA11** / DP **PA12** |
| 时钟晶振 | 25 MHz HSE |
| RGB LED | 红 **PC0** / 绿 **PC1** / 蓝 **PC2** |
| USB Class | CDC（Communication Device Class） |

## 编译 / Build

- Keil MDK：`MDK-ARM/CDC_Standalone.uvprojx`  
- 命令行：`UV4.exe -b MDK-ARM\CDC_Standalone.uvprojx -j0 -o build.log`  
- 状态：已编译通过并生成 `CDC_Standalone.axf`

## 运行现象 / Expected

烧录后将 USB（PA11/PA12）接入 PC，设备管理器出现一个虚拟串口；用串口工具打开即可与设备收发数据。

## 代码结构 / Files

| 文件 | 作用 |
| --- | --- |
| `Core/Src/main.c` | 外设与 USB 设备初始化、主循环 |
| `Core/Src/usb_device.c` | USB 设备类初始化（`MX_USB_DEVICE_Init`） |
| `Core/Src/usbd_conf.c` | USB 低层驱动（PCD MSP、FIFO、回调） |
| `Core/Src/usbd_desc.c` | 设备 / 配置 / 字符串描述符 |
| `Middlewares/ST/STM32_USB_Device_Library` | USB Device 库 + 对应类驱动 |
| `MDK-ARM/CDC_Standalone.uvprojx` | Keil MDK 工程 |

## 说明 / Notes

- 轮询周期由 `CDC_POLLING_INTERVAL` 决定。
- 控制请求在 `CDC_Itf_Control()` 中处理。

---
> 移植自 STM32H743I-EVAL 官方示例，已适配 H7V_PRO 板（STM32H743VIT6）。
