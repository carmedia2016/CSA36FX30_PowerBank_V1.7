#ifndef __DISCHARGE_H
#define __DISCHARGE_H
#include "stdint.h"

extern uint8_t  VoltFlag;
extern uint8_t R_DisCharge_ShortCnt,R_DisCharge_IbusProCnt;
extern uint16_t R_Ibus_SmallCurL,R_Ibus_SmallCurL2,R_Ibus_SmallCurH;
extern uint8_t R_DisCharge_SmallCurCnt,R_DisCharge_OutTime;
extern uint8_t R_IntLoad1_En_Time;

typedef struct{
	uint8_t Discharge_MinCur:		1;
	uint8_t Discharge_MinCurVref:	1;
	uint8_t LoadIn_Off:				1;
	uint8_t Power_Limit:			1;
		
}TypeOfDischarge;

extern TypeOfDischarge Discharge;



//===============================================
//常数定义
//===============================================
//-----------------------------------------------
//短路过流值
#define C_LVPVol_4V						0x00a8
#define C_DisCharge_ShortCur			0x01c6		//3.7A/0.3R/1V

#define C_DisCharge_5V_ProCur			0x0168		//3.6A    /*0x0118:2.8A    0x00f0:2.4A    0x0168:3.6A    0x014a:3.3A    0x00c8:2.0A
#define C_DisCharge_7V_ProCur			0x0168		//3.6A
#define C_DisCharge_9V_ProCur			0x0168		//3.6A
#define C_DisCharge_12V_ProCur			0x0168		//3.6A
#define C_DisCharge_15V_ProCur			0x0168		//3.6A
#define C_DisCharge_20V_ProCur			0x0118		//2.8A
#define C_DisCharge_SCP_ProCur			0x0226		//5.5A
#define C_DisCharge_VOOC_ProCur			0x01f4		//5.0A

#define C_DisCharge_Load1_ProCur		0x0195		//3.3A/0.3R/1V
#define C_DisCharge_Load2_ProCur		0x0195		//3.3A/0.3R/1V

#define C_DisCharge_LimitCurL			0x0024		//0.3A/0.3R/1V
#define C_DisCharge_LimitCurH			0x003d		//0.5A/0.3R/1V


////-----------------------------------------------
////电压标志
//#define C_QC5V_Flag			0
//#define C_QC7V_Flag			1
//#define C_QC9V_Flag			2
//#define C_QC12V_Flag		3
//#define C_QC15V_Flag		4
//#define C_QC20V_Flag		5

//-----------------------------------------------
//电压档位
#define C_Vbus2V			0x0064
#define C_Vbus6V			0x0104
#define C_Vbus8V			0x0140
#define C_Vbus10V			0x01a4
#define C_Vbus13V			0x021c
#define C_Vbus17V			0x02bc

//-----------------------------------------------
//放电小电流值
#define C_DisCharge_QCSmallCurL			0x0005
#define C_DisCharge_QCSmallCurL2		0x0007
#define C_DisCharge_QCSmallCurH			0x0009

#define C_DisCharge_5VSmallCurL			0x0005
#define C_DisCharge_5VSmallCurL2		0x0007
#define C_DisCharge_5VSmallCurH			0x0009

//#define C_DisCharge_SmallCurTime		0x001e
//#define C_DisCharge_OutTime				0x00f0
#define C_DisCharge_SmallCurTime		0x0005
#define C_DisCharge_OutTime				0x001a

//===============================================
//函数声明
//===============================================
void BSP_DisCharge_Protect_Jud(void);
void BSP_DisCharge_Protect_Deal(void);
void BSP_DisCharge_SmallCur(void);
void BSP_DisCharge_SmallCur_Deal(void);
void BSP_VbusJud(void);
void BSP_LoadIn_Off_Deal(void);
void BSP_DisCharge_PowerLim(void);
void BSP_DisCharge_LimitCur_Deal(void);
void BSP_BatLow_Check(uint16_t VbatLow_30V,uint16_t VbatLow_32V);

#endif


