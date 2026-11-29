/*******************************************************************************
 * @file    FlashPrg.c
 * @brief   Keil 下载算法 (FLM) - 擦除/编程/校验函数
 *
 * 目标器件  : STM32H750VBT6
 * 外部 Flash : Winbond W25Q64JV (8MB), QSPI 接口
 *
 * 说明:
 *   - 本文件实现 MDK FlashOS 编程接口, 加载器按固定流程调用:
 *       Init -> (BlankCheck -> EraseSector / EraseChip) -> ProgramPage
 *            -> Verify -> UnInit
 *   - 设备地址为 QSPI 内存映射基地址 0x90000000,
 *     所有 Flash 内部操作地址需先减去该偏移.
 *******************************************************************************/

#include "FlashOS.h"       /* FlashOS 编程接口定义 */
#include "SystemConfig.h"  /* 系统时钟配置 */
#include "QSPI_Flash.h"    /* W25Q64 QSPI 驱动 */

/* Verify 函数使用的本地缓冲区 (8KB) */
static uint8_t Verify_Data[8 * 1024];

/**
 * @brief  初始化 Flash 编程函数
 * @param  adr - 设备基地址 (未使用)
 * @param  clk - 时钟频率 Hz (未使用)
 * @param  fnc - 功能码: 1 - 擦除, 2 - 编程, 3 - 校验 (未使用)
 * @retval 0 - 成功, 1 - 失败
 */
int Init (unsigned long adr, unsigned long clk, unsigned long fnc)
{
    (void)adr;
    (void)clk;
    (void)fnc;

    SystemInit();              /* 复位系统核心配置 */
    SystemClock_Config();      /* 配置系统时钟 (SYSCLK 480MHz) */

    if (QSPI_Flash_Init() != QSPI_Flash_OK)
    {
        return 1;              /* QSPI 初始化失败 */
    }

    return 0;
}

/**
 * @brief  反初始化 Flash 编程函数
 * @param  fnc - 功能码: 1 - 擦除, 2 - 编程, 3 - 校验 (未使用)
 * @retval 0 - 成功, 1 - 失败
 * @note   FLM 无需要释放的资源, 直接返回成功.
 */
int UnInit (unsigned long fnc)
{
    (void)fnc;

    return 0;
}

/**
 * @brief  全片擦除
 * @param  无
 * @retval 0 - 成功, 1 - 失败
 */
int EraseChip (void)
{
    if (QSPI_Flash_ChipErase() != QSPI_Flash_OK)
    {
        return 1;              /* 全片擦除失败 */
    }

    return 0;
}

/**
 * @brief  擦除指定扇区 (64KB)
 * @param  adr - 扇区起始地址 (QSPI 内存映射地址)
 * @retval 0 - 成功, 1 - 失败
 */
int EraseSector (unsigned long adr)
{
    adr -= QSPI_Mem_Addr;      /* 转换为 Flash 内部地址 */

    if (QSPI_Flash_BlockErase_64K(adr) != QSPI_Flash_OK)
    {
        return 1;              /* 扇区擦除失败 */
    }

    return 0;
}

/**
 * @brief  空白检查
 * @param  adr - 块起始地址 (未使用)
 * @param  sz  - 块大小 (未使用)
 * @param  pat - 空白内容 (未使用)
 * @retval 1 - 始终强制擦除
 * @note   QSPI Flash 不执行空白检查, 直接强制擦除以保证数据正确.
 */
int BlankCheck (unsigned long adr, unsigned long sz, unsigned char pat)
{
    (void)adr;
    (void)sz;
    (void)pat;

    return 1;                  /* 始终强制擦除 */
}

/**
 * @brief  编程页数据
 * @param  adr - 页起始地址 (QSPI 内存映射地址)
 * @param  sz  - 数据长度 (字节)
 * @param  buf - 数据缓冲区
 * @retval 0 - 成功, 1 - 失败
 */
int ProgramPage (unsigned long adr, unsigned long sz, unsigned char *buf)
{
    if (QSPI_Flash_WriteBuffer(buf, adr - QSPI_Mem_Addr, sz) != QSPI_Flash_OK)
    {
        return 1;              /* 页编程失败 */
    }

    return 0;
}

/**
 * @brief  校验 Flash 内容
 * @param  adr - 起始地址 (QSPI 内存映射地址)
 * @param  sz  - 数据长度 (字节)
 * @param  buf - 参考数据缓冲区
 * @retval (adr + sz) - 校验通过, 其他 - 出错地址
 */
unsigned long Verify (unsigned long adr, unsigned long sz, unsigned char *buf)
{
    unsigned long i;

    /* 读取 Flash 数据到本地缓冲区 */
    if (QSPI_Flash_ReadBuffer(Verify_Data, adr - QSPI_Mem_Addr, sz) != QSPI_Flash_OK)
    {
        return adr;            /* 读取失败, 返回出错地址 */
    }

    /* 逐字节比较 */
    for (i = 0; i < sz; i++)
    {
        if (Verify_Data[i] != buf[i])
        {
            return adr + i;    /* 校验失败, 返回出错地址 */
        }
    }

    return adr + sz;           /* 校验通过 */
}
