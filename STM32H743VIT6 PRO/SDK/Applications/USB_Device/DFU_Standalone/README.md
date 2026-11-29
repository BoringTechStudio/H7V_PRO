# USB DFU（固件升级）示例 / USB DFU demo

USB 设备固件升级（DFU）示例。基于端点 0 控制传输实现 DFU 协议，划分 DFU 区（只读）与应用区（可读写 / 擦除），支持在 DFU 模式与应用模式间切换。

USB DFU (device firmware upgrade) demo using EP0 control transfers.

## 硬件 / Hardware

| 项目 | 说明 |
| --- | --- |
| MCU | STM32H743VIT6（H7V_PRO 板） |
| USB | USB OTG（Device 模式），DM **PA11** / DP **PA12** |
| 时钟晶振 | 25 MHz HSE |
| RGB LED | 红 **PC0** / 绿 **PC1** / 蓝 **PC2** |
| USB Class | DFU（Device Firmware Upgrade） |

## 编译 / Build

- Keil MDK：`MDK-ARM/DFU_Standalone.uvprojx`  
- 命令行：`UV4.exe -b MDK-ARM\DFU_Standalone.uvprojx -j0 -o build.log`  
- 状态：已编译通过并生成 `DFU_Standalone.axf`

## 运行现象 / Expected

接入 PC 后可用 STM32CubeProgrammer / DfuSe 识别为 DFU 设备并升级固件。

## 代码结构 / Files

| 文件 | 作用 |
| --- | --- |
| `Core/Src/main.c` | 外设与 USB 设备初始化、主循环 |
| `Core/Src/usb_device.c` | USB 设备类初始化（`MX_USB_DEVICE_Init`） |
| `Core/Src/usbd_conf.c` | USB 低层驱动（PCD MSP、FIFO、回调） |
| `Core/Src/usbd_desc.c` | 设备 / 配置 / 字符串描述符 |
| `Middlewares/ST/STM32_USB_Device_Library` | USB Device 库 + 对应类驱动 |
| `MDK-ARM/DFU_Standalone.uvprojx` | Keil MDK 工程 |

## 说明 / Notes

- 应用区起始地址由 `USBD_DFU_APP_DEFAULT_ADD` 定义。
- 烧录本工程后设备进入 DFU 模式等待上位机操作。

---
> 移植自 STM32H743I-EVAL 官方示例，已适配 H7V_PRO 板（STM32H743VIT6）。
