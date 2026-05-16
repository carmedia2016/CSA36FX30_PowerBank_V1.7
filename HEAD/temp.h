#ifndef __TEMP_H
#define __TEMP_H

/*
//--------------------------------------------
//充电保护2.0V	LDO4.4V
//--------------------------------------------
//热敏电阻有无判断
#define C_Temp_InOut_Pro			0x0ff0			
	
//--------------------------------------------
//充电高温保护温度
#define C_TempH_Charge_Off_Pro		0x00e3		//65度 2.59K  

//--------------------------------------------
//解除充电高温保护温度
#define C_TempH_Charge_On_Pro		0x0133		//55度  3.538K

//--------------------------------------------
//充电低温保护温度
#define C_TempL_Charge_Off_Pro		0x0a7d		//-10度  42.45K

//--------------------------------------------
//解除充电低温保护温度
#define C_TempL_Charge_On_Pro		0x078b		//0度  27.28K

//--------------------------------------------
//放电保护
//--------------------------------------------
//放电高温保护温度
#define C_TempH_DisCharge_Off_Pro	0x00aa		//75度  1.9254K

//--------------------------------------------
//解除放电高温保护温度
#define C_TempH_DisCharge_On_Pro	0x00e3		//65度  2.59K

//--------------------------------------------
//放电低温保护温度
#define C_TempL_DisCharge_Off_Pro	0x0e37		//-20度  67.74K

//--------------------------------------------
//解除放电低温保护温度
#define C_TempL_DisCharge_On_Pro	0x0a7d		//-10度	42.45K 
*/

/*
//--------------------------------------------
//充电保护2.0V	LDO5.0V
//--------------------------------------------
//热敏电阻有无判断
#define C_Temp_InOut_Pro			0x0ff0			
	
//--------------------------------------------
//充电高温保护温度
#define C_TempH_Charge_Off_Pro		0x0199		//50度 4.161K   

//--------------------------------------------
//解除充电高温保护温度
#define C_TempH_Charge_On_Pro		0x0233		//40度  5.828K

//--------------------------------------------
//充电低温保护温度
#define C_TempL_Charge_Off_Pro		0x0a21		//-5度  33.9228K

//--------------------------------------------
//解除充电低温保护温度
#define C_TempL_Charge_On_Pro		0x073b		//5度  22.0708K

//--------------------------------------------
//放电保护
//--------------------------------------------
//放电高温保护温度
#define C_TempH_DisCharge_Off_Pro	0x0102		//65度  2.59K

//--------------------------------------------
//解除放电高温保护温度
#define C_TempH_DisCharge_On_Pro	0x015d		//55度  3.538K

//--------------------------------------------
//放电低温保护温度
#define C_TempL_DisCharge_Off_Pro	0x0beb		//-10度  42.45K

//--------------------------------------------
//解除放电低温保护温度
#define C_TempL_DisCharge_On_Pro	0x0a892		//0度	27.28K 
*/


//--------------------------------------------
//充电保护2.0V	LDO3.3V
//--------------------------------------------
//热敏电阻有无判断
#define C_Temp_InOut_Pro			0x0ff0			
	
//--------------------------------------------
//充电高温保护温度
#define C_TempH_Charge_Off_Pro		0x010d		//50度 4.161K   

//--------------------------------------------
//解除充电高温保护温度
#define C_TempH_Charge_On_Pro		0x0174		//40度  5.828K

//--------------------------------------------
//充电低温保护温度
#define C_TempL_Charge_Off_Pro		0x06af		//-5度  33.9228K

//--------------------------------------------
//解除充电低温保护温度
#define C_TempL_Charge_On_Pro		0x04c5		//5度  22.0708K

//--------------------------------------------
//放电保护
//--------------------------------------------
//放电高温保护温度
#define C_TempH_DisCharge_Off_Pro	0x00aa		//65度  2.59K

//--------------------------------------------
//解除放电高温保护温度
#define C_TempH_DisCharge_On_Pro	0x00e6		//55度  3.538K

//--------------------------------------------
//放电低温保护温度
#define C_TempL_DisCharge_Off_Pro	0x07dd		//-10度  42.45K

//--------------------------------------------
//解除放电低温保护温度
#define C_TempL_DisCharge_On_Pro	0x05a8		//0度	27.28K 

typedef struct{
	uint8_t Temp_IN:				1;
	uint8_t DischargeTemp_OK:		1;
	uint8_t DischargeTemp_High:		1;
	uint8_t DischargeTemp_Low:		1;
	uint8_t ChargeTemp_OK:			1;
	uint8_t ChargeTemp_High:		1;
	uint8_t ChargeTemp_Low:			1;
	
	
}TypeOfTemp;

extern TypeOfTemp Temp;



void BSP_Temp_Control(void);
void BSP_Charge_TempNG(void);
void BSP_Discharge_TempNG(void);
void BSP_Discharge_TempOK(void);

#endif
