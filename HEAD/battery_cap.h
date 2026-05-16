#ifndef __BATTERY_CAP_H
#define __BATTERY_CAP_H

#include "csa36fx30.h"
//-----------------------------------------------
//电芯容量
#define C_Cbat_Level_Unit				0x2166		//电池常量	5000mAh	
#define C_Cbat_QChaLevel_Unit			0x10b3		

typedef struct{	
	
	uint8_t  QCBatCap;
	uint8_t  Bat_Full;
	uint16_t Cbat_Level_Unit;
	uint16_t Cbat_QChaLevel_Unit;
	uint8_t  BatCap_Value;
	
}TypeOfBatCap;

extern TypeOfBatCap BatteryCap;
//===============================================
//函数声明
//===============================================
extern void BSP_CBat_Deal(TypeOfBatCap* AP_BatCap,uint8_t UsbIn_Flag,uint16_t IbatCur);

#endif


