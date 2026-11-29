# SD 卡 + FatFs 示例 / SD card + FatFs demo

SDMMC1（4 线）挂载 SD 卡上的 FAT 文件系统，打印卡信息与剩余空间，并做一次「写入 → 读取 → 校验」的文件测试。

Mounts the FAT volume on an SD card through SDMMC1 (4-bit), prints card/free-space information and runs a file write/read/verify test.

## 硬件 / Hardware

| 项目 | 说明 |
| --- | --- |
| MCU | STM32H750VBT6（SDMMC1，IDMA 传输） |
| 文件系统 | FatFs R0.12c（`_MAX_SS = 512`，读写 + `f_mkfs` 可用） |
| 串口 | USART1，PA9 / PA10，115200 8N1 |

| SD 引脚 | MCU 引脚 |
| --- | --- |
| SDIO_CLK | **PC12** |
| SDIO_CMD | **PD2** |
| SDIO_D0 | **PC8** |
| SDIO_D1 | **PC9** |
| SDIO_D2 | **PC10** |
| SDIO_D3 | **PC11** |
| CD（卡检测，可选） | **PD15**（插入为高电平） |

## 编译 / Build

- Keil MDK：`MDK-ARM/STM32H750VBT6.uvprojx`
- 命令行：`UV4.exe -b MDK-ARM\STM32H750VBT6.uvprojx -j0 -o build.log`
- 当前状态：**0 Error / 0 Warning**

## 运行 / Expected output

插入 FAT32 格式化的 SD 卡（≤32 GB），复位后：

```
---- FatFs / SD card ----
f_mount          : OK (0:/)
Free space       : 15189 MB

---- SD card information ----
Card type        : SDHC/SDXC
Card version     : 2
Manufacturer ID  : 3
RCA              : 37311
Class            : 0
Block count      : 31116288
Block size       : 512
Log block count  : 31116288
Log block size   : 512
Capacity         : 15189 MB

---- FatFs file test ----
f_write          : 14 bytes -> sdtest.txt
f_read           : 14 bytes
Content          : "SD CARD TEST"
Verify           : PASS
```

卡根目录会生成 `sdtest.txt`，内容为 `SD CARD TEST`。

## 代码结构 / Files

| 文件 | 作用 |
| --- | --- |
| `Core/Src/main.c` | `SD_MountVolume()` / `SD_PrintCardInfo()` / `SD_FileTest()` 三块演示逻辑 |
| `Core/Src/sdmmc.c` | SDMMC1 句柄配置（4-bit、ClockDiv = 10） |
| `FATFS/Target/sd_diskio.c` | diskio 实现；读写在 DMA 前后做 D-Cache 维护 |
| `FATFS/Target/bsp_driver_sd.c` | `BSP_SD_Init / ReadBlocks / WriteBlocks / GetCardState` |
| `FATFS/App/fatfs.c` | `MX_FATFS_Init()` 挂接驱动、`get_fattime()` 返回固定时间 |

## 说明 / Notes

- **卡信息必须在 `f_mount()` 之后读取**：`MX_SDMMC1_SD_Init()` 只填句柄参数，真正发 CMD0/CMD8/ACMD41 的 `HAL_SD_Init()` 在 `BSP_SD_Init()`（即挂载时）里执行。
- H7 的 SDMMC 使用 IDMA，与 D-Cache 不一致：写前 `SCB_CleanDCache()`，读前/读后 `SCB_CleanInvalidateDCache()`（FatFs 缓冲区不保证 32 字节对齐，所以用整 cache 操作）。
- 本 demo 不开 RTC，`get_fattime()` 返回固定日期（文件时间不会是 1980-01-01）。
- 若卡未格式化，可调用 `f_mkfs("0:/", 0, 0)` 格式化（会清空数据，示例中未启用）。
