#include "global_define.h"

uint8_t R_Charge_SmallCurCnt;

//===============================================
//系统模式相关变量
uint8_t  R_SysMode_Flag;

//===============================================
//系统模式入口控制函数
//===============================================
void BSP_SysMode_Control(void)
{
	if(R_SysMode_OK==R_SysMode_BK)
	{
		switch(R_SysMode_BK)
		{
			case  0:
			case  M_NullMode:
				if(R_SysMode_Flag!=C_NullMode)
				{
					R_SysMode_Flag=C_NullMode;
					Discharge.Discharge_MinCurVref=0;
				}
				break;
		
			case  M_ChargeMode:
				if(R_SysMode_Flag!=C_ChargeMode)
				{
					R_SysMode_Flag=C_ChargeMode;
					R_Charge_SmallCurCnt=0;
					R_ChargeCur_Data=0;
					Charge.ChargeVol_OK=0;
					Input.Charge_Renew=0;
					BatteryCap.Bat_Full = 0;
					Charge.Buck_RDY=0;
					Charge.IbatLim_Deal=0;
					
					R_Charge_ShortCnt=0;
					R_Charge_ProCnt=0;	
					
					GPIO_WriteBit(GPIOB, GPIO_PinSource2, Bit_SET);
					GPIO_WriteBit(PT_PSW_EN,PIN_PSW_EN,Bit_SET);	//PSW输出：高	
					
					//===================================
					//QC输入
					//===================================
					//-----------------------------------
					//D+/D-悬空
					if(Input.TypeC)
					{
						AP_QCOutA.HVInput.K_HVScan_EN =1;
						AP_QCOutA.HVInput.K_HVScan_DIR = C_HVCharge;
						HV_Control(&AP_QCOutA);	
					}
					else if(Input.MicroB)
					{
#if K_QC1Input_Control							
						QC1Status_Reset();
#endif						
					}					
					
					if(Input.MicroB)
						BSP_I2C_MICRO_ON();
					
					if(Input.TypeC)
						GPIO_WriteBit(GPIOB, GPIO_PinSource3, Bit_SET);
					R_ChargeCur_Data = C_CHIPSEA_ChargeCur_Init;
					BSP_I2C_Buck_En();
					
					TimeFlag.Bits.First1S_OK=0;
					R_1sBranch = 0;
					
				}
				break;

			case M_DisChargeMode:
				if(Bat.VbatLow)
				{
					R_SysMode_Flag=0;
					R_SysMode_OK = C_NullMode;
					R_SysMode_BK2 = C_NullMode;
					
					TimeFlag.Bits.Error_En=1;
					R_Error_Time=3;
					R_1sBranch = 0;
					break;
				}
			
				if(R_SysMode_Flag!=C_DisChargeMode)
				{
					R_SysMode_Flag=C_DisChargeMode;
					R_DisCharge_SmallCurCnt=0;
					R_DisCharge_OutTime=0;
					Discharge.Discharge_MinCur=0;
					
					TimeFlag.Bits.First1S_OK=0;
					R_1sBranch = 0;
					R_DisCharge_ShortCnt=0;
					R_DisCharge_IbusProCnt=0;
					
					if(!Discharge.Discharge_MinCurVref)
					{
						BSP_I2C_InitCur();
						Discharge.Discharge_MinCurVref=1;
					}
					
					R_SC8812AInt_Status &= (~C_INDET1);
	
					if(Input.PDBoost)
					{
						if(Input.Load1_IN)
							StateFlag.Bits.OutPut_Reset=1;
						GPIO_WriteBit(GPIOB, GPIO_PinSource3, Bit_SET);		//open vbus
					}
					else
					{
						if(Input.Load1_IN)
							BSP_I2C_USB_ON();
					}
				}
				break;

			case M_FirstOnMode:
				R_SysMode_OK = C_NullMode;
				break;

			default:
				break;
		}

	}
	else
	{
		BSP_SysMode_Control_Deal();
	}
}

//===============================================
//系统模式出口控制函数
//===============================================
void BSP_SysMode_End(void)
{
	
	if(R_SysMode_OK!=R_SysMode_BK2)
	{
		switch(R_SysMode_BK2)
		{
			case  M_NullMode:
				R_SysMode_Flag=0;
				break;
		
			case  M_ChargeMode:
				R_SysMode_Flag=0;
			
				BSP_I2C_Buck_Close();
				BSP_I2C_MICRO_OFF();
                BatteryCap.Bat_Full = 0;			
				Charge.ChargeVol_OK=0;
				Input.Charge_Renew=0;
				Temp.ChargeTemp_OK=1;
			
				GPIO_WriteBit(GPIOB, GPIO_PinSource2, Bit_RESET);
				GPIO_WriteBit(PT_PSW_EN,PIN_PSW_EN,Bit_RESET);	//PSW输出：高	
		
				AP_QCOutA.HVInput.K_HVScan_EN =0;
				AP_QCOutA.HVInput.K_HVScan_DIR = C_HVCharge;
				HV_Control(&AP_QCOutA);		
				AP_QCOutA.HVInput.K_HVScan_EN =1;
				AP_QCOutA.HVInput.K_HVScan_DIR = C_HVDisCharge;
				HV_Control(&AP_QCOutA);		
			
#if K_QC1Input_Control				
				QC1Status_Init();
#endif	
				break;

			case M_DisChargeMode:
				R_SysMode_Flag=0;
			
				BSP_I2C_Boost_Close();
				//close OE2
				GPIO_WriteBit(GPIOB, GPIO_PinSource2, Bit_RESET);	
				GPIO_WriteBit(PT_PSW_EN,PIN_PSW_EN,Bit_RESET);		//PSW输出：低
				
				//close vbus
				GPIO_WriteBit(GPIOB, GPIO_PinSource3, Bit_RESET);	
				Input.PDBoost=0;	
			
				BSP_VbusDisc_Deal();
			
				Input.Load1_IN = 0;
				Input.Load2_IN = 0;
				Discharge.LoadIn_Off=1;
			    Key.ShortPress_Flag = 0;
				R_IntLoad1_En_Time=0;
				Temp.DischargeTemp_OK=1;
			
				AP_PDB.Upper_Source_Cap[0] = C_SourceCapH_Data0;
				AP_PDB.Upper_Source_Cap[1] = C_SourceCapH_Data1;
				AP_PDB.Upper_Source_Cap[2] = C_SourceCapH_Data2;
				AP_PDB.Upper_Source_Cap[3] = C_SourceCapH_Data3;
				AP_PDB.Upper_Source_Cap[4] = C_SourceCapH_Data4;	
				AP_PDB.Upper_Source_Cap[5] = C_SourceCapH_PPS1;
				AP_PDB.Upper_Source_Cap[6] = C_SourceCapH_PPS2;	
				
				AP_PDB.Upper_Source_Cap_Count = C_SourceCapH_Cnt;
				
				AP_PDB.Upper_PPS_PDO_Place = C_SourceCapH_PPS_Place;
			
				break;

			case M_FirstOnMode:
				R_SysMode_Flag=0;
				break;

			default:
				break;
		}
		BSP_SysMode_End_Deal();
	}
}




