#ifndef _INPUT_
#define _INPUT_

#include "stdint.h"

#define portSC8212INT		GPIOB
#define pdSC8212INT			GPIO_Pin_11

#define C_USBVol_4V5		0x00bc
#define C_USBCur				0x0032

#define C_AC_OK			(1<<6)
#define C_INDET2		(1<<5)
#define C_INDET1		(1<<4)

typedef struct{
	uint8_t MicroB:		1;
	uint8_t TypeC:		1;
	uint8_t USBIN:		1;
	
	uint8_t Load1_IN:	1;
	uint8_t Load2_IN:	1;
	uint8_t PDBoost:	1;
	
	uint8_t Charge_Renew:	1;
	
	
}TypeOfInput;

extern TypeOfInput Input;

void InputInit(void);
void Clear_ExtintPB11Flag(void);

void MicroB_Scan(uint8_t status);
void TypeC_Scan(void);
void Load1_Scan(uint8_t R_SC8913Int_Status);
void Load2_Scan(uint8_t R_SC8913Int_Status);

#endif
