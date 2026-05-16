#include "global_define.h"

const uint16_t Vbat_Tab[] = {
								C_Normal_VBat_Level21,C_Normal_VBat_Level20,C_Normal_VBat_Level19,C_Normal_VBat_Level18,C_Normal_VBat_Level17,C_Normal_VBat_Level16,
								C_Normal_VBat_Level15,C_Normal_VBat_Level14,C_Normal_VBat_Level13,C_Normal_VBat_Level12,C_Normal_VBat_Level11,
								C_Normal_VBat_Level10,C_Normal_VBat_Level9,C_Normal_VBat_Level8,C_Normal_VBat_Level7,C_Normal_VBat_Level6,
								C_Normal_VBat_Level5,C_Normal_VBat_Level4,C_Normal_VBat_Level3,C_Normal_VBat_Level2,C_Normal_VBat_Level1
							};

const uint8_t VbatDisP_Tab[] = 	{
									99,95,90,85,80,
									75,70,65,60,55,
									50,45,40,35,30,
									25,20,15,10,5,
									1,0
								};													
													
uint8_t R_LedData_DisP=0;						

//===============================================
//电池电压判断
//===============================================
void BSP_VBat_Jud(void)
{
	uint8_t i,R_LedData;
	
	for(i=0;i<sizeof(Vbat_Tab);i++)
	{	
		if(R_VbatVol_Value>=Vbat_Tab[i])
			break;	
	}
	
	if(i>=sizeof(Vbat_Tab))
		i++;
	
	R_LedData = VbatDisP_Tab[i];
	
	if(BatteryCap.BatCap_Value)
		return;
	if(Bat.LedData_OK)
		return;
	
	Bat.LedData_OK =1;
	BatteryCap.BatCap_Value =R_LedData;
}

//===============================================
//电池容量转LED
//===============================================
void BSP_CBat_LED(void)
{
	if(BatteryCap.BatCap_Value >99)
		R_LedData_DisP=6;
	if(BatteryCap.BatCap_Value >76)
		R_LedData_DisP=5;
	else if(BatteryCap.BatCap_Value >51)
		R_LedData_DisP=4;
	else if(BatteryCap.BatCap_Value >26)
		R_LedData_DisP=3;
	else if(BatteryCap.BatCap_Value >6)
		R_LedData_DisP=2;
	else
		R_LedData_DisP=1;
}



