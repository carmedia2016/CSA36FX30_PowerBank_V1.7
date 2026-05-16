#ifndef __POWER_BANK_H
#define __POWER_BANK_H
#include "stdint.h"

//===============================================
//用户配置常数
//===============================================
#if K_Battery_Num2
//============================================
//2串电池电压数据:
//============================================
#define C_VbatLow_32V				0x0276		//电池电压6.3V
#define C_VbatLow_30V				0x0258		//电池电压6.0V

#define C_CV_Vol					0x0320		//充电恒压8.0V	
#endif

#if K_Battery_Num3
//============================================
//3串电池电压数据:
//============================================
#define C_VbatLow_32V				0x0174		//电池电压9.3V
#define C_VbatLow_30V				0x0168		//电池电压9.0V

#define C_CV_Vol					0x01e8		//充电恒压12.2V	
#endif

#if K_Battery_Num4
//============================================
//4串电池电压数据:
//============================================
#define C_VbatLow_32V				0x01ec			//电池电压12.3V
#define C_VbatLow_30V				0x01e0			//电池电压12.0V

#define C_CV_Vol					0x0288				//充电恒压16.2V	
#endif

//#define C_TypeC_SmallCur		9						//90mA
#define C_TypeC_SmallCur		13						//90mA
#define C_Charge_SmallCur		0x0019			//500mA
#define C_Charge_CapCur			0x0032			//1.0A	

extern uint8_t R_LedData_OK;

typedef struct{
	uint8_t VbatLow:	1;
	uint8_t LedData_OK:	1;
	
}TypeOfBat;

extern TypeOfBat Bat;

//===============================================
//函数声明
//===============================================
//void BSP_BatLow_Check(uint16_t VbatLow_30V,uint16_t VbatLow_32V);
//void BSP_I2C_InitCur(uint8_t TypeC_SmallCur);
//void BSP_SysMode_Control_Deal(uint8_t CHIPSEA_Vout5VH_I,uint8_t CHIPSEA_Vout5VH_E,uint8_t CHIPSEA_RATIO);
extern void BSP_SysMode_Control_Deal(void);
extern void BSP_SysMode_End_Deal(void);
extern void BSP_KeyShort_Deal(uint8_t INDET1);
//void BSP_ChargeVol_Deal(void);
//void BSP_Charge_Control(uint16_t CV_Vol,uint8_t Charge_CapCur,uint8_t CHIPSEA_Charge_SmallCur,uint8_t Charge_SmallCur);
//void BSP_Buck_Reset(void);

#endif

