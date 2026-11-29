/*
*********************************************************************************************************
*
*   Module   : SPI NOR flash driver (64/128 Mbit parts: W25Q64 / W25Q128 / GD25Q64 / GD25Q128)
*   File     : bsp_flash.h
*
*   All supported parts use the same 3-byte (24-bit) address command set:
*     erase  : 0x20 (4 KB subsector)
*     program: 0x32 (quad input page program)
*     read   : 0xEB (quad input/output fast read, 6 dummy cycles)
*   The actual size (8 or 16 MB) is reported at run time from the JEDEC id.
*
*   All macro names are FLASH_* prefixed so they cannot collide with the CMSIS
*   device header (which already defines e.g. FLASH_SECTOR_SIZE).
*
*********************************************************************************************************
*/

#ifndef _BSP_FLASH_H
#define _BSP_FLASH_H

#include "main.h"

/* geometry (largest supported part: 128 Mbit = 16 MB, still 24-bit address) */
#define FLASH_CHIP_SIZE_BITS    24                              /* 2^24 = 16 MB */
#define FLASH_CHIP_SIZE_BYTES   (1UL << FLASH_CHIP_SIZE_BITS)   /* 16 MB */
#define FLASH_CHIP_SECTOR_SIZE  (4 * 1024)                      /* 4 KB */
#define FLASH_CHIP_PAGE_SIZE    256                             /* 256 bytes */

/* commands */
#define FLASH_CMD_WRITE_ENABLE    0x06
#define FLASH_CMD_READ_ID         0x9F
#define FLASH_CMD_READ_STATUS     0x05
#define FLASH_CMD_BULK_ERASE      0xC7
#define FLASH_CMD_SECTOR_ERASE    0x20
#define FLASH_CMD_QUAD_PROG       0x32
#define FLASH_CMD_QUAD_READ       0xEB
#define FLASH_QUAD_READ_DUMMY     6                             /* mode bits + 4 dummy cycles */

/* known JEDEC ids */
#define FLASH_ID_W25Q64         0xEF4017UL                      /* Winbond    W25Q64    8 MB */
#define FLASH_ID_W25Q128        0xEF4018UL                      /* Winbond    W25Q128  16 MB */
#define FLASH_ID_GD25Q64        0xC84017UL                      /* GigaDevice GD25Q64   8 MB */
#define FLASH_ID_GD25Q128       0xC84018UL                      /* GigaDevice GD25Q128 16 MB */

void     QSPI_EraseSector(uint32_t address);
void     QSPI_EraseChip(void);
uint8_t  QSPI_WriteBuffer(uint8_t *pBuf, uint32_t writeAddr, uint16_t writeSize);
void     QSPI_ReadBuffer(uint8_t *pBuf, uint32_t readAddr, uint32_t size);
void     QSPI_MemoryMapped(void);
uint32_t QSPI_ReadID(void);

#endif /* _BSP_FLASH_H */
