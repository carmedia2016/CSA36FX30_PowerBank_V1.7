#ifndef _DISP_
#define _DISP_

#include "stdint.h"

#define pdSEG1		GPIO_Pin_0
#define pdSEG2		GPIO_Pin_1
#define pdSEG3		GPIO_Pin_7
#define pdSEG4		GPIO_Pin_8
#define pdSEG5		GPIO_Pin_8
#define pdSEG6		GPIO_Pin_9
#define pdSEG7		GPIO_Pin_10

#define portSEG1_2_3_4	GPIOB
#define portSEG5_6_7_8	GPIOA

#define pnSEG1		GPIOB,GPIO_PinSource0
#define pnSEG2		GPIOB,GPIO_PinSource1
#define pnSEG3		GPIOB,GPIO_PinSource7
#define pnSEG4		GPIOB,GPIO_PinSource8
#define pnSEG5		GPIOA,GPIO_PinSource8
#define pnSEG6		GPIOA,GPIO_PinSource9
#define pnSEG7		GPIOA,GPIO_PinSource10


typedef union{
	struct{
		uint8_t FastCharge:   	1;
		uint8_t LED1:   		1;
		uint8_t LED2:   		1;
		uint8_t LED3:   		1;
		uint8_t LED4:   		1;
	}Bits;
	uint8_t Buffer;
}TypeOfDispBuf;

extern volatile TypeOfDispBuf DispBuf;

void DispInit(void);
void DispUpdate(uint8_t Energy,uint8_t Period,uint8_t Duty);
void DispDriver(void);
	
#endif
