#ifndef _KEYSCAN_
#define _KEYSCAN_

#include "stdint.h"

#define pdKEY		GPIO_Pin_7
#define portKEY		GPIOB
#define pnKEY		GPIOB,GPIO_PinSource7

#define cShortTime	60/10				//60ms
#define cDubbleTime	500/10				//500ms
#define cLongTime	2000/10				//2000ms

typedef enum{
	cKeyNull,
	cKeyShort,
	cKeyLong,
	cKeyDubble,
}TypeOfKeyval;

typedef struct{
	uint8_t pdKey:				1;
	uint8_t B_LongPress:		1;		//按下标志位	
	TypeOfKeyval CurValue;				//键值
	uint16_t Count;						//消抖计时
	uint16_t DBCount;					//双击计数
	uint8_t  ShortPress_Flag;		//短按标志位	
	
}TypeOfKey;

extern volatile TypeOfKey Key;

void KeyScan(void);
void KeyDeal(void);

#endif
