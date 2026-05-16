#include "global_define.h"

TypeOfTemp Temp = {0};


//===============================================
//温度保护控制函数
//===============================================
#if K_Temp_Protect			
	#if K_Simulation	
	#else
void BSP_Temp_Control(void)
{	
	//===========================================
	//判断热敏电阻是否接入
	if(ADC_Result.NTC_Slide>=C_Temp_InOut_Pro)
	{
		Temp.Temp_IN=0;
		R_SysMode_OK = C_NullMode;
		TimeFlag.Bits.Error_En=1;
		R_Error_Time=5;
		R_1sBranch = 0;
		return;
	}
	else
		Temp.Temp_IN=1;
	
	if(!TimeFlag.Bits.First1S_OK)
		return;

	if((!Temp.ChargeTemp_OK)||(!Temp.DischargeTemp_OK))
		R_Error_Time=5;
		
	if(R_SysMode_Flag==C_ChargeMode)
	{
		if(Temp.ChargeTemp_OK)
		{
			if((ADC_Result.NTC_Slide < C_TempH_Charge_Off_Pro)||(ADC_Result.NTC_Slide >= C_TempL_Charge_Off_Pro))
				BSP_Charge_TempNG();
		}
		else
		{
			if((ADC_Result.NTC_Slide >= C_TempH_Charge_On_Pro)&&(ADC_Result.NTC_Slide < C_TempL_Charge_On_Pro))
				Temp.ChargeTemp_OK=1;
		}
	}
	else
	{
		if(Temp.DischargeTemp_OK)
		{
			if((ADC_Result.NTC_Slide < C_TempH_DisCharge_Off_Pro)||(ADC_Result.NTC_Slide >= C_TempL_DisCharge_Off_Pro))
				BSP_Discharge_TempNG();
		}
		else
		{
			if((ADC_Result.NTC_Slide >= C_TempH_DisCharge_On_Pro)&&(ADC_Result.NTC_Slide < C_TempL_DisCharge_On_Pro))
				BSP_Discharge_TempOK();
		}
	}

}
	#endif
#endif

//===============================================
//充电温度NG
//===============================================
void BSP_Charge_TempNG(void)
{	
	Temp.ChargeTemp_OK=0;
	TimeFlag.Bits.Error_En=1;
	R_Error_Time=5;
	R_1sBranch = 0;
}

//===============================================
//放电温度NG
//===============================================
void BSP_Discharge_TempNG(void)
{	
	Temp.DischargeTemp_OK=0;
	
	GPIO_WriteBit(GPIOB, GPIO_PinSource3, Bit_RESET);	
	if(B_DFP_Done)
		AP_TypeCB.B_Break_Off_Step=1;
	BSP_I2C_USB_AllOFF();
	BSP_I2C_Boost_Close();
	GPIO_WriteBit(GPIOB, GPIO_PinSource2, Bit_RESET);
	GPIO_WriteBit(PT_PSW_EN,PIN_PSW_EN,Bit_RESET);		//PSW输出：低
	R_DisCharge_SmallCurCnt=0;
	R_DisCharge_OutTime=0;
	TimeFlag.Bits.Error_En=1;
	R_Error_Time=5;
	R_1sBranch = 0;
}

//===============================================
//放电温度OK
//===============================================
void BSP_Discharge_TempOK(void)
{	
	Temp.DischargeTemp_OK=1;
	
	GPIO_WriteBit(PT_PSW_EN,PIN_PSW_EN,Bit_SET);	//PSW输出：高	
	BSP_I2C_Boost_En();
	TimeFlag.Bits.First1S_OK=0;
	R_1sBranch = 0;
	
	if(Input.Load1_IN)
		BSP_I2C_USB_En();
}


