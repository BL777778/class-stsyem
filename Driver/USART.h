/*
 * USART.h
 *
 *  Created on: 2025Äê5ÔÂ17ÈÕ
 *      Author: 31302
 */

#ifndef USART_H_
#define USART_H_

#include "debug.h"
void UART_SendString(USART_TypeDef* USARTx, char* str) ;
void USART3_IRQHandler(void);
void Usart3_Init();
void UART6_Config(void);

void USART6_IRQHandler(void);

void USART6_SendByte(uint8_t Data);
void Uart6_SendCMD1(int dat1, int dat2, int dat3);
void Uart6_SendCMD2(int dat1, int dat2);

void Uart6_SendCmd(int len);
#endif /* USART_H_ */
