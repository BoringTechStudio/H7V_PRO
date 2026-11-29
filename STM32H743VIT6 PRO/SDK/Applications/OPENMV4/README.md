# OpenMV4 机器视觉固件 / OpenMV4 firmware

面向 **H7V_PRO** 板（STM32H743VIT6，LQFP100）的 **OpenMV4** 固件。烧写后即可用 OpenMV IDE 连接本板做机器视觉开发。

OpenMV4 firmware for the **H7V_PRO** board (STM32H743VIT6, LQFP100). Flash it and connect with OpenMV IDE.

## 与官方 OpenMV4 的差异 / Differences vs. official OpenMV4

本板硬件与官方 OpenMV4 有几处不同，因此固件由厂家重新编译，**官方原版 bin 不能直接使用**：

| 项目 | 官方 OpenMV4 | H7V_PRO 上的要求 |
| --- | --- | --- |
| 摄像头 | 官方模块 | 使用 **OV7725**，插入 DCMI 座时注意方向（勿插反，对准 1 脚） |
| 晶振 | — | 2022.5.1 之后出厂的板子为 **25 MHz**，必须烧 `25MHz_HSE` 版；更老的 12 MHz 板烧 `12MHz_HSE` 版 |

> 本目录的 `openmv.bin` 为随板资料包提供的版本，对应本板 **25 MHz** 晶振（即手册中的 `25MHz_HSE` 版）。若烧写后无法正常启动，请核对板上 XT1 晶振频率，必要时改用 `12MHz_HSE` 版。

## 文件 / Files

| 文件 | 说明 |
| --- | --- |
| `openmv.bin` | OpenMV4 固件，2,000,164 字节（约 1.91 MB），复位向量 `0x080030E1`，烧写地址 **`0x08000000`** |

## 烧录 / Flashing

1. 接好 **OV7725** 摄像头：走板上 DCMI 接口，引脚定义见 [`../../../pinmap.md`](../../../pinmap.md)，注意 1 脚方向。
2. 用 ST-LINK + STM32CubeProgrammer（或 Keil 的 Flash Download、OpenMV IDE 的 DFU 方式）把 `openmv.bin` 写到 **`0x08000000`**：

```
STM32_Programmer_CLI.exe -c port=SWD -w openmv.bin 0x08000000 -v -rst
```

3. 断电重启，打开 OpenMV IDE 连接开发板。

## 运行现象 / Expected

- USB 枚举为 OpenMV 设备，OpenMV IDE 能识别到摄像头并实时显示画面；
- 内置示例脚本（如 `helloworld.py`）可正常下载、运行。

## 说明 / Notes

- 固件约 **1.91 MB**，占满 H743 内部 2 MB Flash 的大部分；请确认板子主控确为 **STM32H743VIT6（2 MB）**。
- 想恢复普通 SDK 例程，直接烧写 `SDK/Examples` 下任一工程即可覆盖本固件（`0x08000000` 起始的原有内容会被替换）。
- 除上述硬件差异外，其余用法与官方 OpenMV4 完全一致（OpenMV IDE、Python 脚本、SD 卡存图等）。
- 更详细的图文步骤见随板资料：《OPENMV4操作手册》。
