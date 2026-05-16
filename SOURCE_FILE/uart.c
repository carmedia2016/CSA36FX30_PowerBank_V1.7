
#include "global_define.h"
#include "stdarg.h"

#define	UART_SEND_LENGTH		200

#ifdef UART_DBG
void UartInit(void){
	UART_InitTypeDef Uart_InitStruct;
	
//	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIO,ENABLE);
//	RCC_APBPeriphClockCmd(RCC_APBPeriph_UART0,ENABLE);		//不用重复设置
	GPIO_PinAFConfig(portUART,pnUART,GPIO_AF_UART);
	
	GPIO_ModeConfig(portUART,pnUART,GPIO_Mode_OUT_PP);
	GPIO_PupdConfig(portUART,pnUART,GPIO_PuPd_UP);

	Uart_InitStruct.BaudRate = 115200;
	Uart_InitStruct.Mode = UART_Mode_Tx;
	Uart_InitStruct.Parity = UART_Parity_No;
	Uart_InitStruct.RXFIFOThreshold = 7;
	Uart_InitStruct.TXFIFOThreshold = 7;
	UART_Init(&Uart_InitStruct);
	
	UART_Cmd(ENABLE);
}
#else
void UartInit(void){}
#endif

void UartFastInit(void){
//	GPIO_InitTypeDef GPIO_InitStruct;
//	
//	while(UART_GetFlagStatus(UART_Flag_TE) == RESET);
//	
//	GPIO_PinAFConfig(portUART,pnUART,GPIO_AF_UART);	
//	
//	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUT_PP;
//	GPIO_InitStruct.GPIO_Pin = pdUART;
//	GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;
//	GPIO_Init(portUART,&GPIO_InitStruct);	
}

void UartFastDeInit(void){
//	GPIO_InitTypeDef GPIO_InitStruct;
//	
//	while(UART_GetFlagStatus(UART_Flag_TE) == RESET);	
//	
//	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN;
//	GPIO_InitStruct.GPIO_Pin = pdKEY;
//	GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;
//	GPIO_Init(portKEY,&GPIO_InitStruct);				//先设IO

//	GPIO_PinAFConfig(pnKEY,GPIO_AF_GPIO);		//再设复用,不然打印会出问题
}

#ifdef UART_DBG
void Uart_printf(char * fmt, ...){
	va_list uart_ap;
	static char Str[UART_SEND_LENGTH + 1];
	
	UartFastInit();
	
	va_start(uart_ap,fmt);
	vsnprintf(Str,UART_SEND_LENGTH,fmt,uart_ap);
	va_end(uart_ap);
	Uart_PutString(Str);	
	
	UartFastDeInit();
}
#else
void Uart_printf(char * fmt, ...){}
#endif

void Uart_PutString(char * pStr){
	uint16_t i = 0;
	
	while(1){
		Uart_PutChar(pStr[i++]);
		if((i > UART_SEND_LENGTH)||(pStr[i] == '\0'))
			break;
	}
	if(i > UART_SEND_LENGTH)
		while(1);
}

void Uart_PutChar(char c){
	UART_SendData(c);
	while(UART_GetFlagStatus(UART_Flag_TX_BUSY));
}
