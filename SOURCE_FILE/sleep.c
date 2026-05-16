#include "global_define.h"

uint8_t R_EnterSleep_Cnt;


//===============================================
//SLEEP???????
//===============================================
void Sleep_Control(void)
{
	//-------------------------------------------
	//????????§Ø?
	if((AP_TypeCB.R_TypeC_Mode<3)&&(!TimeFlag.Bits.Error_En)&&(R_SysMode_Flag==C_NullMode)&&(Key.pdKey))
	{
		R_EnterSleep_Cnt++;

#if K_Temp_Protect			
	#if K_Simulation
		if(R_EnterSleep_Cnt>=2)
			StateFlag.Bits.Sleep_Enter=1;	
	#else			
		if(!Temp.Temp_IN)
		{
			if(R_EnterSleep_Cnt>=5)
				StateFlag.Bits.Sleep_Enter=1;
		}	
		else
		{
			if(R_EnterSleep_Cnt>=2)
				StateFlag.Bits.Sleep_Enter=1;
		}
	#endif
#else
	if(R_EnterSleep_Cnt>=2)
				StateFlag.Bits.Sleep_Enter=1;	
#endif		

	}
	else
		R_EnterSleep_Cnt=0;
}

//===============================================
//??????????
//===============================================
void Enter_Sleep(void)
{	
	BSP_SC8812A_Sleep();
	
	PWR_CMPVRCmd (DISABLE);
	PWR_VRINCmd(DISABLE);
	UART_Cmd(DISABLE);
	ADC_Cmd (DISABLE);
	SysTick_CounterCmd(SysTick_Counter_Disable);
	HV_Sleep();
	//-------------------------------
	GPIO_WriteBit(pnSEG5,Bit_RESET);
	GPIO_ModeConfig(pnSEG5,GPIO_Mode_OUT_PP);
	
	GPIO_WriteBit(pnSEG6,Bit_RESET);
	GPIO_ModeConfig(pnSEG6,GPIO_Mode_OUT_PP);
	
	GPIO_WriteBit(pnSEG7,Bit_RESET);
	GPIO_ModeConfig(pnSEG7,GPIO_Mode_OUT_PP);
	
	GPIO_WriteBit(GPIOA, GPIO_PinSource3, Bit_RESET);
	GPIO_ModeConfig(GPIOA, GPIO_PinSource3,GPIO_Mode_OUT_PP);
	
	GPIO_WriteBit(GPIOB, GPIO_PinSource12, Bit_RESET);
	GPIO_ModeConfig(GPIOB, GPIO_PinSource12,GPIO_Mode_OUT_PP);
	
	GPIO_WriteBit(GPIOB, GPIO_PinSource2, Bit_RESET);
	GPIO_ModeConfig(GPIOB, GPIO_PinSource2,GPIO_Mode_OUT_PP);
	
	GPIO_WriteBit(GPIOB, GPIO_PinSource3, Bit_RESET);
	GPIO_ModeConfig(GPIOB, GPIO_PinSource3,GPIO_Mode_OUT_PP);

	
	GPIO_ModeConfig(GPIOB,GPIO_PinSource9,GPIO_Mode_IN);
	GPIO_PupdConfig(GPIOB,GPIO_PinSource9,GPIO_PuPd_NOPULL);

	GPIO_ModeConfig(GPIOB,GPIO_PinSource13,GPIO_Mode_IN);		
	GPIO_PupdConfig(GPIOB,GPIO_PinSource13,GPIO_PuPd_NOPULL);

	GPIO_ModeConfig(GPIOA,GPIO_PinSource4,GPIO_Mode_IN);		
	GPIO_PupdConfig(GPIOA,GPIO_PinSource4,GPIO_PuPd_NOPULL);

	GPIO_ModeConfig(GPIOA,GPIO_PinSource5,GPIO_Mode_IN);		
	GPIO_PupdConfig(GPIOA,GPIO_PinSource5,GPIO_PuPd_NOPULL);

	GPIO_ModeConfig(GPIOA,GPIO_PinSource6,GPIO_Mode_IN);		
	GPIO_PupdConfig(GPIOA,GPIO_PinSource6,GPIO_PuPd_NOPULL);

	GPIO_ModeConfig(GPIOA,GPIO_PinSource7,GPIO_Mode_IN);		
	GPIO_PupdConfig(GPIOA,GPIO_PinSource7,GPIO_PuPd_NOPULL);

	GPIO_ModeConfig(GPIOA,GPIO_PinSource14,GPIO_Mode_IN);		
	GPIO_PupdConfig(GPIOA,GPIO_PinSource14,GPIO_PuPd_NOPULL);

	GPIO_ModeConfig(GPIOA,GPIO_PinSource15,GPIO_Mode_IN);		
	GPIO_PupdConfig(GPIOA,GPIO_PinSource15,GPIO_PuPd_NOPULL);

	GPIO_ModeConfig(GPIOA,GPIO_PinSource1,GPIO_Mode_IN);		//?????
	GPIO_PupdConfig(GPIOA,GPIO_PinSource1,GPIO_PuPd_NOPULL);

	GPIO_ModeConfig(GPIOB,GPIO_PinSource11,GPIO_Mode_IN);		
	GPIO_PupdConfig(GPIOB,GPIO_PinSource11,GPIO_PuPd_UP);

	GPIO_WriteBit(PT_QC_EN,PIN_QC_EN,Bit_RESET);
	GPIO_ModeConfig(PT_QC_EN,PIN_QC_EN,GPIO_Mode_IN);

	GPIO_WriteBit(PT_I2C_SCL,PIN_I2C_SCL,Bit_SET);
	GPIO_WriteBit(PT_I2C_SDA,PIN_I2C_SDA,Bit_SET);

	GPIO_ModeConfig(PT_I2C_SCL,PIN_I2C_SCL,GPIO_Mode_OUT_PP);	//???????
	GPIO_ModeConfig(PT_I2C_SDA,PIN_I2C_SDA,GPIO_Mode_OUT_PP);	//???????
	GPIO_PupdConfig(PT_I2C_SCL,PIN_I2C_SCL,GPIO_PuPd_UP);	
	GPIO_PupdConfig(PT_I2C_SDA,PIN_I2C_SDA,GPIO_PuPd_UP);

	GPIO_WriteBit(GPIOA,GPIO_PinSource2,Bit_SET);
	GPIO_ModeConfig(GPIOA,GPIO_PinSource2,GPIO_Mode_OUT_PP);	//???????

	
	GPIO_ModeConfig(pnSEG1,GPIO_Mode_IN);
	GPIO_PupdConfig(pnSEG1,GPIO_PuPd_UP);
	
	GPIO_ModeConfig(pnSEG2,GPIO_Mode_IN);
	GPIO_PupdConfig(pnSEG2,GPIO_PuPd_UP);
	
	GPIO_ModeConfig(pnSEG3,GPIO_Mode_IN);
	GPIO_PupdConfig(pnSEG3,GPIO_PuPd_UP);
	
	GPIO_WriteBit(pnSEG4,Bit_SET);
	GPIO_ModeConfig(pnSEG4,GPIO_Mode_OUT_PP);
	//-------------------------------
	GPIO_EXITConfig(portKEY,pdKEY,Trigger_Falling_Debounce_Disable);	
	GPIO_EXITConfig(GPIOB,GPIO_Pin_11,Trigger_Falling_Debounce_Disable);		
			
	F_TypeC_Sleep_Deal(&AP_TypeCB);
    PWR_EnterDeepsleepTwo();
	//==================================================
	
	GPIO_EXITConfig(portKEY,pdKEY,Trigger_Disable);	
	GPIO_EXITConfig(GPIOB,GPIO_Pin_11,Trigger_Disable);	
	
	F_MCU_Initialization();										//MCU?????
	HV_Init();
	AP_TypeCB.TypeC_Rp_Mode = TypeC_Current_330uA;
	AP_TypeCB.TypeC_Role_Mode = TypeC_TryDRP;
	AP_TypeCB.B_VBUS_Greater_Than_2V = 1;
	F_TypeCInit(&AP_TypeCB);	
	F_PDInit(&AP_PDB);	

	ADConvertInit();	
	
	BSP_I2C_Init();
	BSP_SC8812A_Init();
	
	AP_QCOutA.QCOutx = C_QCOutA;	
	AP_QCOutB.QCOutx = C_QCOutB;
	
	AP_QCOutA.HVInput.K_QCOut_EN =1;
	AP_QCOutB.HVInput.K_QCOut_EN =1;
	
	AP_QCOutA.HVInput.K_QC30Out_EN =1;
	AP_QCOutB.HVInput.K_QC30Out_EN =1;
	
	AP_QCOutA.HVInput.K_FCPOut_EN =1;
	AP_QCOutB.HVInput.K_FCPOut_EN =1;
	
	AP_QCOutA.HVInput.K_SCPOut_EN =1;
	AP_QCOutB.HVInput.K_SCPOut_EN =1;
	
	AP_QCOutA.HVInput.K_AFCOut_EN =1;
	AP_QCOutB.HVInput.K_AFCOut_EN =1;	
    
	AP_QCOutA.HVInput.K_FCPIN_EN =C_FCPIN_En;
	AP_QCOutA.HVInput.R_FCPIN_Num =C_FCPINVol;
	
	AP_QCOutA.HVInput.K_AFCIN_EN =C_AFCIN_En;
	AP_QCOutA.HVInput.R_AFCIN_Num =C_AFCINVol;	
	
	AP_QCOutA.HVInput.K_HVScan_EN =1;
	AP_QCOutA.HVInput.K_HVScan_DIR = C_HVDisCharge;
	HV_Control(&AP_QCOutA);	
			
	Temp.ChargeTemp_OK=1;
	Temp.DischargeTemp_OK=1;

	StateFlag.Bits.Sleep_Enter=0;
	R_EnterSleep_Cnt=0;
	Discharge.LoadIn_Off =0;
}












