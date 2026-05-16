
#include "global_define.h"

TypeOfInput Input = {0};
uint8_t R_USB_SmallCurCnt=0;

//===============================================
//MicroB¼ì²â
//===============================================
void MicroB_Scan(uint8_t status)
{
	if(status & C_AC_OK)
	{
		if(Charge.ChargeVol_OK)
		{
			if(TimeFlag.Bits.First1S_OK)
			{
				if((R_VbusVol_Value<C_USBVol_4V5)&&(R_IbusCur_Value<C_USBCur))
				{
					R_USB_SmallCurCnt++;
					if(R_USB_SmallCurCnt>2)
					{	
						if(Input.Charge_Renew)
						{
							Input.Charge_Renew=0;		
							R_ChargeCur_Data = C_CHIPSEA_ChargeCur_Init;
							BSP_I2C_Buck_En();
						}

						if(Input.USBIN)//No USB input first
						{
							if(Input.MicroB)
							{
								Input.MicroB = RESET;
								BSP_I2C_MICRO_OFF();
								
								Input.USBIN = RESET;
								R_SysMode_OK = C_NullMode;
							}
						}			
					}
				}
				else
				{
					R_USB_SmallCurCnt=0;
				}	
			}
		}
		
		if(Input.TypeC)
		{
			//-----------------------------------
			//D+/D-Ðü¿Õ
#if K_QC1Input_Control				
			QC1Status_Init();
#endif				
			Input.Charge_Renew=1;
			return;
		}
		if(Input.USBIN == RESET)
		{
			Input.USBIN = SET;
			Input.MicroB = SET;
			R_SysMode_OK = C_ChargeMode;
		}
		Bat.VbatLow=0;
	}
	else
	{
		if(Input.Charge_Renew)
		{
			Input.Charge_Renew=0;	
			R_ChargeCur_Data = C_CHIPSEA_ChargeCur_Init;			
			BSP_I2C_Buck_En();
		}

		if(Input.USBIN)//No USB input first
		{
			if(Input.MicroB)
			{
				Input.MicroB = RESET;
				BSP_I2C_MICRO_OFF();
				
				Input.USBIN = RESET;
				R_SysMode_OK = C_NullMode;
			}
		}		
	}
}

void TypeC_Scan(void)
{
	if(B_UFP_Done)
	{
		if(Input.MicroB)
		{
			Input.MicroB = RESET;
			Input.USBIN = RESET;
			
			//open vbus
			GPIO_WriteBit(GPIOB, GPIO_PinSource3, Bit_SET);	
		}
		if(Input.USBIN == RESET)
		{
			Input.USBIN = SET;
			Input.TypeC = SET;
			R_SysMode_OK = C_ChargeMode;
		}
		Bat.VbatLow=0;
	}
	else
	{
		if(Input.USBIN)//No USB input first
		{
			if(Input.TypeC)
			{
				Input.TypeC = RESET;
				Input.USBIN = RESET;
				//close vbus
				GPIO_WriteBit(GPIOB, GPIO_PinSource3, Bit_RESET);	
				R_SysMode_OK = C_NullMode;
			}
		}
	}	
}

void Load1_Scan(uint8_t Status)
{
	if(Input.USBIN)
		return;
    if(!Key.ShortPress_Flag)
	{		
		if(!TimeFlag.Bits.First1S_OK)
			return;
	
		if(Discharge.LoadIn_Off)
			return;
	}
	if(Status & C_INDET1)
	{
		Status &= (~C_INDET1);
		if(Input.Load1_IN == RESET)
		{
			Input.Load1_IN = SET;
			
			TimeFlag.Bits.First1S_OK=0;
			R_1sBranch = 0;
			
			if(!Input.PDBoost)
			{
				R_SysMode_OK = C_DisChargeMode;
				if(R_SysMode_Flag==C_DisChargeMode)
				{
					BSP_I2C_USB_En();
				}
			}
			else
			{
				StateFlag.Bits.OutPut_Reset=1;
				GPIO_WriteBit(PT_QC_EN,PIN_QC_EN,Bit_RESET);
				R_SysMode_OK = C_DisChargeMode;
			}
		}
	}
}

void Load2_Scan(uint8_t Status)
{
	if(Input.USBIN)
		return;
	
	if(!TimeFlag.Bits.First1S_OK)
		return;
	
	if(Discharge.LoadIn_Off)
		return;
	
	if(Status & C_INDET2)
	{
		Status &= (~C_INDET2);
		if(Input.Load2_IN == RESET)
		{
			Input.Load2_IN = SET;

			TimeFlag.Bits.First1S_OK=0;
			R_1sBranch = 0;
			
			R_SysMode_OK = C_DisChargeMode;
		}
	}
}
