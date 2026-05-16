#ifndef __CHARGE_H
#define __CHARGE_H
#include "stdint.h"

#define C_Charge_ShortCur			0x01c6		//3.7A/0.3R/1V

#define C_Charge_Load1_ProCur		0x0195		//3.3A/0.3R/1V
#define C_Charge_Load2_ProCur		0x0195		//3.3A/0.3R/1V



//-----------------------------------------------
//µÁ—π±Í÷æ
#define M_QC5V_Flag			0
#define M_QC7V_Flag			1
#define M_QC9V_Flag			2
#define M_QC12V_Flag		3
#define M_QC15V_Flag		4
#define M_QC20V_Flag		5

typedef struct{
	uint8_t ChargeVol_OK:	1;
	uint8_t QChargeCap:		1;
	uint8_t Charge_Full:	1;
	uint8_t Buck_RDY:		1;
	uint8_t IbatLim_Deal:	1;
		
}TypeOfCharge;

extern TypeOfCharge Charge;
extern uint8_t R_ChargeCur_PDData,R_ChargeCur_Data,R_ChargeCur_DataBuff;
extern uint8_t	R_Charge_ShortCnt,R_Charge_ProCnt;

void BSP_PDCur_Deal(uint16_t PDCur);
void BSP_IPwm_Inc(void);
void BSP_Charge_Pro(void);
void BSP_Charge_Control(uint16_t CV_Vol,uint8_t Charge_CapCur,uint8_t CHIPSEA_Charge_SmallCur,uint8_t Charge_SmallCur);


#endif
