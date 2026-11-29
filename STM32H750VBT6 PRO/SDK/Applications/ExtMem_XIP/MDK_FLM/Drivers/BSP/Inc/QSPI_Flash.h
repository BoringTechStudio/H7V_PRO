/*******************************************************************************
 * @file    QSPI_Flash.h
 * @brief   W25Q64JV QSPI Flash 驱动 (STM32H750 QUADSPI 接口)
 *
 * 说明:
 *   - 芯片为 Winbond W25Q64JV: 容量 8MB, 页大小 256 字节, 块大小 64KB.
 *   - 读  : 1-4-4 模式 (0xEB Fast Read Quad I/O)
 *   - 写  : 1-1-4 模式 (0x32 Quad Input Page Program)
 *   - 擦除: 支持 4KB 扇区 / 32KB 块 / 64KB 块 / 全片擦除
 *   - 引脚连接见本文件末尾的 QUADSPI 引脚配置宏.
 *******************************************************************************/

#ifndef QSPI_FLASH_H
#define QSPI_FLASH_H

#include "stm32h7xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ------------------------------ 返回值 / 错误码 ----------------------------- */

#define QSPI_Flash_OK                   0U    /* 操作成功 */
#define W25Qxx_ERROR_INIT               1U    /* 初始化错误 */
#define W25Qxx_ERROR_WriteEnable        2U    /* 写使能错误 */
#define W25Qxx_ERROR_AUTOPOLLING        3U    /* 自动轮询等待超时 */
#define W25Qxx_ERROR_Erase              4U    /* 擦除错误 */
#define W25Qxx_ERROR_TRANSMIT           5U    /* 发送/接收错误 */
#define W25Qxx_ERROR_MemoryMapped       6U    /* 内存映射模式错误 */

/* ------------------------------ W25Q64 指令集 ------------------------------- */

#define QSPI_FLASH_EnableReset          0x66U  /* 使能复位 */
#define QSPI_FLASH_ResetDevice          0x99U  /* 复位器件 */
#define QSPI_FLASH_JedecID              0x9FU  /* 读取 JEDEC ID */
#define QSPI_FLASH_WriteEnable          0x06U  /* 写使能 */

#define QSPI_FLASH_SectorErase          0x20U  /* 扇区擦除 (4KB, 参考时间 45ms) */
#define QSPI_FLASH_BlockErase_32K       0x52U  /* 块擦除   (32KB, 参考时间 120ms) */
#define QSPI_FLASH_BlockErase_64K       0xD8U  /* 块擦除   (64KB, 参考时间 150ms) */
#define QSPI_FLASH_BlockErase_ChipErase 0xC7U  /* 全片擦除 (8MB, 参考时间 20s) */

#define QSPI_FLASH_QuadInputPageProgram 0x32U  /* 页编程 1-1-4 (参考时间 0.4ms) */
#define QSPI_FLASH_FastReadQuad_IO      0xEBU  /* 快速读 1-4-4 */

#define QSPI_FLASH_ReadStatus_REG1      0x05U  /* 读状态寄存器 1 */
#define QSPI_FLASH_REG1_BUSY            0x01U  /* BUSY: 正在编程/擦除/写状态 */
#define QSPI_FLASH_REG1_WEL             0x02U  /* WEL : 写使能锁存 */

/* ------------------------------ W25Q64 参数 --------------------------------- */

#define QSPI_FLASH_PageSize             256U        /* 页大小: 256 字节 */
#define QSPI_FLASH_FlashSize            0x800000U   /* 芯片容量: 8MB */
#define QSPI_FLASH_ID                   0xEF4017U   /* W25Q64JV JEDEC ID */
#define QSPI_ChipErase_TIMEOUT_MAX      100000U     /* 全片擦除轮询超时 (最大 100s) */
#define QSPI_Mem_Addr                   0x90000000U /* QSPI 内存映射基地址 */

/* ------------------------------ QUADSPI 引脚配置 ---------------------------- */
/* 引脚连接: PB2-CLK, PB10-NCS, PD11-IO0, PD12-IO1, PE2-IO2, PD13-IO3 */

#define QUADSPI_CLK_PIN                 GPIO_PIN_2
#define QUADSPI_CLK_PORT                GPIOB
#define QUADSPI_CLK_AF                  GPIO_AF9_QUADSPI
#define GPIO_QUADSPI_CLK_ENABLE         __HAL_RCC_GPIOB_CLK_ENABLE()

#define QUADSPI_BK1_NCS_PIN             GPIO_PIN_10
#define QUADSPI_BK1_NCS_PORT            GPIOB
#define QUADSPI_BK1_NCS_AF              GPIO_AF9_QUADSPI
#define GPIO_QUADSPI_BK1_NCS_ENABLE     __HAL_RCC_GPIOB_CLK_ENABLE()

#define QUADSPI_BK1_IO0_PIN             GPIO_PIN_11
#define QUADSPI_BK1_IO0_PORT            GPIOD
#define QUADSPI_BK1_IO0_AF              GPIO_AF9_QUADSPI
#define GPIO_QUADSPI_BK1_IO0_ENABLE     __HAL_RCC_GPIOD_CLK_ENABLE()

#define QUADSPI_BK1_IO1_PIN             GPIO_PIN_12
#define QUADSPI_BK1_IO1_PORT            GPIOD
#define QUADSPI_BK1_IO1_AF              GPIO_AF9_QUADSPI
#define GPIO_QUADSPI_BK1_IO1_ENABLE     __HAL_RCC_GPIOD_CLK_ENABLE()

#define QUADSPI_BK1_IO2_PIN             GPIO_PIN_2
#define QUADSPI_BK1_IO2_PORT            GPIOE
#define QUADSPI_BK1_IO2_AF              GPIO_AF9_QUADSPI
#define GPIO_QUADSPI_BK1_IO2_ENABLE     __HAL_RCC_GPIOE_CLK_ENABLE()

#define QUADSPI_BK1_IO3_PIN             GPIO_PIN_13
#define QUADSPI_BK1_IO3_PORT            GPIOD
#define QUADSPI_BK1_IO3_AF              GPIO_AF9_QUADSPI
#define GPIO_QUADSPI_BK1_IO3_ENABLE     __HAL_RCC_GPIOD_CLK_ENABLE()

/* ------------------------------ 函数声明 ------------------------------------ */

uint8_t  QSPI_Flash_Init(void);                                       /* 初始化 QSPI 外设 */
uint8_t  QSPI_Flash_Reset(void);                                      /* 复位 W25Q64 */
uint32_t QSPI_Flash_ReadID(void);                                     /* 读取器件 JEDEC ID */
uint8_t  QSPI_Flash_MemoryMappedMode(void);                           /* 进入内存映射模式 */

uint8_t  QSPI_Flash_SectorErase(uint32_t SectorAddress);              /* 扇区擦除 (4KB) */
uint8_t  QSPI_Flash_BlockErase_32K(uint32_t SectorAddress);           /* 块擦除 (32KB) */
uint8_t  QSPI_Flash_BlockErase_64K(uint32_t SectorAddress);           /* 块擦除 (64KB) */
uint8_t  QSPI_Flash_ChipErase(void);                                  /* 全片擦除 */

uint8_t  QSPI_Flash_WritePage(uint8_t *pBuffer, uint32_t WriteAddr,
                              uint16_t NumByteToWrite);               /* 单页写入 (最多 256 字节) */
uint8_t  QSPI_Flash_WriteBuffer(uint8_t *pData, uint32_t WriteAddr,
                                uint32_t Size);                       /* 写入数据 (长度不超过芯片容量) */
uint8_t  QSPI_Flash_ReadBuffer(uint8_t *pBuffer, uint32_t ReadAddr,
                               uint32_t NumByteToRead);               /* 读取数据 (长度不超过芯片容量) */

#ifdef __cplusplus
}
#endif

#endif /* QSPI_FLASH_H */
