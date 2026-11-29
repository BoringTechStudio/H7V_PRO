/*******************************************************************************
 * @file    QSPI_Flash.c
 * @brief   W25Q64JV QSPI Flash 驱动 (STM32H750 QUADSPI 外设)
 *
 * 说明:
 *   - 本驱动仅用于 Keil 下载算法 (FLM), 采用阻塞/轮询方式访问 Flash,
 *     不使用中断与 DMA.
 *   - 所有写/擦除操作均通过自动轮询 (AutoPolling) 等待 Flash BUSY 标志清除,
 *     再返回调用者.
 *   - 每次通信前需调用 QSPI_Flash_WriteEnable() 使能写, 写/擦除后 Flash
 *     自动清除 WEL 位.
 *
 * 引脚连接:
 *   PB2  ------> QUADSPI_CLK
 *   PB10 ------> QUADSPI_BK1_NCS
 *   PD11 ------> QUADSPI_BK1_IO0
 *   PD12 ------> QUADSPI_BK1_IO1
 *   PE2  ------> QUADSPI_BK1_IO2
 *   PD13 ------> QUADSPI_BK1_IO3
 *******************************************************************************/

#include "QSPI_Flash.h"

QSPI_HandleTypeDef hqspi;    /* QSPI 句柄 */

/**
 * @brief  QSPI 底层初始化 (时钟使能、引脚复用配置)
 * @param  hqspi - QSPI 句柄
 * @retval 无
 * @note   由 HAL_QSPI_Init() 内部自动调用.
 */
void HAL_QSPI_MspInit(QSPI_HandleTypeDef *hqspi)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    if (hqspi->Instance == QUADSPI)
    {
        /* 使能 QSPI 外设时钟 */
        __HAL_RCC_QSPI_CLK_ENABLE();

        /* 复位 QSPI 外设 */
        __HAL_RCC_QSPI_FORCE_RESET();
        __HAL_RCC_QSPI_RELEASE_RESET();

        /* 使能各引脚所在 GPIO 端口时钟 */
        GPIO_QUADSPI_CLK_ENABLE;      /* PB2  - QUADSPI_CLK */
        GPIO_QUADSPI_BK1_NCS_ENABLE;  /* PB10 - QUADSPI_BK1_NCS */
        GPIO_QUADSPI_BK1_IO0_ENABLE;  /* PD11 - QUADSPI_BK1_IO0 */
        GPIO_QUADSPI_BK1_IO1_ENABLE;  /* PD12 - QUADSPI_BK1_IO1 */
        GPIO_QUADSPI_BK1_IO2_ENABLE;  /* PE2  - QUADSPI_BK1_IO2 */
        GPIO_QUADSPI_BK1_IO3_ENABLE;  /* PD13 - QUADSPI_BK1_IO3 */

        /* 引脚配置: 复用推挽输出, 最高速度 */
        GPIO_InitStruct.Mode  = GPIO_MODE_AF_PP;
        GPIO_InitStruct.Pull  = GPIO_NOPULL;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;

        GPIO_InitStruct.Pin       = QUADSPI_CLK_PIN;
        GPIO_InitStruct.Alternate = QUADSPI_CLK_AF;
        HAL_GPIO_Init(QUADSPI_CLK_PORT, &GPIO_InitStruct);

        GPIO_InitStruct.Pin       = QUADSPI_BK1_NCS_PIN;
        GPIO_InitStruct.Alternate = QUADSPI_BK1_NCS_AF;
        HAL_GPIO_Init(QUADSPI_BK1_NCS_PORT, &GPIO_InitStruct);

        GPIO_InitStruct.Pin       = QUADSPI_BK1_IO0_PIN;
        GPIO_InitStruct.Alternate = QUADSPI_BK1_IO0_AF;
        HAL_GPIO_Init(QUADSPI_BK1_IO0_PORT, &GPIO_InitStruct);

        GPIO_InitStruct.Pin       = QUADSPI_BK1_IO1_PIN;
        GPIO_InitStruct.Alternate = QUADSPI_BK1_IO1_AF;
        HAL_GPIO_Init(QUADSPI_BK1_IO1_PORT, &GPIO_InitStruct);

        GPIO_InitStruct.Pin       = QUADSPI_BK1_IO2_PIN;
        GPIO_InitStruct.Alternate = QUADSPI_BK1_IO2_AF;
        HAL_GPIO_Init(QUADSPI_BK1_IO2_PORT, &GPIO_InitStruct);

        GPIO_InitStruct.Pin       = QUADSPI_BK1_IO3_PIN;
        GPIO_InitStruct.Alternate = QUADSPI_BK1_IO3_AF;
        HAL_GPIO_Init(QUADSPI_BK1_IO3_PORT, &GPIO_InitStruct);
    }
}

/**
 * @brief  初始化 QSPI 外设
 * @param  无
 * @retval 无
 */
void MX_QUADSPI_Init(void)
{
    uint32_t i;
    uint8_t *p;

    /* FLM 运行环境不保证 BSS 段清零, 此处手动清零句柄 */
    p = (uint8_t *)&hqspi;
    for (i = 0; i < sizeof(hqspi); i++)
    {
        *p++ = 0;
    }

    /* 复位 QSPI 外设 */
    hqspi.Instance = QUADSPI;
    HAL_QSPI_DeInit(&hqspi);

    hqspi.Instance                = QUADSPI;                        /* QSPI 外设实例 */
    hqspi.Init.ClockPrescaler     = 1;                              /* 通信时钟 = QSPI 内核时钟 / (1+1) */
    hqspi.Init.FifoThreshold      = 32;                             /* FIFO 阈值 */
    hqspi.Init.SampleShifting     = QSPI_SAMPLE_SHIFTING_HALFCYCLE; /* 半个时钟周期后采样 */
    hqspi.Init.FlashSize          = 22;                             /* 容量: 2^(22+1) = 8MB */
    hqspi.Init.ChipSelectHighTime = QSPI_CS_HIGH_TIME_1_CYCLE;      /* 片选高电平保持时间 */
    hqspi.Init.ClockMode          = QSPI_CLOCK_MODE_3;              /* SPI 模式 3 */
    hqspi.Init.FlashID            = QSPI_FLASH_ID_1;                /* 使用 QUADSPI1 */
    hqspi.Init.DualFlash          = QSPI_DUALFLASH_DISABLE;         /* 禁止双闪存模式 */

    HAL_QSPI_Init(&hqspi);
}

/**
 * @brief  初始化 QSPI Flash 驱动
 * @param  无
 * @retval QSPI_Flash_OK - 成功, W25Qxx_ERROR_INIT - 失败
 */
uint8_t QSPI_Flash_Init(void)
{
    MX_QUADSPI_Init();           /* 初始化 QSPI 外设 */

    return QSPI_Flash_OK;
}

/**
 * @brief  自动轮询等待 Flash 忙标志清除
 * @param  无
 * @retval QSPI_Flash_OK - 成功, W25Qxx_ERROR_AUTOPOLLING - 等待超时
 * @note   通过轮询状态寄存器 1 的 BUSY 位判断 Flash 是否忙,
 *         每次写/擦除操作完成后都应调用本函数等待通信结束.
 */
uint8_t QSPI_Flash_AutoPollingMemReady(void)
{
    QSPI_CommandTypeDef     s_command;  /* QSPI 命令参数 */
    QSPI_AutoPollingTypeDef s_config;   /* 自动轮询配置 */

    /* 配置读状态寄存器 1 (0x05) 命令 */
    s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;      /* 1 线指令模式 */
    s_command.AddressMode       = QSPI_ADDRESS_NONE;            /* 无地址模式 */
    s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;    /* 无交替字节 */
    s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;        /* 禁止 DDR 模式 */
    s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;    /* 参数保留, 未使用 */
    s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;     /* 每次通信均发送指令 */
    s_command.DataMode          = QSPI_DATA_1_LINE;             /* 1 线数据模式 */
    s_command.DummyCycles       = 0;                            /* 无等待周期 */
    s_command.Instruction       = QSPI_FLASH_ReadStatus_REG1;   /* 读状态寄存器 1 */

    /* 自动轮询: 仅比较 BUSY 位, 与 0 匹配即表示 Flash 空闲 */
    s_config.Match           = 0;                               /* 匹配值 */
    s_config.MatchMode       = QSPI_MATCH_MODE_AND;             /* 与匹配 */
    s_config.Interval        = 0x10;                            /* 轮询间隔 */
    s_config.AutomaticStop   = QSPI_AUTOMATIC_STOP_ENABLE;      /* 匹配后自动停止 */
    s_config.StatusBytesSize = 1;                               /* 状态字节数 */
    s_config.Mask            = QSPI_FLASH_REG1_BUSY;            /* 仅比较 BUSY 位 */

    /* 自动轮询等待通信结束 */
    if (HAL_QSPI_AutoPolling(&hqspi, &s_command, &s_config,
                             HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
    {
        return W25Qxx_ERROR_AUTOPOLLING;    /* 轮询等待超时 */
    }

    return QSPI_Flash_OK;
}

/**
 * @brief  复位 W25Q64
 * @param  无
 * @retval QSPI_Flash_OK - 成功, W25Qxx_ERROR_INIT - 通信失败,
 *         W25Qxx_ERROR_AUTOPOLLING - 等待超时
 */
uint8_t QSPI_Flash_Reset(void)
{
    QSPI_CommandTypeDef s_command;  /* QSPI 命令参数 */

    /* 配置复位命令 */
    s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;      /* 1 线指令模式 */
    s_command.AddressMode       = QSPI_ADDRESS_NONE;            /* 无地址模式 */
    s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;    /* 无交替字节 */
    s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;        /* 禁止 DDR 模式 */
    s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;    /* 参数保留, 未使用 */
    s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;     /* 每次通信均发送指令 */
    s_command.DataMode          = QSPI_DATA_NONE;               /* 无数据模式 */
    s_command.DummyCycles       = 0;                            /* 无等待周期 */
    s_command.Instruction       = QSPI_FLASH_EnableReset;       /* 使能复位 (0x66) */

    /* 发送使能复位指令 */
    if (HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
    {
        return W25Qxx_ERROR_INIT;           /* 通信失败 */
    }

    /* 等待通信结束 */
    if (QSPI_Flash_AutoPollingMemReady() != QSPI_Flash_OK)
    {
        return W25Qxx_ERROR_AUTOPOLLING;    /* 轮询等待超时 */
    }

    /* 发送复位器件指令 (0x99) */
    s_command.Instruction = QSPI_FLASH_ResetDevice;

    if (HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
    {
        return W25Qxx_ERROR_INIT;           /* 通信失败 */
    }

    /* 等待通信结束 */
    if (QSPI_Flash_AutoPollingMemReady() != QSPI_Flash_OK)
    {
        return W25Qxx_ERROR_AUTOPOLLING;    /* 轮询等待超时 */
    }

    return QSPI_Flash_OK;
}

/**
 * @brief  读取器件 JEDEC ID
 * @param  无
 * @retval 24 位 JEDEC ID (W25Q64JV = 0xEF4017)
 * @note   当前版本未在初始化流程中校验 ID, 保留此接口供诊断使用.
 */
uint32_t QSPI_Flash_ReadID(void)
{
    QSPI_CommandTypeDef s_command;          /* QSPI 命令参数 */
    uint8_t  QSPI_ReceiveBuff[3];           /* 接收缓冲区 */
    uint32_t W25Qxx_ID;                     /* 读回的器件 ID */

    /* 配置读 ID 命令 */
    s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;      /* 1 线指令模式 */
    s_command.AddressSize       = QSPI_ADDRESS_24_BITS;         /* 24 位地址 */
    s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;    /* 无交替字节 */
    s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;        /* 禁止 DDR 模式 */
    s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;    /* 参数保留, 未使用 */
    s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;     /* 每次通信均发送指令 */
    s_command.AddressMode       = QSPI_ADDRESS_NONE;            /* 无地址模式 */
    s_command.DataMode          = QSPI_DATA_1_LINE;             /* 1 线数据模式 */
    s_command.DummyCycles       = 0;                            /* 无等待周期 */
    s_command.NbData            = 3;                            /* 接收 3 字节 */
    s_command.Instruction       = QSPI_FLASH_JedecID;           /* 读 JEDEC ID (0x9F) */

    /* 发送读 ID 指令 */
    if (HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
    {
        return W25Qxx_ERROR_INIT;           /* 通信失败 */
    }

    /* 接收 3 字节 ID */
    if (HAL_QSPI_Receive(&hqspi, QSPI_ReceiveBuff, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
    {
        return W25Qxx_ERROR_TRANSMIT;       /* 接收失败 */
    }

    /* 拼接为 24 位 ID */
    W25Qxx_ID = (QSPI_ReceiveBuff[0] << 16) |
                (QSPI_ReceiveBuff[1] << 8)  |
                 QSPI_ReceiveBuff[2];

    return W25Qxx_ID;
}

/**
 * @brief  将 QSPI 配置为内存映射模式
 * @param  无
 * @retval QSPI_Flash_OK - 成功, W25Qxx_ERROR_MemoryMapped - 失败
 * @note   进入内存映射模式后 Flash 只可读、不可写, 需复位后重新配置.
 */
uint8_t QSPI_Flash_MemoryMappedMode(void)
{
    QSPI_CommandTypeDef      s_command;         /* QSPI 命令参数 */
    QSPI_MemoryMappedTypeDef s_mem_mapped_cfg;  /* 内存映射模式配置 */

    /* 配置快速读指令 (1-4-4) */
    s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;      /* 1 线指令模式 */
    s_command.AddressSize       = QSPI_ADDRESS_24_BITS;         /* 24 位地址 */
    s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;    /* 无交替字节 */
    s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;        /* 禁止 DDR 模式 */
    s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;    /* 参数保留, 未使用 */
    s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;     /* 每次通信均发送指令 */
    s_command.AddressMode       = QSPI_ADDRESS_4_LINES;         /* 4 线地址模式 */
    s_command.DataMode          = QSPI_DATA_4_LINES;            /* 4 线数据模式 */
    s_command.DummyCycles       = 6;                            /* 6 个等待周期 */
    s_command.Instruction       = QSPI_FLASH_FastReadQuad_IO;   /* 快速读指令 (0xEB) */

    /* 关闭超时计数器, nCS 保持有效状态 */
    s_mem_mapped_cfg.TimeOutActivation = QSPI_TIMEOUT_COUNTER_DISABLE;
    s_mem_mapped_cfg.TimeOutPeriod     = 0;

    QSPI_Flash_Reset();         /* 复位 W25Q64 */

    /* 进入内存映射模式 */
    if (HAL_QSPI_MemoryMapped(&hqspi, &s_command, &s_mem_mapped_cfg) != HAL_OK)
    {
        return W25Qxx_ERROR_MemoryMapped;   /* 内存映射模式配置失败 */
    }

    return QSPI_Flash_OK;
}

/**
 * @brief  发送写使能指令 (0x06) 并等待 WEL 置位
 * @param  无
 * @retval QSPI_Flash_OK - 成功, W25Qxx_ERROR_WriteEnable - 发送失败,
 *         W25Qxx_ERROR_AUTOPOLLING - 等待超时
 */
uint8_t QSPI_Flash_WriteEnable(void)
{
    QSPI_CommandTypeDef     s_command;  /* QSPI 命令参数 */
    QSPI_AutoPollingTypeDef s_config;   /* 自动轮询配置 */

    /* 配置写使能命令 */
    s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;      /* 1 线指令模式 */
    s_command.AddressMode       = QSPI_ADDRESS_NONE;            /* 无地址模式 */
    s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;    /* 无交替字节 */
    s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;        /* 禁止 DDR 模式 */
    s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;    /* 参数保留, 未使用 */
    s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;     /* 每次通信均发送指令 */
    s_command.DataMode          = QSPI_DATA_NONE;               /* 无数据模式 */
    s_command.DummyCycles       = 0;                            /* 无等待周期 */
    s_command.Instruction       = QSPI_FLASH_WriteEnable;       /* 写使能 (0x06) */

    /* 发送写使能指令 */
    if (HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
    {
        return W25Qxx_ERROR_WriteEnable;    /* 写使能发送失败 */
    }

    /* 自动轮询: 仅比较 WEL 位, 与 0x02 匹配即表示写使能生效 */
    s_config.Match           = 0x02;                            /* 匹配值 */
    s_config.MatchMode       = QSPI_MATCH_MODE_AND;             /* 与匹配 */
    s_config.Interval        = 0x10;                            /* 轮询间隔 */
    s_config.AutomaticStop   = QSPI_AUTOMATIC_STOP_ENABLE;      /* 匹配后自动停止 */
    s_config.StatusBytesSize = 1;                               /* 状态字节数 */
    s_config.Mask            = QSPI_FLASH_REG1_WEL;             /* 仅比较 WEL 位 */

    /* 轮询状态寄存器 1 */
    s_command.Instruction    = QSPI_FLASH_ReadStatus_REG1;      /* 读状态寄存器 1 */
    s_command.DataMode       = QSPI_DATA_1_LINE;                /* 1 线数据模式 */
    s_command.NbData         = 1;                               /* 数据长度 */

    if (HAL_QSPI_AutoPolling(&hqspi, &s_command, &s_config,
                             HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
    {
        return W25Qxx_ERROR_AUTOPOLLING;    /* 轮询等待超时 */
    }

    return QSPI_Flash_OK;
}

/**
 * @brief  扇区擦除 (4KB)
 * @param  SectorAddress - 待擦除扇区的 Flash 内部地址
 * @retval QSPI_Flash_OK - 成功, W25Qxx_ERROR_Erase - 擦除失败,
 *         W25Qxx_ERROR_AUTOPOLLING - 等待超时
 * @note   参考 W25Q64JV 数据手册: 典型擦除时间 45ms, 最大 400ms.
 */
uint8_t QSPI_Flash_SectorErase(uint32_t SectorAddress)
{
    QSPI_CommandTypeDef s_command;  /* QSPI 命令参数 */

    /* 配置扇区擦除命令 */
    s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;      /* 1 线指令模式 */
    s_command.AddressSize       = QSPI_ADDRESS_24_BITS;         /* 24 位地址 */
    s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;    /* 无交替字节 */
    s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;        /* 禁止 DDR 模式 */
    s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;    /* 参数保留, 未使用 */
    s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;     /* 每次通信均发送指令 */
    s_command.AddressMode       = QSPI_ADDRESS_1_LINE;          /* 1 线地址模式 */
    s_command.DataMode          = QSPI_DATA_NONE;               /* 无数据模式 */
    s_command.DummyCycles       = 0;                            /* 无等待周期 */
    s_command.Address           = SectorAddress;                /* 待擦除扇区地址 */
    s_command.Instruction       = QSPI_FLASH_SectorErase;       /* 扇区擦除 (0x20) */

    /* 写使能 */
    if (QSPI_Flash_WriteEnable() != QSPI_Flash_OK)
    {
        return W25Qxx_ERROR_WriteEnable;    /* 写使能失败 */
    }

    /* 发送扇区擦除指令 */
    if (HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
    {
        return W25Qxx_ERROR_Erase;          /* 擦除失败 */
    }

    /* 自动轮询等待擦除结束 */
    if (QSPI_Flash_AutoPollingMemReady() != QSPI_Flash_OK)
    {
        return W25Qxx_ERROR_AUTOPOLLING;    /* 轮询等待超时 */
    }

    return QSPI_Flash_OK;
}

/**
 * @brief  块擦除 (32KB)
 * @param  SectorAddress - 待擦除块的 Flash 内部地址
 * @retval QSPI_Flash_OK - 成功, W25Qxx_ERROR_Erase - 擦除失败,
 *         W25Qxx_ERROR_AUTOPOLLING - 等待超时
 * @note   参考 W25Q64JV 数据手册: 典型擦除时间 120ms, 最大 1600ms.
 */
uint8_t QSPI_Flash_BlockErase_32K(uint32_t SectorAddress)
{
    QSPI_CommandTypeDef s_command;  /* QSPI 命令参数 */

    /* 配置块擦除命令 */
    s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;      /* 1 线指令模式 */
    s_command.AddressSize       = QSPI_ADDRESS_24_BITS;         /* 24 位地址 */
    s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;    /* 无交替字节 */
    s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;        /* 禁止 DDR 模式 */
    s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;    /* 参数保留, 未使用 */
    s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;     /* 每次通信均发送指令 */
    s_command.AddressMode       = QSPI_ADDRESS_1_LINE;          /* 1 线地址模式 */
    s_command.DataMode          = QSPI_DATA_NONE;               /* 无数据模式 */
    s_command.DummyCycles       = 0;                            /* 无等待周期 */
    s_command.Address           = SectorAddress;                /* 待擦除块地址 */
    s_command.Instruction       = QSPI_FLASH_BlockErase_32K;    /* 块擦除 (0x52) */

    /* 写使能 */
    if (QSPI_Flash_WriteEnable() != QSPI_Flash_OK)
    {
        return W25Qxx_ERROR_WriteEnable;    /* 写使能失败 */
    }

    /* 发送块擦除指令 */
    if (HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
    {
        return W25Qxx_ERROR_Erase;          /* 擦除失败 */
    }

    /* 自动轮询等待擦除结束 */
    if (QSPI_Flash_AutoPollingMemReady() != QSPI_Flash_OK)
    {
        return W25Qxx_ERROR_AUTOPOLLING;    /* 轮询等待超时 */
    }

    return QSPI_Flash_OK;
}

/**
 * @brief  块擦除 (64KB)
 * @param  SectorAddress - 待擦除块的 Flash 内部地址
 * @retval QSPI_Flash_OK - 成功, W25Qxx_ERROR_Erase - 擦除失败,
 *         W25Qxx_ERROR_AUTOPOLLING - 等待超时
 * @note   参考 W25Q64JV 数据手册: 典型擦除时间 150ms, 最大 2000ms.
 *         实际使用中建议使用本函数, 擦除速度最快.
 */
uint8_t QSPI_Flash_BlockErase_64K(uint32_t SectorAddress)
{
    QSPI_CommandTypeDef s_command;  /* QSPI 命令参数 */

    /* 配置块擦除命令 */
    s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;      /* 1 线指令模式 */
    s_command.AddressSize       = QSPI_ADDRESS_24_BITS;         /* 24 位地址 */
    s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;    /* 无交替字节 */
    s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;        /* 禁止 DDR 模式 */
    s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;    /* 参数保留, 未使用 */
    s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;     /* 每次通信均发送指令 */
    s_command.AddressMode       = QSPI_ADDRESS_1_LINE;          /* 1 线地址模式 */
    s_command.DataMode          = QSPI_DATA_NONE;               /* 无数据模式 */
    s_command.DummyCycles       = 0;                            /* 无等待周期 */
    s_command.Address           = SectorAddress;                /* 待擦除块地址 */
    s_command.Instruction       = QSPI_FLASH_BlockErase_64K;    /* 块擦除 (0xD8) */

    /* 写使能 */
    if (QSPI_Flash_WriteEnable() != QSPI_Flash_OK)
    {
        return W25Qxx_ERROR_WriteEnable;    /* 写使能失败 */
    }

    /* 发送块擦除指令 */
    if (HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
    {
        return W25Qxx_ERROR_Erase;          /* 擦除失败 */
    }

    /* 自动轮询等待擦除结束 */
    if (QSPI_Flash_AutoPollingMemReady() != QSPI_Flash_OK)
    {
        return W25Qxx_ERROR_AUTOPOLLING;    /* 轮询等待超时 */
    }

    return QSPI_Flash_OK;
}

/**
 * @brief  全片擦除
 * @param  无
 * @retval QSPI_Flash_OK - 成功, W25Qxx_ERROR_Erase - 擦除失败,
 *         W25Qxx_ERROR_AUTOPOLLING - 等待超时
 * @note   参考 W25Q64JV 数据手册: 典型擦除时间 20s, 最大 100s,
 *         故轮询超时值使用 QSPI_ChipErase_TIMEOUT_MAX.
 */
uint8_t QSPI_Flash_ChipErase(void)
{
    QSPI_CommandTypeDef     s_command;  /* QSPI 命令参数 */
    QSPI_AutoPollingTypeDef s_config;   /* 自动轮询配置 */

    /* 配置全片擦除命令 */
    s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;      /* 1 线指令模式 */
    s_command.AddressSize       = QSPI_ADDRESS_24_BITS;         /* 24 位地址 */
    s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;    /* 无交替字节 */
    s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;        /* 禁止 DDR 模式 */
    s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;    /* 参数保留, 未使用 */
    s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;     /* 每次通信均发送指令 */
    s_command.AddressMode       = QSPI_ADDRESS_NONE;            /* 无地址模式 */
    s_command.DataMode          = QSPI_DATA_NONE;               /* 无数据模式 */
    s_command.DummyCycles       = 0;                            /* 无等待周期 */
    s_command.Instruction       = QSPI_FLASH_BlockErase_ChipErase; /* 全片擦除 (0xC7) */

    /* 写使能 */
    if (QSPI_Flash_WriteEnable() != QSPI_Flash_OK)
    {
        return W25Qxx_ERROR_WriteEnable;    /* 写使能失败 */
    }

    /* 发送全片擦除指令 */
    if (HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
    {
        return W25Qxx_ERROR_Erase;          /* 擦除失败 */
    }

    /* 自动轮询: 仅比较 BUSY 位, 与 0 匹配即表示擦除结束 */
    s_config.Match           = 0;                               /* 匹配值 */
    s_config.MatchMode       = QSPI_MATCH_MODE_AND;             /* 与匹配 */
    s_config.Interval        = 0x10;                            /* 轮询间隔 */
    s_config.AutomaticStop   = QSPI_AUTOMATIC_STOP_ENABLE;      /* 匹配后自动停止 */
    s_config.StatusBytesSize = 1;                               /* 状态字节数 */
    s_config.Mask            = QSPI_FLASH_REG1_BUSY;            /* 仅比较 BUSY 位 */

    /* 轮询状态寄存器 1, 使用全片擦除专用超时值 */
    s_command.Instruction    = QSPI_FLASH_ReadStatus_REG1;      /* 读状态寄存器 1 */
    s_command.DataMode       = QSPI_DATA_1_LINE;                /* 1 线数据模式 */
    s_command.NbData         = 1;                               /* 数据长度 */

    if (HAL_QSPI_AutoPolling(&hqspi, &s_command, &s_config,
                             QSPI_ChipErase_TIMEOUT_MAX) != HAL_OK)
    {
        return W25Qxx_ERROR_AUTOPOLLING;    /* 轮询等待超时 */
    }

    return QSPI_Flash_OK;
}

/**
 * @brief  页写入 (单页, 最多 256 字节)
 * @param  pBuffer        - 数据缓冲区
 * @param  WriteAddr      - Flash 内部写入地址
 * @param  NumByteToWrite - 数据长度 (不能超过页大小 256 字节)
 * @retval QSPI_Flash_OK - 成功, W25Qxx_ERROR_WriteEnable - 写使能失败,
 *         W25Qxx_ERROR_TRANSMIT - 发送失败, W25Qxx_ERROR_AUTOPOLLING - 等待超时
 * @note   写入前必须确保目标区域已擦除 (内容为 0xFF).
 */
uint8_t QSPI_Flash_WritePage(uint8_t *pBuffer, uint32_t WriteAddr, uint16_t NumByteToWrite)
{
    QSPI_CommandTypeDef s_command;  /* QSPI 命令参数 */

    /* 配置页编程命令 (1-1-4) */
    s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;      /* 1 线指令模式 */
    s_command.AddressSize       = QSPI_ADDRESS_24_BITS;         /* 24 位地址 */
    s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;    /* 无交替字节 */
    s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;        /* 禁止 DDR 模式 */
    s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;    /* 参数保留, 未使用 */
    s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;     /* 每次通信均发送指令 */
    s_command.AddressMode       = QSPI_ADDRESS_1_LINE;          /* 1 线地址模式 */
    s_command.DataMode          = QSPI_DATA_4_LINES;            /* 4 线数据模式 */
    s_command.DummyCycles       = 0;                            /* 无等待周期 */
    s_command.NbData            = NumByteToWrite;               /* 数据长度 */
    s_command.Address           = WriteAddr;                    /* 写入地址 */
    s_command.Instruction       = QSPI_FLASH_QuadInputPageProgram; /* 页编程 (0x32) */

    /* 写使能 */
    if (QSPI_Flash_WriteEnable() != QSPI_Flash_OK)
    {
        return W25Qxx_ERROR_WriteEnable;    /* 写使能失败 */
    }

    /* 发送页编程指令 */
    if (HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
    {
        return W25Qxx_ERROR_TRANSMIT;       /* 指令发送失败 */
    }

    /* 发送页数据 */
    if (HAL_QSPI_Transmit(&hqspi, pBuffer, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
    {
        return W25Qxx_ERROR_TRANSMIT;       /* 数据发送失败 */
    }

    /* 自动轮询等待写入结束 */
    if (QSPI_Flash_AutoPollingMemReady() != QSPI_Flash_OK)
    {
        return W25Qxx_ERROR_AUTOPOLLING;    /* 轮询等待超时 */
    }

    return QSPI_Flash_OK;
}

/**
 * @brief  写入数据 (长度不超过芯片容量, 自动跨页)
 * @param  pBuffer   - 数据缓冲区
 * @param  WriteAddr - Flash 内部写入地址
 * @param  Size      - 数据长度
 * @retval QSPI_Flash_OK - 成功, 其他 - 失败 (见 QSPI_Flash_WritePage)
 * @note   若起始地址未对齐到页边界, 函数会自动分段写入.
 */
uint8_t QSPI_Flash_WriteBuffer(uint8_t *pBuffer, uint32_t WriteAddr, uint32_t Size)
{
    uint32_t end_addr;      /* 写入结束地址 */
    uint32_t current_size;  /* 当前段待写长度 */
    uint32_t current_addr;  /* 当前段写入地址 */
    uint8_t *write_data;    /* 当前段数据指针 */

    /* 起始地址可能不在页边界, 先计算当前页剩余空间 */
    current_size = QSPI_FLASH_PageSize - (WriteAddr % QSPI_FLASH_PageSize);
    if (current_size > Size)
    {
        current_size = Size;
    }

    current_addr = WriteAddr;
    end_addr     = WriteAddr + Size;
    write_data   = pBuffer;

    /* 逐段写页, 直到全部数据写完 */
    do
    {
        if (QSPI_Flash_WritePage(write_data, current_addr, current_size) != QSPI_Flash_OK)
        {
            return W25Qxx_ERROR_TRANSMIT;   /* 页写入失败 */
        }

        /* 更新下一段写入位置与长度 */
        current_addr += current_size;
        write_data   += current_size;
        current_size  = ((current_addr + QSPI_FLASH_PageSize) > end_addr) ?
                        (end_addr - current_addr) : QSPI_FLASH_PageSize;
    }
    while (current_addr < end_addr);

    return QSPI_Flash_OK;
}

/**
 * @brief  读取数据 (长度不超过芯片容量)
 * @param  pBuffer       - 数据缓冲区
 * @param  ReadAddr      - Flash 内部读取地址
 * @param  NumByteToRead - 数据长度
 * @retval QSPI_Flash_OK - 成功, W25Qxx_ERROR_TRANSMIT - 接收失败,
 *         W25Qxx_ERROR_AUTOPOLLING - 等待超时
 * @note   使用 1-4-4 模式快速读指令 (0xEB), 读取速度取决于 QSPI 通信时钟.
 */
uint8_t QSPI_Flash_ReadBuffer(uint8_t *pBuffer, uint32_t ReadAddr, uint32_t NumByteToRead)
{
    QSPI_CommandTypeDef s_command;  /* QSPI 命令参数 */

    /* 配置快速读命令 (1-4-4) */
    s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;      /* 1 线指令模式 */
    s_command.AddressSize       = QSPI_ADDRESS_24_BITS;         /* 24 位地址 */
    s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;    /* 无交替字节 */
    s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;        /* 禁止 DDR 模式 */
    s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;    /* 参数保留, 未使用 */
    s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;     /* 每次通信均发送指令 */
    s_command.AddressMode       = QSPI_ADDRESS_4_LINES;         /* 4 线地址模式 */
    s_command.DataMode          = QSPI_DATA_4_LINES;            /* 4 线数据模式 */
    s_command.DummyCycles       = 6;                            /* 6 个等待周期 */
    s_command.NbData            = NumByteToRead;                /* 数据长度 */
    s_command.Address           = ReadAddr;                     /* 读取地址 */
    s_command.Instruction       = QSPI_FLASH_FastReadQuad_IO;   /* 快速读指令 (0xEB) */

    /* 发送读取指令 */
    if (HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
    {
        return W25Qxx_ERROR_TRANSMIT;       /* 指令发送失败 */
    }

    /* 接收数据 */
    if (HAL_QSPI_Receive(&hqspi, pBuffer, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
    {
        return W25Qxx_ERROR_TRANSMIT;       /* 数据接收失败 */
    }

    /* 自动轮询等待通信结束 */
    if (QSPI_Flash_AutoPollingMemReady() != QSPI_Flash_OK)
    {
        return W25Qxx_ERROR_AUTOPOLLING;    /* 轮询等待超时 */
    }

    return QSPI_Flash_OK;
}
