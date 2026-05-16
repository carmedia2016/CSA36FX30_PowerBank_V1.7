#ifndef _ADCONVERT_
#define _ADCONVERT_

#include "stdint.h"
#include "csa36fx30.h"

#define ADC_Error_Time			10
#define ADC_SampleCycle			ADC_SampleTime_32Cycles
#define ADC_SlideAverage_Times	16

typedef struct{
	uint8_t bPseudo:		1;
	uint8_t Branch;
	uint8_t Count;
	uint8_t ErrorTime;
	uint8_t Channel;
	uint16_t Sum;
	uint16_t MaxData;
	uint16_t MinData;
	
	uint32_t TypeC_SlideSum;
	uint32_t TypeA12V_SlideSum;
	uint32_t TypeA5V_SlideSum;
	uint32_t NTC_SlideSum;
}TypeOfADC_Calc;

typedef struct{
	uint16_t TypeC_FastCurrent;
	uint16_t TypeA5V_FastCurrent;
	uint16_t TypeA12V_FastCurrent;
	uint16_t NTC_Fast;
	
	uint16_t TypeC_SlideCurrent;
	uint16_t TypeA5V_SlideCurrent;
	uint16_t TypeA12V_SlideCurrent;
	uint16_t NTC_Slide;
	
	uint16_t DP0Vol_Value;
	uint16_t DM0Vol_Value;
	uint16_t DP1Vol_Value;
	uint16_t DM1Vol_Value;
	
}TypeOfADC_Result;

extern TypeOfADC_Result ADC_Result;

void ADConvertInit(void);
void ADConvert(void);
FlagStatus ADC_Common(void);
void ADC_ChannelSwitch(uint8_t Channel);
uint16_t Slide_Average(uint16_t ADVal,uint32_t * pADSum,uint16_t ADAverage,uint8_t Times);
void Polling_ErrorTime(void);
void Reset_ErrorTime(void);

#endif
