#include "global_define.h"


TypeOfCharge Charge = {0};
uint8_t R_ChargeCur_PDData,R_ChargeCur_Data,R_ChargeCur_DataBuff;
uint8_t	R_Charge_ShortCnt,R_Charge_ProCnt;
uint8_t R_Charge_SmallCur_Time=0;

//===============================================
//充电电流加大
//===============================================
void BSP_IPwm_Inc(void)
{
	if(R_SysMode_Flag!=C_ChargeMode)
		return;
	
	if(!Charge.ChargeVol_OK)
		return;
	
	if(R_ChargeCur_Data<R_ChargeCur_DataBuff)
	{
		R_ChargeCur_Data++;
		BSP_I2C_ChargeCur_Control(R_ChargeCur_Data);
	}
	else
	{
		if(R_ChargeCur_Data>=(R_ChargeCur_DataBuff+1))
		{
			R_ChargeCur_Data--;
			BSP_I2C_ChargeCur_Control(R_ChargeCur_Data);
		}
	}
}

//===============================================
//充电电流处理
//===============================================
void BSP_PDCur_Deal(uint16_t PDCur)
{
	if(!B_UFP_Done)
		return;
	
	if(PDCur)
	{
		PDCur=(PDCur*5)/12;
	
		switch(VoltFlag)
		{
			case  M_QC5V_Flag:
				if(PDCur>126)
					PDCur=126;
				R_ChargeCur_PDData=PDCur;
				break;
			
			case  M_QC9V_Flag:
				if(PDCur>126)
					PDCur=126;
				R_ChargeCur_PDData=PDCur;
				break;
			
			case  M_QC12V_Flag:
				if(PDCur>126)
					PDCur=126;
				R_ChargeCur_PDData=PDCur;
				break;
			
			case  M_QC15V_Flag:
				if(PDCur>126)
					PDCur=126;
				R_ChargeCur_PDData=PDCur;
				break;
			
			case  M_QC20V_Flag:
				if(PDCur>94)
					PDCur=94;
				R_ChargeCur_PDData=PDCur;
				break;
			
			default:
				break;
		}
	}
}

//===============================================
//充电保护函数
//===============================================
void BSP_Charge_Pro(void)
{
	if(R_SysMode_Flag!=C_ChargeMode)
		return;
	
	if(!TimeFlag.Bits.First1S_OK)
		return;	
	
	
	if((ADC_Result.TypeA12V_FastCurrent>C_Charge_ShortCur)||(ADC_Result.TypeA5V_FastCurrent>C_Charge_ShortCur))
	{
		R_Charge_ShortCnt++;
		if(R_Charge_ShortCnt>=2)
		{
			GPIO_WriteBit(GPIOB, GPIO_PinSource2, Bit_RESET);
			GPIO_WriteBit(PT_PSW_EN,PIN_PSW_EN,Bit_RESET);	//PSW输出：0	
		}
	}
	else
		R_Charge_ShortCnt=0;
	
	if((ADC_Result.TypeA12V_SlideCurrent>C_Charge_Load1_ProCur)||(ADC_Result.TypeA5V_SlideCurrent>C_Charge_Load2_ProCur))
	{
		R_Charge_ProCnt++;	
		if(R_Charge_ProCnt>=250)
		{
			GPIO_WriteBit(GPIOB, GPIO_PinSource2, Bit_RESET);
			GPIO_WriteBit(PT_PSW_EN,PIN_PSW_EN,Bit_RESET);	//PSW输出：0	
		}
	}
	else 
		R_Charge_ProCnt=0;	
}



//===============================================
//充电控制函数
//===============================================
void BSP_Charge_Control(uint16_t CV_Vol,uint8_t Charge_CapCur,uint8_t CHIPSEA_Charge_SmallCur,uint8_t Charge_SmallCur)
{
	if(R_SysMode_Flag!=C_ChargeMode)
		return;
	
	if(!TimeFlag.Bits.First1S_OK)
		return;
	
	BatteryCap.QCBatCap = 0;
	
 if(BatteryCap.BatCap_Value > 80)
	{
		if(R_IbatCur_Value<Charge_CapCur)
		{
			BatteryCap.QCBatCap = 1;
			BSP_I2C_WriteReg(0x06,CHIPSEA_Charge_SmallCur);		//限制IBAT=3A(Max)
		}
	}
	
	if(R_VbatVol_Value<CV_Vol)
		return;
	
	if(R_IbatCur_Value>=Charge_SmallCur)
		R_Charge_SmallCurCnt=0;
	else
	{
		R_Charge_SmallCurCnt++;
		if(R_Charge_SmallCurCnt<40)
			return;
		
		R_Charge_SmallCur_Time++;
		if(R_Charge_SmallCur_Time<60)
			return;
		
		R_Charge_SmallCur_Time=0;
		
	 if(BatteryCap.BatCap_Value < 99)
		 BatteryCap.BatCap_Value++;
		else
		{
			BatteryCap.BatCap_Value = 100;
			BatteryCap.Bat_Full = 1;
		}
	}
}









