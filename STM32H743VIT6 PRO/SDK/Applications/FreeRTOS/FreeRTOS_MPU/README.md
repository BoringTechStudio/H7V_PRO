# FreeRTOS MPU（内存保护）示例 / FreeRTOS MPU demo

演示 FreeRTOS 的 MPU（内存保护单元）功能。用 `xTaskCreate()` 创建特权任务 `MainTask`，用 `xTaskCreateRestricted()` 创建两个受限用户任务 `Task1` / `Task2`；Task1 仅做一次非法写、Task2 周期性非法写，触发 MemManage 异常，`MainTask` 捕获后打印任务名、故障次数与故障地址并删除故障任务，实现故障恢复。

Demonstrates FreeRTOS MPU: a privileged task plus two restricted user tasks that trigger MemManage faults; the privileged task reports and recovers.

## 硬件 / Hardware

| 项目 | 说明 |
| --- | --- |
| MCU | STM32H743VIT6（H7V_PRO 板） |
| RTOS | FreeRTOS + CMSIS-RTOS v2 |
| 系统时钟 | 400 MHz（见 `main.c` 中 `SystemClock_Config()`） |
| RGB LED | 红 **PC0**(LED3) / 绿 **PC1**(LED1) / 蓝 **PC2**(LED4)，由 `BSP_LED_*` 控制 |
| 用户按键 | **PC13**（EXTI13，`BUTTON_TAMPER` / `USER_KEY` 别名） |
| 串口 | USART1，**PA9 / PA10**，115200 8N1（故障信息输出） |

## 编译 / Build

- Keil MDK：`MDK-ARM/FreeRTOS_MPU.uvprojx`  
- 命令行：`UV4.exe -b MDK-ARM\FreeRTOS_MPU.uvprojx -j0 -o build.log`  
- 状态：已编译通过并生成 `FreeRTOS_MPU.axf`

## 运行现象 / Expected

启动后串口打印 `FreeRTOS MPU Application`；用户任务触发 MemManage 故障时打印任务名、故障次数、故障地址等信息，LED 指示任务运行 / 故障状态。

## 代码结构 / Files

| 文件 | 作用 |
| --- | --- |
| `Core/Src/main.c` | HAL / BSP 初始化、RTOS 对象创建、线程函数 |
| `Core/Src/stm32h7xx_hal_msp.c` | 外设 MSP（GPIO / 时钟）配置 |
| `Core/Src/stm32h7xx_it.c` | 内核与 FreeRTOS 中断入口 |
| `Middlewares/Third_Party/FreeRTOS` | FreeRTOS 内核 + CMSIS-RTOS v2 适配（`cmsis_os2.c`） |
| `Drivers/BSP/STM32H7xx_H7V_NANO` | 板级 BSP（LED / 按键 / 串口） |
| `MDK-ARM/FreeRTOS_MPU.uvprojx` | Keil MDK 工程 |

## 说明 / Notes

- 需使用 MPU 版端口（`portable/GCC/ARM_CM4_MPU` 等）+ `mpu_wrappers.c`。
- 使用自定义分散加载文件划分特权 / 非特权代码与数据。
- 本工程是唯一带 USART1 调试输出的 FreeRTOS 例程。

---
> 移植自 STM32H743I-EVAL 官方示例，已适配 H7V_PRO 板（STM32H743VIT6）。
