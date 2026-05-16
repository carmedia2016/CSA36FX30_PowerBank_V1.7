
#include "global_define.h"

volatile TypeOfDispBuf DispBuf = {0};

void DispInit(void){
	GPIO_ModeConfig(pnSEG1,GPIO_Mode_IN);
	GPIO_PupdConfig(pnSEG1,GPIO_PuPd_NOPULL);
	
	GPIO_ModeConfig(pnSEG2,GPIO_Mode_IN);
	GPIO_PupdConfig(pnSEG2,GPIO_PuPd_NOPULL);
	
	GPIO_ModeConfig(pnSEG3,GPIO_Mode_IN);
	GPIO_PupdConfig(pnSEG3,GPIO_PuPd_NOPULL);
	
	GPIO_WriteBit(pnSEG4,Bit_SET);
	GPIO_ModeConfig(pnSEG4,GPIO_Mode_OUT_PP);
	
	GPIO_WriteBit(pnSEG5,Bit_RESET);
	GPIO_ModeConfig(pnSEG5,GPIO_Mode_OUT_PP);
	
	GPIO_WriteBit(pnSEG6,Bit_RESET);
	GPIO_ModeConfig(pnSEG6,GPIO_Mode_OUT_PP);
	
	GPIO_WriteBit(pnSEG7,Bit_RESET);
	GPIO_ModeConfig(pnSEG7,GPIO_Mode_OUT_PP);
	
//	GPIO_WriteBit(pnSEG8,Bit_RESET);
//	GPIO_ModeConfig(pnSEG8,GPIO_Mode_OUT_PP);
}

//Period为周期(时间=10ms*Period),Duty亮的时间(时间=10ms*Duty)
void DispUpdate(uint8_t Energy,uint8_t Period,uint8_t Duty){
	static uint8_t TimeCnt = 0;
	static uint8_t Flg_LEDFlash = RESET;

	if(TimeCnt++ > Period){
		TimeCnt = 0;
		Flg_LEDFlash = SET;
	}else if(TimeCnt > Duty){
		Flg_LEDFlash = RESET;
	}

	DispBuf.Buffer = 0;
//	DispBuf.Bits.LED1 = RESET;
//	DispBuf.Bits.LED2 = RESET;
//	DispBuf.Bits.LED3 = RESET;
//	DispBuf.Bits.LED4 = RESET;
	
	if(TimeFlag.Bits.FirstOnMode2)
	{
		DispBuf.Bits.LED1 = SET;
		DispBuf.Bits.LED2 = SET;
		DispBuf.Bits.LED3 = SET;
		DispBuf.Bits.LED4 = SET;
		return;
	}
	
	if(TimeFlag.Bits.Error_En)
	{
		if(Flg_LEDFlash)
		{
			DispBuf.Bits.LED1 = SET;
			if(!Bat.VbatLow)
			{
				DispBuf.Bits.LED2 = SET;
				DispBuf.Bits.LED3 = SET;
				DispBuf.Bits.LED4 = SET;
			}
		}
		if(!R_Error_Time)
			TimeFlag.Bits.Error_En=0;
		return;
	}

	if((VoltFlag>C_QC5V_Flag)||(AP_QCOutA.HVOutput.B_SCPScan_OK)||(AP_PDB.B_PPS_APDO)||(AP_QCOutA.HVOutput.B_QC30Scan_OK)||(AP_QCOutA.HVOutput.B_VOOCScan_OK))
		DispBuf.Bits.FastCharge = SET;
	
	if(R_SysMode_Flag==C_DisChargeMode)
	{
		if(Discharge.Discharge_MinCur)
			return;
		if(R_DisCharge_OutTime>=C_DisCharge_OutTime)
			return;
	}
	
	if(BatteryCap.Bat_Full)
		Flg_LEDFlash = SET;
	
	switch(R_SysMode_OK){
		case C_NullMode:
			break;
		case C_ChargeMode:
			switch(Energy){
				case 0:
				case 1:
				case 2:
					if(Flg_LEDFlash)
						DispBuf.Bits.LED1 = SET;
					break;
				case 3:
					DispBuf.Bits.LED1 = SET;
					if(Flg_LEDFlash)
						DispBuf.Bits.LED2 = SET;
					break;
				case 4:
					DispBuf.Bits.LED1 = SET;
					DispBuf.Bits.LED2 = SET;
					if(Flg_LEDFlash)
						DispBuf.Bits.LED3 = SET;
					break;
				case 5:
					DispBuf.Bits.LED1 = SET;
					DispBuf.Bits.LED2 = SET;
					DispBuf.Bits.LED3 = SET;
					if(Flg_LEDFlash)
						DispBuf.Bits.LED4 = SET;
					break;
				case 6:
					DispBuf.Bits.LED1 = SET;
					DispBuf.Bits.LED2 = SET;
					DispBuf.Bits.LED3 = SET;
					DispBuf.Bits.LED4 = SET;
					break;
				default:
					break;
			}
			break;
		case C_DisChargeMode:
			switch(Energy){
				case 0:
				case 1:
					if(Flg_LEDFlash)
						DispBuf.Bits.LED1 = SET;
					break;
				case 2:
					DispBuf.Bits.LED1 = SET;
					break;
				case 3:
					DispBuf.Bits.LED1 = SET;
					DispBuf.Bits.LED2 = SET;
					break;
				case 4:
					DispBuf.Bits.LED1 = SET;
					DispBuf.Bits.LED2 = SET;
					DispBuf.Bits.LED3 = SET;
					break;
				case 5:
				case 6:
					DispBuf.Bits.LED1 = SET;
					DispBuf.Bits.LED2 = SET;
					DispBuf.Bits.LED3 = SET;
					DispBuf.Bits.LED4 = SET;
					break;
				default:
					break;
			}
			break;
		case C_FirstOnMode:
			DispBuf.Bits.LED1 = SET;
			DispBuf.Bits.LED2 = SET;
			DispBuf.Bits.LED3 = SET;
			DispBuf.Bits.LED4 = SET;
			break;
		default:
			break;
	}
}

void DispDriver(void){
	static uint8_t count;
	
	if(DispBuf.Bits.FastCharge){
		GPIO_WriteBit(pnSEG4,Bit_RESET);
	}else{
		GPIO_WriteBit(pnSEG4,Bit_SET);
	}
	
	GPIO_ModeConfig(pnSEG1,GPIO_Mode_IN);
	GPIO_ModeConfig(pnSEG2,GPIO_Mode_IN);
	GPIO_ModeConfig(pnSEG3,GPIO_Mode_IN);
	GPIO_PupdConfig(pnSEG3,GPIO_PuPd_UP);
	
	Key.pdKey = RESET;
	if(GPIO_ReadInputDataBit(pnKEY))
		Key.pdKey = SET;
	
	GPIO_PupdConfig(pnSEG3,GPIO_PuPd_NOPULL);
	
	switch(count){
		case 0:
			if(DispBuf.Bits.LED1){		
				GPIO_WriteBit(pnSEG1,Bit_SET);
				GPIO_WriteBit(pnSEG3,Bit_RESET);
				
				GPIO_ModeConfig(pnSEG1,GPIO_Mode_OUT_PP);
				GPIO_ModeConfig(pnSEG3,GPIO_Mode_OUT_PP);				//SEG1,SEG3
			}
			break;
		case 1:
			if(DispBuf.Bits.LED2){
				GPIO_WriteBit(pnSEG1,Bit_RESET);
				GPIO_WriteBit(pnSEG3,Bit_SET);				
				
				GPIO_ModeConfig(pnSEG1,GPIO_Mode_OUT_PP);
				GPIO_ModeConfig(pnSEG3,GPIO_Mode_OUT_PP);				//SEG1,SEG3
			}
			break;
		case 2:
			if(DispBuf.Bits.LED3){
				GPIO_WriteBit(pnSEG2,Bit_SET);
				GPIO_WriteBit(pnSEG3,Bit_RESET);				
				
				GPIO_ModeConfig(pnSEG2,GPIO_Mode_OUT_PP);
				GPIO_ModeConfig(pnSEG3,GPIO_Mode_OUT_PP);				//SEG2,SEG3
			}
			break;
		case 3:
			if(DispBuf.Bits.LED4){
				GPIO_WriteBit(pnSEG2,Bit_RESET);
				GPIO_WriteBit(pnSEG3,Bit_SET);				
				
				GPIO_ModeConfig(pnSEG2,GPIO_Mode_OUT_PP);
				GPIO_ModeConfig(pnSEG3,GPIO_Mode_OUT_PP);				//SEG2,SEG3
			}
			break;
		default:
			count = 0;
			break;
	}
	count++;
	if(count>3)
		count = 0;
}
