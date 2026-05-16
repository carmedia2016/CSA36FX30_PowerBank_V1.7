/* PROJECT NAME: CSA36FX30_PD_Demo				   */
/* CAMPANY     : Chipsea technologies Co., LTD.    */
/* Checksum    : 3458B0B9/F542BC91(增加FCP识别时间&去掉SCP电压补偿&修复电压初始化位置)  F49BF082(初步测试OK)  5548E574(全测试通过)   8E5D2D12(OPPO 充电宝测试OK)  8250C3A0(VOOC手机测试OK)  A089EF6D(VOOC演示用) */
/* 730BB069(认证测试1) 	531A5A9E(认证测试2)  F8572199(认证测试2)  D483420B(认证测试3)  84CE6515(认证测试4)  942859F(认证测试5)  F28C7290(认证测试6,全部测试通过)  25F6F88(全协议1) 8FEE6B4F(全协议2)  F447096A(全协议测试OK)*/
/* F447096A/60C32222(休眠&烧录)	 45BCD787(测试项全部通过)  A43A6D26(电流电压微调)  D2AEB2E1(增加VOOC ID识别)  C232CCA6(增加ID识别,通过测试)  A4795317(全部测试通过)  EC831278(送检泰尔实验室)  934372F8(改多协议共存1)   */
/* 45931C36(改多协议共存2)  */
/* EDITOR      : Lai-yi-jia                        */
/* DATE        : 2018.03.01                        */
/*-------------------------------------------------*/

//-------------------------------------------------
//Include Header
#include "global_define.h"

uint8_t R_DiscOutVol_Cnt,R_Request_Num_BK,R_PPS_Request_Volt_BK;
uint32_t R_PPS_Request_Cur_BK;

uint8_t R_HVScan_RequestVol=0,R_HVScan_RequestVol_BK=0,Cnt_Delay_OutVol_Control=0;
uint16_t R_VbatVol_Value,R_IbusCur_Value,R_IbatCur_Value;
uint8_t R_Error_Time,R_WWDT_Time;

TypeOfTimeFlag TimeFlag = {0};
TypeOfStateFlag StateFlag = {0};
//TypeOf_TypeC AP_TypeCA = {0}; 
TypeOf_TypeC AP_TypeCB = {0};
//TypeOf_PD	AP_PDA = {0}; 
TypeOf_PD AP_PDB = {0};

const unsigned int CONFIG0 __at(0x00300000) = 0x0ED8F127; 
const uint32_t CONFIG1 __at(0x00300004) = 0x00C0FF3F;		//有IAP功能,不开看门狗//
//const unsigned int CONFIG1 __at(0x00300004) = 0x0040ffbf;  
const unsigned int CONFIG2 __at(0x00300008) = 0x1fffe000;  
const unsigned int CONFIG3 __at(0x0030000c) = 0x0000ffff; 

void SlotBranch100ms(void);
void SlotBranch1s(void);

volatile IsrFlag_Char  	R_Time_Flag;

typedef struct{
	uint8_t B_bit0:		1;
}TestBits;
TestBits Bits;

//Main function
int main(void)
{ 
	F_MCU_Initialization();										//MCU初始化
	HV_Init();
	//***********************************************************************************	
	AP_TypeCB.TypeCx = TypeCB;
	AP_TypeCB.B_Support_HW = SET;
	AP_TypeCB.TypeC_Rp_Mode = TypeC_Current_330uA;
	AP_TypeCB.TypeC_Role_Mode = TypeC_TryDRP;
	AP_TypeCB.B_VBUS_Greater_Than_2V = 1;
	AP_TypeCB.B_TypeC_Power_On = 1;
	F_TypeCInit(&AP_TypeCB);
	
	
	AP_PDB.Initial = PDB;
	AP_PDB.B_Jude_MessageID = 0;
	AP_PDB.B_Accept_PRSwap = 0;
	AP_PDB.B_Accept_DRSwap = SET;
	AP_PDB.B_Active_Send_PRSwap = 0;
	AP_PDB.B_Active_Send_DRSwap = SET;
	
	AP_PDB.Upper_Source_Cap[0] = C_SourceCapH_Data0;
	AP_PDB.Upper_Source_Cap[1] = C_SourceCapH_Data1;
	AP_PDB.Upper_Source_Cap[2] = C_SourceCapH_Data2;
	AP_PDB.Upper_Source_Cap[3] = C_SourceCapH_Data3;
	AP_PDB.Upper_Source_Cap[4] = C_SourceCapH_Data4;	
	AP_PDB.Upper_Source_Cap[5] = C_SourceCapH_PPS1;
	AP_PDB.Upper_Source_Cap[6] = C_SourceCapH_PPS2;	
	
	AP_PDB.Upper_Source_Cap_Count = C_SourceCapH_Cnt; 
	
	AP_PDB.Upper_PPS_PDO_Place = C_SourceCapH_PPS_Place;
	
	AP_PDB.Upper_Sink_Cap[0] = C_SinkCapH_Data0;
	AP_PDB.Upper_Sink_Cap[1] = C_SinkCapH_Data1;
	AP_PDB.Upper_Best_Sink_Cap = C_SinkCapH_Data2;
	
	AP_PDB.Upper_Sink_Cap_Count = C_SinkCapH_Cnt;
	
	AP_PDB.Upper_Source_Cap_Extended[0] = VID%256;
	AP_PDB.Upper_Source_Cap_Extended[1] = VID/256;
	AP_PDB.Upper_Source_Cap_Extended[2] = PID%256;
	AP_PDB.Upper_Source_Cap_Extended[3] = PID/256;
	AP_PDB.Upper_Source_Cap_Extended[4] = XID>>0;
	AP_PDB.Upper_Source_Cap_Extended[5] = XID>>8;
	AP_PDB.Upper_Source_Cap_Extended[6] = XID>>16;
	AP_PDB.Upper_Source_Cap_Extended[7] = XID>>24;
	
	AP_PDB.Upper_Source_Cap_Extended[8] = FW_VERSION;		//FW
	AP_PDB.Upper_Source_Cap_Extended[9] = HW_VERSION;		//HW
	
	AP_PDB.Upper_Source_Cap_Extended[10] = 0x00;	//不动为0
	AP_PDB.Upper_Source_Cap_Extended[11] = 0x00;	//不动为0
	
	AP_PDB.Upper_Source_Cap_Extended[12] = 0x00;	//不动为0
	AP_PDB.Upper_Source_Cap_Extended[13] = 0x02;	//不动为2
	AP_PDB.Upper_Source_Cap_Extended[14] = 0x00;	//不动为0
	AP_PDB.Upper_Source_Cap_Extended[15] = 0x00;	//不动为0
	AP_PDB.Upper_Source_Cap_Extended[16] = 0x00;	//不动为0
	AP_PDB.Upper_Source_Cap_Extended[17] = 0x00;	//不动为0
	AP_PDB.Upper_Source_Cap_Extended[18] = 0x00;	//不动为0
	AP_PDB.Upper_Source_Cap_Extended[19] = 0x00;	//不动为0
	AP_PDB.Upper_Source_Cap_Extended[20] = 0x00;	//不动为0
	AP_PDB.Upper_Source_Cap_Extended[21] = 0x00;	//不动为0
	AP_PDB.Upper_Source_Cap_Extended[22] = 0x00;	//不动为0
	AP_PDB.Upper_Source_Cap_Extended[23] = 0x3C;	//Power	
	
	AP_PDB.Upper_Status_Message[0] = 0x00;			//No support for temperature
	AP_PDB.Upper_Status_Message[1] = 0x08;			//Battery Power
	AP_PDB.Upper_Status_Message[2] = 0x02;			//Battery Number	
	AP_PDB.Upper_Status_Message[3] = 0x00;			//OVP\OCP\OTP Status
	AP_PDB.Upper_Status_Message[4] = 0x00;			//Not Supported 
	
	AP_PDB.b_switch_status_respone = RESET;
	AP_PDB.b_switch_PPS_status_respone = RESET;
	
	AP_PDB.Upper_Battery_Cap_Message[0] = 0xFF;	
	AP_PDB.Upper_Battery_Cap_Message[1] = 0x00;
	AP_PDB.Upper_Battery_Cap_Message[2] = 0x5A;
	AP_PDB.Upper_Battery_Cap_Message[3] = 0xA5;
	AP_PDB.Upper_Battery_Cap_Message[4] = 0xFF;
	AP_PDB.Upper_Battery_Cap_Message[5] = 0xFF;
	AP_PDB.Upper_Battery_Cap_Message[6] = 0xFF;
	AP_PDB.Upper_Battery_Cap_Message[7] = 0xFF;	
	AP_PDB.Upper_Battery_Cap_Message[8] = 0x00;
	
	AP_PDB.vendor_define_message[0] = 0x0000A041|(SVID<<16);
	AP_PDB.vendor_define_message[1] = 0x01802B01;
	AP_PDB.vendor_define_message[2] = 0x00000000;
	AP_PDB.vendor_define_message[3] = 0x28200016;
	AP_PDB.vendor_define_message[4] = 0x46000011;
	AP_PDB.vendor_define_message[5] = 0x9B000000;
	AP_PDB.vendor_define_message[6] = 0xFFFFFFFF;
	AP_PDB.b_switch_vendor_respone = RESET;
	F_PDInit(&AP_PDB);	

	ADConvertInit();	
	
	BSP_I2C_Init();
	BSP_SC8812A_Init();
	BatteryCap.Cbat_Level_Unit = C_Cbat_Level_Unit;
	BatteryCap.Cbat_QChaLevel_Unit = C_Cbat_QChaLevel_Unit;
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
	
	{
		QCExParam_TypeDef QCExtemp;
		QCExtemp.R_QC20Vol =C_QC20Vol;
		QCExtemp.R_QC30_En =C_QC30_En;
		QCExtemp.R_QC30VolL =C_QC30VolL;
		QCExtemp.R_QC30VolH =C_QC30VolH;
		
		setQCExParam(&QCExtemp);
	}

	R_SysMode_OK = C_FirstOnMode;
	R_SysMode_Flag=C_FirstOnMode;
	TimeFlag.Bits.FirstOnMode2=1;
	AP_QCOutA.HVInput.K_HVScan_EN =1;
	AP_QCOutA.HVInput.K_HVScan_DIR = C_HVDisCharge;
	HV_Control(&AP_QCOutA);	
				
	Temp.ChargeTemp_OK=1;
	Temp.DischargeTemp_OK=1;	
	
	BSP_VbusDisc_Deal();	
	//***********************************************************************************
    while(1)
    {	 		
		ADConvert();
		BSP_SysMode_End();
		R_HVScan_RequestVol =HV_Scan(&AP_QCOutA);
    if(B_Time_1ms)
    {
			if((0x3F&WWDG_GetCVR())<0x1a)
				WWDG_SetReload();
			
			B_Time_1ms = 0;
			Polling_ErrorTime();
			
			BSP_DisCharge_Protect_Jud();
			BSP_Charge_Pro();
			DispDriver();
			
			//Hardware reset undetect
			if((!AP_PDB.B_Source_Read_Hard) && 
			   (!AP_PDB.B_Sink_Read_Hard) && 
			   (!AP_PDB.B_PR_Swap_En))
			{
				F_TypeC_Detect(&AP_TypeCB);	
			
				switch(AP_TypeCB.R_TypeC_Mode)
				{
					case C_Attached_SNK:
						F_TypeC_Attached_SNK_Deal();
						break;
					
					case C_Attached_SRC:
						F_TypeC_Attached_SRC_Deal();
						break;
					
					case C_Unattached_SNK:
					case C_Unattached_SRC:
					case C_TryWait_SNK:					
						F_TypeC_NoDetect_Deal();
						break;
					
					default:
						break;		
				}
			}
			//================================================================
		//快充输出电压调整
		//================================================================	
		
		if(AP_QCOutA.B_HVOut_TRx_OTP)
		{	
			if(AP_QCOutA.B_HVOut_TRx_EN)
				GPIO_WriteBit(GPIOB, GPIO_PinSource3, Bit_RESET);
			else
			{
				AP_QCOutA.B_HVOut_TRx_OTP =0;
				GPIO_WriteBit(GPIOB, GPIO_PinSource3, Bit_SET);
			}
		}		
		else if(AP_QCOutA.B_HVOut_TRx_Reset)
		{
			//close vbus
			GPIO_WriteBit(GPIOB, GPIO_PinSource3, Bit_RESET);	
		}
		else if(R_HVScan_RequestVol)
		{
			if(R_HVScan_RequestVol==8)
			{
				//连续调压模式：SCP按照.R_SCPOut_Vol的值来调压，QC3.0按照.R_QC30Out_Vol的值来调压
				
				Uart_printf(" 8 xx\r\n");
				BSP_I2C_OutVol_Control(8,C_CHIPSEA_Vout5VH_I,C_CHIPSEA_Vout9VH_I,C_CHIPSEA_Vout12VH_I,C_CHIPSEA_Vout15VH_I,C_CHIPSEA_Vout20VH_I,C_CHIPSEA_Vout5VH_E);
				R_HVScan_RequestVol_BK =R_HVScan_RequestVol;
			}
			else
			{
				if(R_HVScan_RequestVol != R_HVScan_RequestVol_BK)
				{
					R_HVScan_RequestVol_BK =R_HVScan_RequestVol;
					StateFlag.Bits.VbusDeal_Flag =1;
					//固定调压模式：1:5V  2:9V  3:12V  
					
					Uart_printf("R_HVScan_RequestVol =%d\r\n",R_HVScan_RequestVol);
					BSP_I2C_OutVol_Control(R_HVScan_RequestVol_BK,C_CHIPSEA_Vout5VH_I,C_CHIPSEA_Vout9VH_IBK,C_CHIPSEA_Vout12VH_IBK,C_CHIPSEA_Vout15VH_IBK,C_CHIPSEA_Vout20VH_IBK,C_CHIPSEA_Vout5VH_E); //分两档调节防止VBUS过冲
				}
				else
				{
					if(StateFlag.Bits.VbusDeal_Flag)
					{
						if(++Cnt_Delay_OutVol_Control >= 10) //延时10ms再调节第二档
						{
							Cnt_Delay_OutVol_Control = 0;
						    StateFlag.Bits.VbusDeal_Flag =0;
							BSP_I2C_OutVol_Control(R_HVScan_RequestVol_BK,C_CHIPSEA_Vout5VH_I,C_CHIPSEA_Vout9VH_I,C_CHIPSEA_Vout12VH_I,C_CHIPSEA_Vout15VH_I,C_CHIPSEA_Vout20VH_I,C_CHIPSEA_Vout5VH_E); //分两档调节防止VBUS过冲
						}						   
					}
				}
			}
		}
			F_PD_Send(&AP_PDB);
			//每分支执行均为10ms
			switch(R_MainBranch++)
			{
				case 0:
					KeyScan();
					KeyDeal();
					break;
				case 1:	
					DispUpdate(R_LedData_DisP,100,50);		
					BSP_SysMode_End();
					BSP_SysMode_Control();				
					break;
				case 2:
					if(Key.ShortPress_Flag)
						R_SC8812AInt_Status|=BSP_I2C_IntCheck(TimeFlag.Bits.FirstOnMode2);	
					else
						R_SC8812AInt_Status = BSP_I2C_IntCheck(TimeFlag.Bits.FirstOnMode2);
					break;
				case 3:
					MicroB_Scan(R_SC8812AInt_Status);
					F_TypeC_PR_Swap_Deal();
					typec_send_pr_swap();
					break;
				case 4:
					Load1_Scan(R_SC8812AInt_Status);
					break;
				case 5:
					Load2_Scan(R_SC8812AInt_Status);
					break;
				case 6:
						if(!AP_PDB.B_Source_Read_Hard & !AP_PDB.B_Sink_Read_Hard)
							if(B_DFP_Done)
							{	
								if((R_Request_Num_BK!=AP_PDB.R_Request_Num)||(R_PPS_Request_Volt_BK!=AP_PDB.R_PPS_Request_Volt))
								{	
									BSP_I2C_OutVol_Control(AP_PDB.R_Request_Num,C_CHIPSEA_Vout5VH_I,C_CHIPSEA_Vout9VH_I,C_CHIPSEA_Vout12VH_I,C_CHIPSEA_Vout15VH_I,C_CHIPSEA_Vout20VH_I,C_CHIPSEA_Vout5VH_E);
									if(R_Request_Num_BK>AP_PDB.R_Request_Num)
										BSP_VbusDisc_Deal();
									R_Request_Num_BK=AP_PDB.R_Request_Num;
								}
							}
						
					break;
				case 7:
					BSP_VbusJud();
					F_TypeC_Hard_Reset_Deal();	
					BSP_VbusDisc_DealEnd();
				
					break;
				case 8:						
					R_VbusVol_Value = BSP_I2C_VbusCheck();
					AP_QCOutA.R_HV_VbusVol =R_VbusVol_Value;			
					break;
				default:	
					if((R_SysMode_Flag==C_ChargeMode)&&(Input.MicroB))			
						QC1IN_Scan();
					SlotBranch100ms();							
					R_MainBranch = 0;
					break;		
			}
		}
	 }
}
			
//10ms进来一次			
void SlotBranch100ms(void)
{
	switch(R_100msBranch++)
	{
		case 0:	
			break;
		case 1:
			BSP_VbusJud();
			break;
		case 2:
			TypeC_Scan();
			break;
		case 3:
			BSP_IPwm_Inc();
			break;
		case 4:
			R_IbusCur_Value = BSP_I2C_IbusCheck();	
			AP_QCOutA.R_HV_IbusCur =R_IbusCur_Value;
		  if(AP_QCOutA.R_HV_IbusCur >10)
			AP_QCOutA.R_HV_IbusCur -=10;
			break;
		case 5:
			BSP_LoadIn_Off_Deal();
			break;
		case 6:
			break;
		case 7:	
			
			break;
		case 8:
			break;
		default:		
			SlotBranch1s();			
			R_100msBranch = 0;
			if(AP_QCOutA.B_HVOut_TRx_Reset)
			{
				//close vbus
				GPIO_WriteBit(GPIOB, GPIO_PinSource3, Bit_SET);	
				AP_QCOutA.B_HVOut_TRx_Reset =0;
			}		
			break;
	}
}			
				
//100ms进来一次	
void SlotBranch1s(void)
{
	switch(R_1sBranch++)
	{
		case 0:	
 			BSP_Charge_Control(C_CV_Vol,C_Charge_CapCur,C_CHIPSEA_Charge_SmallCur,C_Charge_SmallCur);
			break;
			
		case 1:
#if K_Temp_Protect			
	#if K_Simulation	
	#else			
			BSP_Temp_Control();
	#endif
#endif	
			break;
		case 2:
			R_VbatVol_Value = BSP_I2C_VbatCheck();			
			break;
		case 3:
			Sleep_Control();
			if(StateFlag.Bits.Sleep_Enter)
				Enter_Sleep();	
			break;
		case 4:
			R_IbatCur_Value = BSP_I2C_IbatCheck();	
			break;
		case 5:
			BSP_BatLow_Check(C_VbatLow_30V,C_VbatLow_32V);
			break;
		case 6:
			BSP_VBat_Jud();
			BSP_CBat_LED();
			break;
		case 7:	
			if(TimeFlag.Bits.First1S_OK)
			{
			  BSP_CBat_Deal(&BatteryCap,Input.USBIN,R_IbatCur_Value);
			}
#if K_PowerLim
			BSP_DisCharge_PowerLim();
#endif		
			break;
		case 8:
#if K_Uart 
		Uart_printf("TypeC_Mode_Structure = %d\n",TypeC_Mode_Structure.R_TypeC_Mode);
		Uart_printf("ADC_Result.TypeA12V_FastCurrent = %d\n",ADC_Result.TypeA12V_FastCurrent);
#endif
			BSP_DisCharge_SmallCur();
			break;
		default:			
			R_1sBranch = 0;
			TimeFlag.Bits.FirstOnMode2=0;
		
			if(R_Error_Time)
				R_Error_Time--;
		
			TimeFlag.Bits.First1S_OK=1;	
										
			
#if K_Temp_Protect			
	#if K_Simulation	
	#else			
			if(Temp.DischargeTemp_OK)
	#endif
#endif				
				StateFlag.Bits.CC_EN=0;
		
			if(R_SysMode_Flag!=C_DisChargeMode)
				break;	
			
#if K_Temp_Protect			
	#if K_Simulation	
	#else		
			if(!Temp.DischargeTemp_OK) 
				break;
	#endif
#endif
			
			if(!StateFlag.Bits.OutPut_Reset)
				break;
			
			StateFlag.Bits.OutPut_Reset=0;
			
			if(Input.PDBoost)
			{
				//open OE2
				GPIO_WriteBit(GPIOB, GPIO_PinSource2, Bit_SET);	
				break;
			}
			else
			{
				if(Input.Load1_IN)
					BSP_I2C_USB_En();
				break;	
			}	
	}
	
}			
				
//============================================
// F_TypeC_Attached_SRC_Deal
//============================================
void	F_TypeC_Attached_SRC_Deal(void)	
{		
		if(!B_DFP_Done)
	{	
		AP_PDB.PD_InitStructure.PD_VSEL =  PD_VSEL_1V00;
		AP_PDB.PD_InitStructure.PD_SLOW =  PD_SLOW_3;
		AP_PDB.PD_InitStructure.PD_RxVsSel =  PD_RxVsSel_0V68;
		PD_Init (AP_PDB.Initial,&AP_PDB.PD_InitStructure);

		//data role：dfp
		//power role：src
		AP_PDB.PDTXHD_InitStructure.PDTXHD_DataRole = PD_DR_DFP;
		AP_PDB.PDTXHD_InitStructure.PDTXHD_Pwr_Role= PD_PR_Source;
		AP_PDB.PDTXHD_InitStructure.PDTXHD_SpecRev = REV_3_0;
		PD_TXHDInit (AP_PDB.Initial, &AP_PDB.PDTXHD_InitStructure);
		
		//Select the CC communication pin
		if(AP_TypeCB.PD_CC_PINSEL == PD_CC1)
		{
			AP_PDB.PD_InitStructure.CC_PINSEL = CC_PINSEL_CC1;	
			PD_Init (AP_PDB.Initial,&AP_PDB.PD_InitStructure);
		}
		else
		{
			AP_PDB.PD_InitStructure.CC_PINSEL = CC_PINSEL_CC2;	
			PD_Init (AP_PDB.Initial,&AP_PDB.PD_InitStructure);
		}	
		
		B_DFP_Done = 1;
		StateFlag.Bits.DFP_OK=0;
		
		if(Input.USBIN)
			return;		
				
		F_Send_Emaker_Source_Cap(&AP_PDB,&AP_TypeCB);
				
		//open pd mode
		PD_Cmd(AP_PDB.Initial,ENABLE);	

		//open vbus
//		GPIO_WriteBit(GPIOB, GPIO_PinSource3, Bit_SET);	

		TimeFlag.Bits.First1S_OK=0;
		R_1sBranch = 0;
		Input.PDBoost=1;
		R_DisCharge_SmallCurCnt=0;
		R_DisCharge_OutTime=0;
		Discharge.Discharge_MinCur=0;
		
		if(Input.Load1_IN)
		{
			StateFlag.Bits.OutPut_Reset=1;
			GPIO_WriteBit(PT_QC_EN,PIN_QC_EN,Bit_RESET);
			BSP_I2C_Boost_En();
			BSP_I2C_OutVol_Control(1,C_CHIPSEA_Vout5VH_I,C_CHIPSEA_Vout9VH_I,C_CHIPSEA_Vout12VH_I,C_CHIPSEA_Vout15VH_I,C_CHIPSEA_Vout20VH_I,C_CHIPSEA_Vout5VH_E);			
			BSP_I2C_USB_ON();
			BSP_VbusDisc_Deal();
			R_VbusVol_Value = BSP_I2C_VbusCheck();
			
			if(VoltFlag>C_QC5V_Flag)
			{
				AP_TypeCB.B_Break_Off_Step=1;
			}	
			else
			{
				if(R_SysMode_Flag==C_DisChargeMode)
					GPIO_WriteBit(GPIOB, GPIO_PinSource3, Bit_SET);	
				R_SysMode_OK = C_DisChargeMode;	
			}
		}
		else
		{
			if(VoltFlag!=C_QC5V_Flag)
			{
				BSP_I2C_Boost_En();
				BSP_I2C_OutVol_Control(1,C_CHIPSEA_Vout5VH_I,C_CHIPSEA_Vout9VH_I,C_CHIPSEA_Vout12VH_I,C_CHIPSEA_Vout15VH_I,C_CHIPSEA_Vout20VH_I,C_CHIPSEA_Vout5VH_E);			
				AP_TypeCB.B_Break_Off_Step=1;
			}	
			else
			{
				if(R_SysMode_Flag==C_DisChargeMode)
					GPIO_WriteBit(GPIOB, GPIO_PinSource3, Bit_SET);	
				R_SysMode_OK = C_DisChargeMode;	
			}
		}
	}
}


//============================================
// F_TypeC_Attached_SNK_Deal
//============================================
void	F_TypeC_Attached_SNK_Deal(void) 
{
if(!B_UFP_Done)
	{
//		//reset strategy 
//		F_Strategy_Reset();
		
		AP_PDB.PD_InitStructure.PD_VSEL =  PD_VSEL_0V95;
		AP_PDB.PD_InitStructure.PD_SLOW =  PD_SLOW_1;
		AP_PDB.PD_InitStructure.PD_RxVsSel =  PD_RxVsSel_0V44;
		PD_Init (AP_PDB.Initial,&AP_PDB.PD_InitStructure);

		//data role：ufp
		//power role ：snk
		AP_PDB.PDTXHD_InitStructure.PDTXHD_DataRole = PD_DR_UFP;
		AP_PDB.PDTXHD_InitStructure.PDTXHD_Pwr_Role= PD_PR_Sink;
		PD_TXHDInit(AP_PDB.Initial, &AP_PDB.PDTXHD_InitStructure);	
		//Select the CC communication pin
		if(AP_TypeCB.PD_CC_PINSEL == PD_CC1)
		{
			AP_PDB.PD_InitStructure.CC_PINSEL = CC_PINSEL_CC1;	
			PD_Init (AP_PDB.Initial,&AP_PDB.PD_InitStructure);
		}
		else
		{
			AP_PDB.PD_InitStructure.CC_PINSEL = CC_PINSEL_CC2;	
			PD_Init (AP_PDB.Initial,&AP_PDB.PD_InitStructure);
		}	
		
		B_UFP_Done = 1;
		
		if(Input.MicroB)
		{
			//-----------------------------------
			//D+/D-悬空
#if K_QC1Input_Control	
			QC1Status_Init();  		
#endif	
			
			AP_QCOutA.HVInput.K_HVScan_EN =1;
			AP_QCOutA.HVInput.K_HVScan_DIR = C_HVCharge;
			HV_Control(&AP_QCOutA);			
			R_ChargeCur_Data = C_CHIPSEA_ChargeCur_Init;
			BSP_I2C_Buck_En();
			BSP_I2C_MICRO_OFF();
			
			TimeFlag.Bits.First1S_OK=0;
			R_1sBranch = 0;
		}	
		
		//open pd mode
		PD_Cmd(AP_PDB.Initial,ENABLE);	

		//open vbus
//		GPIO_WriteBit(GPIOB, GPIO_PinSource3, Bit_SET);	
	}
}


//============================================
// F_TypeC_NoDetect_Deal
//============================================
void	F_TypeC_NoDetect_Deal(void)	
{
	//reset strategy 
	F_Strategy_Reset(&AP_PDB);

	//close pd mode
	PD_Cmd(AP_PDB.Initial, DISABLE);
//	AP_TypeCB.B_Break_Off_Step = 0;
	AP_PDB.Upper_Source_Cap_Count = C_SourceCapH_Cnt; 
	//close vbus
	GPIO_WriteBit(GPIOB, GPIO_PinSource3, Bit_RESET);	
	
	if(B_UFP_Done)
	{	
		B_UFP_Done = 0;
		R_Request_Num_BK=0;
		R_PPS_Request_Volt_BK=0;
		BSP_VbusDisc_Deal();
	}
	
	if(B_DFP_Done)
	{	
		B_DFP_Done = 0;
		StateFlag.Bits.DFP_OK=0;
		R_Request_Num_BK=0;
		R_PPS_Request_Volt_BK=0;
		BSP_VbusDisc_Deal();
		
		TimeFlag.Bits.First1S_OK=0;
		R_1sBranch = 0;
		Input.PDBoost=0;	
		
		BSP_I2C_OutVol_Control(1,C_CHIPSEA_Vout5VH_I,C_CHIPSEA_Vout9VH_I,C_CHIPSEA_Vout12VH_I,C_CHIPSEA_Vout15VH_I,C_CHIPSEA_Vout20VH_I,C_CHIPSEA_Vout5VH_E);
		GPIO_WriteBit(PT_QC_EN,PIN_QC_EN,Bit_SET);
		AP_QCOutA.HVInput.K_HVScan_EN =1;
		AP_QCOutA.HVInput.K_HVScan_DIR = C_HVDisCharge;
		HV_Control(&AP_QCOutA);			
		if(Input.Load1_IN)
		{
			StateFlag.Bits.OutPut_Reset=1;
			//close OE2
			GPIO_WriteBit(GPIOB, GPIO_PinSource2, Bit_RESET);	
		}
		
		if(AP_TypeCB.B_Break_Off_Step)
		{
//			AP_TypeCB.B_Break_Off_Step=0;
			StateFlag.Bits.CC_EN=1;
		}
	}
}				

//============================================
// F_TypeC_Hard_Reset_Deal
//============================================
void F_TypeC_Hard_Reset_Deal(void)	
{
	if(AP_PDB.B_Source_Read_Hard||AP_PDB.B_Sink_Read_Hard)	
	{
		if(!StateFlag.Bits.Head_Reset)
		{
			//close vbus
			GPIO_WriteBit(GPIOB, GPIO_PinSource3, Bit_RESET);	
			BSP_I2C_OutVol_Control(1,C_CHIPSEA_Vout5VH_I,C_CHIPSEA_Vout9VH_I,C_CHIPSEA_Vout12VH_I,C_CHIPSEA_Vout15VH_I,C_CHIPSEA_Vout20VH_I,C_CHIPSEA_Vout5VH_E);
			StateFlag.Bits.Head_Reset=1;
			BSP_VbusDisc_Deal();
		}
	}
	else
	{
		if(StateFlag.Bits.Head_Reset)
		{
			StateFlag.Bits.Head_Reset=0;
			//open vbus
			GPIO_WriteBit(GPIOB, GPIO_PinSource3, Bit_SET);		
		}
	}
}

//============================================
// VbusDisc_Deal
//============================================
void BSP_VbusDisc_Deal(void)	
{
	StateFlag.Bits.DiscOutVol=1;
	
	GPIO_PinAFConfig(GPIOB,GPIO_PinSource9,GPIO_AF_GPIO);
	
	GPIO_WriteBit(GPIOB, GPIO_PinSource9, Bit_SET);
	GPIO_ModeConfig(GPIOB, GPIO_PinSource9,GPIO_Mode_OUT_PP);	//推挽输出

	R_DiscOutVol_Cnt=0;
}

//============================================
// VbusDisc_DealEnd
//============================================
void BSP_VbusDisc_DealEnd(void)	
{
	if(StateFlag.Bits.DiscOutVol)
	{
		R_DiscOutVol_Cnt++;
		if(R_DiscOutVol_Cnt>20)
		{
			StateFlag.Bits.DiscOutVol=0;
			
			GPIO_WriteBit(GPIOB, GPIO_PinSource9, Bit_RESET);			
			GPIO_PinAFConfig(GPIOB,GPIO_PinSource9,GPIO_AF_ADCAIN);	
			GPIO_ModeConfig(GPIOB,GPIO_PinSource9,GPIO_Mode_IN);
			R_DiscOutVol_Cnt=0;
			
			TimeFlag.Bits.First1S_OK=0;
			R_1sBranch = 0;
		}
	}
}


//============================================
// F_TypeC_PR_Swap_Deal
//============================================
void F_TypeC_PR_Swap_Deal(void)	
{
	if(AP_PDB.B_PR_Swap_En)
	{
		if(AP_PDB.B_Source_Read_PR_Swap)
		{	
			StateFlag.Bits.SYS_PR_Source_PR_Swap = 1;
			//close vbus
			GPIO_WriteBit(GPIOB, GPIO_PinSource3, Bit_RESET);					
		}
		else if(AP_PDB.B_Sink_Read_PR_Swap)
		{
			Input.TypeC = RESET;
			Input.USBIN = RESET;
			
			//open vbus 5V
			R_SysMode_OK = C_DisChargeMode;
			AP_TypeCB.R_TypeC_Mode = C_Attached_SRC;
			B_UFP_Done = 0;
			B_DFP_Done = 1;
			Input.PDBoost = 1;
			BSP_SysMode_End();
			BSP_SysMode_Control();
			
			GPIO_WriteBit(PT_PSW_EN,PIN_PSW_EN,Bit_SET);		//PSW输出：高	
			BSP_I2C_Boost_En();
			GPIO_WriteBit(GPIOB, GPIO_PinSource3, Bit_SET);		//open vbus			
		}
	}
	else
	{
		if(StateFlag.Bits.SYS_PR_Source_PR_Swap)
		{
			StateFlag.Bits.SYS_PR_Source_PR_Swap = 0;
			AP_TypeCB.R_TypeC_Mode = C_Attached_SNK;
			F_TypeC_Attached_SNK_Deal();				
		}
	}
}

void typec_send_pr_swap(void){
	static uint8_t b_typecb_send_pr_swap_source_lockbit = RESET;
	
	if(AP_PDB.send_pr_swap.b_send_pr_swap_en){
		if(AP_PDB.send_pr_swap.b_send_pr_swap_source){
			b_typecb_send_pr_swap_source_lockbit = SET;
			
			//用户关闭MOS
//			GPIO_WriteBit(PNUM_VBS_EN,Bit_RESET);
		}
		if(AP_PDB.send_pr_swap.b_send_pr_swap_sink_output5v){
			AP_TypeCB.R_TypeC_Mode = C_Attached_SRC;
			
			AP_PDB.PD_InitStructure.PD_VSEL =  PD_VSEL_1V00;
			AP_PDB.PD_InitStructure.PD_SLOW =  PD_SLOW_3;
			AP_PDB.PD_InitStructure.PD_RxVsSel =  PD_RxVsSel_0V68;
			PD_Init(AP_PDB.Initial,&AP_PDB.PD_InitStructure);
			
			B_UFP_Done = 0;
			B_DFP_Done = 1;
			
			//用户打开MOS,并输出5V
//			GPIO_WriteBit(PNUM_VBS_EN,Bit_SET);
		}else if(AP_PDB.send_pr_swap.b_send_pr_swap_sink){
			//用户关闭MOS
//			GPIO_WriteBit(PNUM_VBS_EN,Bit_RESET);
		}
	}else{
		if(b_typecb_send_pr_swap_source_lockbit){
			b_typecb_send_pr_swap_source_lockbit = RESET;
			
			AP_TypeCB.R_TypeC_Mode = C_Attached_SNK;
			uint32_t u32value;
			u32value = AP_PDB.Initial->TX_HEAD;					//read origin value
			u32value &= (~PD_TXHEAD_DATAROLE_MASK);	//clear be modified field
			F_TypeC_Attached_SNK_Deal();
			PD_dataRoleConfig(AP_PDB.Initial,(uint16_t)u32value);
		}
	}
}

