# MDK_FLM — Keil QSPI Flash 下载算法 / Flash loader

让 Keil 直接把程序下载进板载 **QSPI NOR Flash**（`0x90000000`），不用再手工烧外部 Flash。

## 生成的算法

| 项目 | 值 |
| --- | --- |
| 算法名（Keil 里显示） | `H7_W25Q64_H743VIT6` |
| 目标器件 | STM32H743VIT6 |
| 起始地址 | `0x90000000` |
| 容量 | 8 MB（W25Q64 几何），扇区 64 KB，编程页 256 B |
| 工程文件 | `MDK-ARM/STM32H743VIT6-FLM.uvprojx`（ARMCC v5，分散加载 `MDK-ARM/Target.lin`） |
| 输出 | `H7_W25Q64_H743VIT6.FLM`（编译后由 After-Build 自动从 `Objects` 复制到本目录） |

引脚（所有板一致）：CLK PB2 / NCS PB10 / IO0 PD11 / IO1 PD12 / IO2 PE2 / IO3 PD13（AF9）

## 文件

| 文件 | 说明 |
| --- | --- |
| `Flash/FlashDev.c` | FLM 设备描述：名字、起始地址、容量、扇区表 |
| `Flash/FlashPrg.c` | 编程入口：`Init/UnInit/EraseSector/ProgramPage/Verify` |
| `Flash/FlashOS.h` | Keil FLM 接口定义 |
| `Drivers/BSP/Src/QSPI_Flash.c` | W25Qxx 驱动（0xEB 四线读 / 0x32 页编程 / 0x20、0xD8 擦除） |
| `Drivers/BSP/Src/SystemConfig.c` | 时钟 / 引脚初始化 |

## 编译

Keil 打开 `MDK-ARM/STM32H743VIT6-FLM.uvprojx` 直接 Build（F7），生成 `H7_W25Q64_H743VIT6.FLM`。
命令行：`UV4.exe -b MDK-ARM\STM32H743VIT6-FLM.uvprojx -j0 -o build.log` —— 已实测 **0 Error / 0 Warning**。

## 使用方法

1. 把 `H7_W25Q64_H743VIT6.FLM` 复制到 Keil 安装目录 `C:\Keil_v5\ARM\Flash\`（或任意位置）
2. 打开要下载到外部 Flash 的工程 → Options for Target → **Debug → Settings → Flash Download → Add…** → 选中该算法
3. 该工程的目标代码必须链接到 `0x90000000`（见同级目录 `..\ExtMem_CodeExecution` 里的两个应用）
4. 下载后配合 `ExtMem_Boot`（放在内部 Flash）即可跳转执行

## 换成 16 MB 的 W25Q128

若板上贴的是 W25Q128（16 MB），改这 3 处后重新编译：

1. `Flash/FlashDev.c`：`8 * 1024 * 1024` → `16 * 1024 * 1024`
2. `Drivers/BSP/Inc/QSPI_Flash.h`：`QSPI_FLASH_FlashSize` `0x800000` → `0x1000000`，
   `QSPI_FLASH_ID` `0xEF4017` → `0xEF4018`
3. 建议同时把 `FlashDev.c` 里的算法名改成 `H7_W25Q128_...` 以便区分
