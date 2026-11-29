/**
  ******************************************************************************
  * @file    BSP_USART.c
  * @brief   USART1 board support: printf retarget + 1-byte echo reception.
  ******************************************************************************
  * - printf() is retargeted to USART1 through the standard C library fputc hook
  *   (the project is built with MicroLIB in mind, but the fputc hook works with
  *   both libraries).
  * - Every received byte is echoed back and the reception is re-armed, so the
  *   demo simply mirrors what you type in a serial terminal.
  ******************************************************************************
  */

#include "BSP_USART.h"

/* Standard C library needs a FILE object for the stdout stream */
struct __FILE
{
  int handle;
};
FILE __stdout;

/* Echo timeout: long enough for the slowest configured baud rate */
#define BSP_USART_TX_TIMEOUT_MS   1000U

/**
  * @brief  Retargets the C library printf() to USART1.
  * @param  ch character to send
  * @retval the character sent
  */
int fputc(int ch, FILE *f)
{
  (void)f;

  while ((USART1->ISR & USART_ISR_TXE_TXFNF) == 0U)
  {
    /* wait until the transmit register is empty */
  }
  USART1->TDR = (uint32_t)((uint8_t)ch);

  return ch;
}

/* Last byte received through the interrupt driven reception */
uint8_t rx1_buf;

/**
  * @brief  Reception complete callback: echo the byte and re-arm the IT.
  * @param  huart UART handle that raised the interrupt
  */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  if (huart->Instance == USART1)
  {
    (void)HAL_UART_Transmit(&huart1, &rx1_buf, 1U, BSP_USART_TX_TIMEOUT_MS);
    (void)HAL_UART_Receive_IT(&huart1, &rx1_buf, 1U);
  }
}
