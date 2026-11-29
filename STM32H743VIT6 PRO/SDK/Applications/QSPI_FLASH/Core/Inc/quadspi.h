#ifndef __QUADSPI_H
#define __QUADSPI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

extern QSPI_HandleTypeDef hqspi;

void MX_QUADSPI_Init(void);
void HAL_QSPI_MspInit(QSPI_HandleTypeDef *qspiHandle);

#ifdef __cplusplus
}
#endif

#endif /* __QUADSPI_H */
