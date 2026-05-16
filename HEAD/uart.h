#ifndef _UART_
#define _UART_

#include "stdint.h"

#define portUART	GPIOA
#define pdUART		GPIO_Pin_9
#define pnUART	GPIO_PinSource9

void UartInit(void);
void UartFastInit(void);
void UartFastDeInit(void);
void Uart_printf(char * fmt, ...);
void Uart_PutString(char * pStr);
void Uart_PutChar(char c);

#endif
