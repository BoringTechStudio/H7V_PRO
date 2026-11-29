#ifndef __OCTOSPI_H
#define __OCTOSPI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

extern OSPI_HandleTypeDef hospi;

void MX_OCTOSPI_Init(void);
void HAL_OSPI_MspInit(OSPI_HandleTypeDef *ospiHandle);

#ifdef __cplusplus
}
#endif

#endif /* __OCTOSPI_H */
