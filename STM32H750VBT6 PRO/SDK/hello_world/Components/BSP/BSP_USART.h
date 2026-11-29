/**
  ******************************************************************************
  * @file    BSP_USART.h
  * @brief   USART1 board support: printf retarget + 1-byte echo reception.
  ******************************************************************************
  * USART1 : TX = PA9 (AF7), RX = PA10 (AF7), 115200 8N1
  ******************************************************************************
  */

#ifndef _BSP_USART_H
#define _BSP_USART_H

#include "main.h"
#include "usart.h"

#include <stdio.h>
#include <string.h>

/* Last byte received through HAL_UART_Receive_IT(), see BSP_USART.c */
extern uint8_t rx1_buf;

#endif /* _BSP_USART_H */
