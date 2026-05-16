#ifndef __SC8812A_QC_H
#define __SC8812A_QC_H
#include "stdint.h"
#include "i2c.h"
//-----------------------------------------------
//SC8812A的QC输入用户配置
#define C_QC20Vol		2						//1:5V  2:9V  3:12V
#define	C_QC30_En		1						

#define C_QC30VolL		0x0160			//8.8V:(8800mV/25)
#define C_QC30VolH		0x0170			//9.2V:(9200mV/25)

//-----------------------------------------------
//电压标志
#define C_QC5V_Flag			0
#define C_QC7V_Flag			1
#define C_QC9V_Flag			2
#define C_QC12V_Flag		3
#define C_QC15V_Flag		4
#define C_QC20V_Flag		5

typedef struct{
	uint8_t R_QC20Vol;
	uint8_t R_QC30_En;
	uint16_t R_QC30VolL;
	uint16_t R_QC30VolH;
}QCExParam_TypeDef;

void QC1Status_Init(void);
void QC1Status_Reset(void);
void QC1IN_Scan(void);
void setQCExParam(QCExParam_TypeDef * param);
extern uint8_t  VoltFlag;
extern uint16_t R_VbusVol_Value;

#endif

