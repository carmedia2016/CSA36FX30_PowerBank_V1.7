#include "global_define.h"

uint8_t R_DisCharge_ShortCnt,R_DisCharge_IbusProCnt;
uint8_t R_DisCharge_SmallCurCnt,R_DisCharge_OutTime;
uint16_t R_Ibus_SmallCurL,R_Ibus_SmallCurL2,R_Ibus_SmallCurH;
uint8_t R_IntLoad1_En_Time;
uint8_t R_DisCharge_LimitCurCnt;
uint8_t R_VbatLow_Cnt=0,R_CbatLow_Cnt=0;
TypeOfDischarge Discharge = {0};


//===============================================
//电池低压检测
//===============================================
void BSP_BatLow_Check(uint16_t VbatLow_30V,uint16_t VbatLow_32V)
{
	if(Input.USBIN)
		return;

	if(R_SysMode_Flag==C_FirstOnMode)
		return;
	
	if(R_VbatVol_Value>VbatLow_32V)
	{
		R_VbatLow_Cnt=0;
		return;
	}
	else
	{
		if(R_VbatVol_Value>VbatLow_30V)
		{
			R_VbatLow_Cnt++;	
			if(R_VbatLow_Cnt<4)
				return;
			
			R_CbatLow_Cnt++;
			if(R_CbatLow_Cnt<5)
				return;
			
			R_CbatLow_Cnt=0;
			
			if(BatteryCap.BatCap_Value)
			{
			  BatteryCap.BatCap_Value--;
				return;
			}
		}	
		R_SysMode_OK = C_NullMode;
		BatteryCap.BatCap_Value = 0;
		Bat.VbatLow=1;
	}
}
//===============================================
//放电保护判断函数
//===============================================
void BSP_DisCharge_Protect_Jud(void)
{

	uint16_t ProCur=C_DisCharge_5V_ProCur;
	
	
	if(R_SysMode_Flag!=C_DisChargeMode)
		return;
		
#if K_Temp_Protect			
	#if K_Simulation	
	#else	
	if(!Temp.DischargeTemp_OK)
		return;
	#endif
#endif	
	
	if(StateFlag.Bits.DiscOutVol)
		return;
	
	if(!TimeFlag.Bits.First1S_OK)
		return;

	if((AP_QCOutA.HVOutput.B_SCPScan_OK)||(AP_QCOutA.HVOutput.B_VOOCScan_OK))
	{	
		if((ADC_Result.TypeA12V_FastCurrent>C_DisCharge_ShortCur)||(ADC_Result.TypeA5V_FastCurrent>C_DisCharge_ShortCur))
		{
			R_DisCharge_ShortCnt++;
			if(R_DisCharge_ShortCnt>=2)
				BSP_DisCharge_Protect_Deal();
		}
		else
			R_DisCharge_ShortCnt=0;
	
	}
	else
	{
		if((R_VbusVol_Value<C_LVPVol_4V)||(ADC_Result.TypeA12V_FastCurrent>C_DisCharge_ShortCur)||(ADC_Result.TypeA5V_FastCurrent>C_DisCharge_ShortCur))
		{
			R_DisCharge_ShortCnt++;
			if(R_DisCharge_ShortCnt>=2)
				BSP_DisCharge_Protect_Deal();
		}
		else
			R_DisCharge_ShortCnt=0;
	}
	
	if(AP_QCOutA.HVOutput.B_SCPScan_OK) ProCur=C_DisCharge_SCP_ProCur;
	if(AP_QCOutA.HVOutput.B_VOOCScan_OK) ProCur=C_DisCharge_VOOC_ProCur;
	if(VoltFlag==C_QC7V_Flag) ProCur=C_DisCharge_7V_ProCur;
	if(VoltFlag==C_QC9V_Flag) ProCur=C_DisCharge_9V_ProCur;	
	if(VoltFlag==C_QC12V_Flag) ProCur=C_DisCharge_12V_ProCur;
	if(VoltFlag==C_QC15V_Flag) ProCur=C_DisCharge_15V_ProCur;
	if(VoltFlag==C_QC20V_Flag) ProCur=C_DisCharge_20V_ProCur;
	
	if((R_IbusCur_Value>ProCur)||(ADC_Result.TypeA12V_SlideCurrent>C_DisCharge_Load1_ProCur)||(ADC_Result.TypeA5V_SlideCurrent>C_DisCharge_Load2_ProCur))
	{
		R_DisCharge_IbusProCnt++;	
		if(R_DisCharge_IbusProCnt>=250)
			BSP_DisCharge_Protect_Deal();
	}
	else 
		R_DisCharge_IbusProCnt=0;
}	

	
//===============================================
//放电保护处理函数
//===============================================
void BSP_DisCharge_Protect_Deal(void)
{
	//close vbus
	GPIO_WriteBit(GPIOB, GPIO_PinSource3, Bit_RESET);	
	BSP_I2C_Boost_Close();
	GPIO_WriteBit(GPIOB, GPIO_PinSource2, Bit_RESET);
	GPIO_WriteBit(PT_PSW_EN,PIN_PSW_EN,Bit_RESET);		//PSW输出：低

	BSP_VbusDisc_Deal();
	
	Input.PDBoost=0;	
	Input.Load1_IN = 0;
	Input.Load2_IN = 0;
	Discharge.LoadIn_Off=1;
	R_IntLoad1_En_Time=0;
	Temp.DischargeTemp_OK=1;

	R_SysMode_Flag=0;
	R_SysMode_OK = C_NullMode;
	R_SysMode_BK2 = C_NullMode;
	
	TimeFlag.Bits.Error_En=1;
	R_Error_Time=3;
	R_1sBranch = 0;
}

//===============================================
//放电小电流判断函数
//===============================================
void BSP_DisCharge_SmallCur(void)
{
	uint16_t Ibus_SmallCurL,Ibus_SmallCurH;
	
	if(R_SysMode_Flag!=C_DisChargeMode)
		return;
	
#if K_Temp_Protect			
	#if K_Simulation	
	#else	
	if(!Temp.DischargeTemp_OK)
		return;
	#endif
#endif
	
	Ibus_SmallCurH=R_Ibus_SmallCurH;	
	if(VoltFlag==C_QC9V_Flag)
		Ibus_SmallCurH +=1;	
	if(VoltFlag==C_QC12V_Flag)
		Ibus_SmallCurH +=2;	
	if(VoltFlag==C_QC15V_Flag)
		Ibus_SmallCurH +=3;
	if(VoltFlag==C_QC20V_Flag)
		Ibus_SmallCurH +=3;
	
	if(Discharge.Discharge_MinCur)
	{
		Ibus_SmallCurL=R_Ibus_SmallCurL2;
	
		if(VoltFlag==C_QC9V_Flag)
			Ibus_SmallCurL +=1;
		
		if(VoltFlag==C_QC12V_Flag)
			Ibus_SmallCurL +=2;
		
		if(VoltFlag==C_QC15V_Flag)
			Ibus_SmallCurL +=3;
		
		if(VoltFlag==C_QC20V_Flag)
			Ibus_SmallCurL +=3;
		if(Input.PDBoost)
		{
			Discharge.Discharge_MinCur=0;
			R_DisCharge_SmallCurCnt=0;
			R_DisCharge_OutTime=0;
			return;
		}
		else
		{	
			if((R_IbusCur_Value<Ibus_SmallCurL)&&(ADC_Result.TypeA5V_SlideCurrent<C_DisCharge_5VSmallCurL2))
				BSP_DisCharge_SmallCur_Deal();	
			else
			{
				if((R_IbusCur_Value>=Ibus_SmallCurH)||(ADC_Result.TypeA5V_SlideCurrent>=C_DisCharge_5VSmallCurH))
					Discharge.Discharge_MinCur=0;		
					R_DisCharge_SmallCurCnt=0;
					R_DisCharge_OutTime=0;
					return;
			}
		}
	}
	else
	{
		Ibus_SmallCurL=R_Ibus_SmallCurL;
	
		if(VoltFlag==C_QC9V_Flag)
			Ibus_SmallCurL +=1;
		
		if(VoltFlag==C_QC12V_Flag)
			Ibus_SmallCurL +=2;
		
		if(VoltFlag==C_QC15V_Flag)
			Ibus_SmallCurL +=3;
		
		if(VoltFlag==C_QC20V_Flag)
			Ibus_SmallCurL +=3;
		if(Input.PDBoost)
		{
			Discharge.Discharge_MinCur=0;
			R_DisCharge_SmallCurCnt=0;
			R_DisCharge_OutTime=0;
			return;
		}
		else
		{
			if((R_IbusCur_Value<Ibus_SmallCurL)&&(ADC_Result.TypeA5V_SlideCurrent<C_DisCharge_5VSmallCurL))
				BSP_DisCharge_SmallCur_Deal();	
			else
			{
				if((R_IbusCur_Value>=Ibus_SmallCurH)||(ADC_Result.TypeA5V_SlideCurrent>=C_DisCharge_5VSmallCurH))
					Discharge.Discharge_MinCur=0;			
					R_DisCharge_SmallCurCnt=0;
					R_DisCharge_OutTime=0;
					return;
			}
		}
	}
}
	
//===============================================
//放电小电流处理函数
//===============================================
void BSP_DisCharge_SmallCur_Deal(void)
{
	R_DisCharge_SmallCurCnt++;
	if(R_DisCharge_SmallCurCnt<C_DisCharge_SmallCurTime)
		return;
	
	Discharge.Discharge_MinCur=1;
	R_DisCharge_OutTime++;
	
	if(R_DisCharge_OutTime>=C_DisCharge_OutTime)
		R_SysMode_OK = C_NullMode;
}

//===============================================
//Vbus电压判断函数
//===============================================
void BSP_VbusJud(void)
{
	VoltFlag=0;

	if(R_VbusVol_Value>C_Vbus17V)
		VoltFlag=C_QC20V_Flag;
	else if(R_VbusVol_Value>C_Vbus13V)
		VoltFlag=C_QC15V_Flag;
	else if(R_VbusVol_Value>C_Vbus10V)
		VoltFlag=C_QC12V_Flag;
	else if(R_VbusVol_Value>C_Vbus8V)
		VoltFlag=C_QC9V_Flag;
	else if(R_VbusVol_Value>C_Vbus6V)
		VoltFlag=C_QC7V_Flag;
	else if(R_VbusVol_Value>C_Vbus2V)
	{
		VoltFlag=C_QC5V_Flag;
		AP_TypeCB.B_VBUS_Greater_Than_2V = 1;
	}
	else
	{
		AP_TypeCB.B_VBUS_Greater_Than_2V = 0;
	}
		
	
	if(VoltFlag>C_QC5V_Flag)
	{
		AP_QCOutA.HVInput.K_Vbus_HVFlag =1;
		if(R_SysMode_Flag==C_ChargeMode)
		{
			BSP_PDCur_Deal(AP_PDB.R_Source_Cap_Cur_Capacity);
			BSP_I2C_Buck_Vinreg();

			if(TimeFlag.Bits.First1S_OK)
			{
				R_ChargeCur_DataBuff=126;
				if(VoltFlag==C_QC7V_Flag)
					R_ChargeCur_DataBuff=104;
				if(VoltFlag==C_QC9V_Flag)
					R_ChargeCur_DataBuff=83;
				if(Input.MicroB)
					R_ChargeCur_DataBuff=82;				
				if(VoltFlag==C_QC12V_Flag)
					R_ChargeCur_DataBuff=62;
				if(VoltFlag==C_QC15V_Flag)
					R_ChargeCur_DataBuff=41;
				if(VoltFlag==C_QC20V_Flag)
					R_ChargeCur_DataBuff=20;
				if(AP_PDB.R_Source_Cap_Cur_Capacity)
					R_ChargeCur_DataBuff=R_ChargeCur_PDData;
				
#if K_Temp_Protect			
	#if K_Simulation	
	#else				
				if(!Temp.ChargeTemp_OK) 
					R_ChargeCur_DataBuff=41;
			
	#endif
#endif				
				
				
				if(!Charge.ChargeVol_OK)
				{
					GPIO_WriteBit(GPIOA,GPIO_PinSource2,Bit_SET);
					Charge.ChargeVol_OK=1;
					GPIO_WriteBit(GPIOA,GPIO_PinSource2,Bit_RESET);
				}
			}
		}
	}
	else
	{
		AP_QCOutA.HVInput.K_Vbus_HVFlag =0;
		if(R_SysMode_Flag==C_ChargeMode)
		{
			BSP_PDCur_Deal(AP_PDB.R_Source_Cap_Cur_Capacity);
			BSP_I2C_Buck_Vinreg();
	
			if(TimeFlag.Bits.First1S_OK)
			{
				R_ChargeCur_DataBuff=126;
				if(Input.MicroB)
					R_ChargeCur_DataBuff=82;
				if(AP_PDB.R_Source_Cap_Cur_Capacity)
					R_ChargeCur_DataBuff=R_ChargeCur_PDData;
				
#if K_Temp_Protect			
	#if K_Simulation	
	#else				
				if(!Temp.ChargeTemp_OK) 
					R_ChargeCur_DataBuff=41;
	#endif
#endif
				
				if(!Charge.ChargeVol_OK)
				{
					GPIO_WriteBit(GPIOA,GPIO_PinSource2,Bit_SET);
					Charge.ChargeVol_OK=1;
					GPIO_WriteBit(GPIOA,GPIO_PinSource2,Bit_RESET);
				}
			}
		}
	}
}


//===============================================
//负载重复唤醒处理函数
//===============================================
void BSP_LoadIn_Off_Deal(void)
{
	if(!Discharge.LoadIn_Off)
		return;
	
	R_IntLoad1_En_Time++;

	R_SC8812AInt_Status &= (~C_INDET1);
	R_SC8812AInt_Status &= (~C_INDET2);

	if(R_IntLoad1_En_Time>20)
		Discharge.LoadIn_Off=0;
}

//===============================================
//放电功率限制函数
//===============================================
#if K_PowerLim
void BSP_DisCharge_PowerLim(void)
{
	if(R_SysMode_Flag!=C_DisChargeMode)
		return;
	
	if(!TimeFlag.Bits.First1S_OK)
		return;
	
	//-------------------------------------------
	//电流判断	
	if(Input.PDBoost)
	{
		if(ADC_Result.TypeA5V_SlideCurrent<C_DisCharge_LimitCurL)
			BSP_DisCharge_LimitCur_Deal();	
		else
		{
			if(ADC_Result.TypeA5V_SlideCurrent>=C_DisCharge_LimitCurH)
			{
				if(!Discharge.Power_Limit)
				{
					Discharge.Power_Limit=1;
					if(B_DFP_Done)
					{	

						AP_PDB.Upper_Source_Cap[0] = C_SourceCapL_Data0;
						AP_PDB.Upper_Source_Cap[1] = C_SourceCapL_Data1;
						AP_PDB.Upper_Source_Cap[2] = C_SourceCapL_Data2;
						AP_PDB.Upper_Source_Cap[3] = C_SourceCapL_Data3;
						AP_PDB.Upper_Source_Cap[4] = C_SourceCapL_Data4;	
						AP_PDB.Upper_Source_Cap[5] = C_SourceCapH_PPS1;
						AP_PDB.Upper_Source_Cap[6] = C_SourceCapH_PPS2;	
						
						AP_PDB.Upper_Source_Cap_Count = C_SourceCapH_Cnt;
						
						AP_PDB.Upper_PPS_PDO_Place = C_SourceCapH_PPS_Place;
						
						AP_TypeCB.B_Break_Off_Step=1;
					}
				}	
			}	
			R_DisCharge_LimitCurCnt=0;
			return;
		}
	}
	else
	{
		if(ADC_Result.TypeA5V_SlideCurrent<C_DisCharge_LimitCurL)
			BSP_DisCharge_LimitCur_Deal();	
		else
		{
			if(ADC_Result.TypeA5V_SlideCurrent>=C_DisCharge_LimitCurH)
			{
				if(!Discharge.Power_Limit)
				{
					Discharge.Power_Limit=1;
					if(B_DFP_Done)
					{	
						AP_PDB.Upper_Source_Cap[0] = C_SourceCapL_Data0;
						AP_PDB.Upper_Source_Cap[1] = C_SourceCapL_Data1;
						AP_PDB.Upper_Source_Cap[2] = C_SourceCapL_Data2;
						AP_PDB.Upper_Source_Cap[3] = C_SourceCapL_Data3;
						AP_PDB.Upper_Source_Cap[4] = C_SourceCapL_Data4;	
						AP_PDB.Upper_Source_Cap[5] = C_SourceCapH_PPS1;
						AP_PDB.Upper_Source_Cap[6] = C_SourceCapH_PPS2;	
						
						AP_PDB.Upper_Source_Cap_Count = C_SourceCapH_Cnt;
						
						AP_PDB.Upper_PPS_PDO_Place = C_SourceCapH_PPS_Place;
						
						AP_TypeCB.B_Break_Off_Step=1;
					}
				}	
			}	
			R_DisCharge_LimitCurCnt=0;
			return;
		}
	}
}
#endif

//===============================================
//放电功率限制处理函数
//===============================================
#if K_PowerLim
void BSP_DisCharge_LimitCur_Deal(void)
{
	R_DisCharge_LimitCurCnt++;
	if(R_DisCharge_LimitCurCnt<5)
		return;
	
	if(Discharge.Power_Limit)
	{
		Discharge.Power_Limit=0;
		if(B_DFP_Done)
		{	
			AP_PDB.Upper_Source_Cap[0] = 0x080190f0;
			AP_PDB.Upper_Source_Cap[1] = 0x0002d12c;
			AP_PDB.Upper_Source_Cap[2] = 0x0003c12c;
			AP_PDB.Upper_Source_Cap[3] = 0x0004b12c;
			AP_PDB.Upper_Source_Cap[4] = 0x000640E1;	//20.0V/2.25A
//			PD_Parameter_Structure.Upper_Source_Cap[4] = 0x00064145;	//20.0V/3.25A
			AP_PDB.Upper_Source_Cap[5] = 0xc1401e3c;
			
			AP_PDB.Upper_Source_Cap_Count = 5;
			AP_PDB.Upper_PPS_PDO_Place = 7;
			
			AP_TypeCB.B_Break_Off_Step=1;
		}
	}	
}
#endif













