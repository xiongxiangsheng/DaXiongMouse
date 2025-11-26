#ifndef _DMA_UART_DEBUG_H_
#define _DMA_UART_DEBUG_H_

#include "xc66xx.h"

extern volatile uint8_t __attribute__((aligned(4))) DMA_buf[16];

void DMA_Uart_SendChar(uint8_t ch);

void DMA_Uart_SendNumChar(uint8_t ch,uint8_t bt);
void DMA_Uart_SendChar_num(uint8_t ch,uint8_t bytes);

#define DMA_Uart_SendChar_1 DMA_Uart_SendChar

#endif
