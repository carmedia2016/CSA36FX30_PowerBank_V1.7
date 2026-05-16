
#include "global_define.h"



uint8_t  R_SysMode_OK;
uint8_t  R_SysMode_BK;
uint8_t  R_SysMode_BK2;
uint8_t  R_SC8812AInt_Status;
TypeOfBat Bat = {0};

void BSP_SysMode_Control_Deal(void);
void BSP_SysMode_End_Deal(void);
void BSP_KeyShort_Deal(uint8_t INDET1);

//===============================================
//系统模式入口处理函数 
//===============================================
void BSP_SysMode_Control_Deal(void)
{	
	R_SysMode_BK = R_SysMode_OK;
	if(R_SysMode_BK==C_DisChargeMode)
	{
		if(Bat.VbatLow)
			return;
		
		if(R_SysMode_Flag!=C_DisChargeMode)
		{
			GPIO_WriteBit(PT_PSW_EN,PIN_PSW_EN,Bit_SET);	//PSW输出：高	
			
			BSP_I2C_Boost_En();
			BSP_I2C_USB_AllOFF();
		}
	}

}

//===============================================
//系统模式出口处理函数
//===============================================
void BSP_SysMode_End_Deal(void)
{	
	R_SysMode_BK2 = R_SysMode_OK;
	
}

//===============================================
//单击处理函数
//===============================================
void BSP_KeyShort_Deal(uint8_t INDET1)
{	
	R_SC8812AInt_Status|= INDET1;
	AP_TypeCB.B_Break_Off_Step=1;
	BSP_I2C_USB_AllON();
}


