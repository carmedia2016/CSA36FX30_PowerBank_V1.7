
#include "global_define.h"

TypeOfADC_Calc ADC_Calc = {0};
TypeOfADC_Result ADC_Result = {0};

void ADConvertInit(void)
{	
	ADC_InitTypeDef ADC_InitStruct;	
	GPIO_PinAFConfig(GPIOB,GPIO_PinSource9,GPIO_AF_ADCAIN);
	GPIO_PinAFConfig(GPIOB,GPIO_PinSource13,GPIO_AF_ADCAIN);
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource14,GPIO_AF_ADCAIN);
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource15,GPIO_AF_ADCAIN);

#if K_Temp_Protect	
#if K_Simulation		
#else
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource1,GPIO_AF_ADCAIN);
#endif	
#endif		

	GPIO_PinAFConfig(GPIOA,GPIO_PinSource4,GPIO_AF_ADCAIN);
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource5,GPIO_AF_ADCAIN);
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource6,GPIO_AF_ADCAIN);
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource7,GPIO_AF_ADCAIN);

	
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

	GPIO_ModeConfig(GPIOA,GPIO_PinSource1,GPIO_Mode_IN);		//温度检测
	GPIO_PupdConfig(GPIOA,GPIO_PinSource1,GPIO_PuPd_NOPULL);

	ADC_InitStruct.ADC_InputSigMode = DISABLE;
	ADC_InitStruct.ADC_ScanConvMode = ADC_Mode_A_Single_Conversion;		//ADC_Mode_Infinite_cycle_scan_mode,ADC_Mode_Single_cycle_scan
	ADC_InitStruct.ADC_VrefSelcet = ADC_Reference_Voltage_1V;
	ADC_Init(&ADC_InitStruct);	
	ADC_CHSRStatusConfig(ADC_InputMode_Single,ADC_Offex_Normal);
	ADC_ChannelConfig(ADC_Channel_18,ADC_SampleCycle);
	 
	ADC_Cmd(ENABLE);
	
	ADC_SoftwareStartConvCmd();
	ADC_ClearFlag(ADC_FLAG_ADF);
	
	memset(&ADC_Calc,0,sizeof(TypeOfADC_Calc));

}

void ADConvert(void)
{
	switch(ADC_Calc.Branch){
		case 0://AIN9P
			if(StateFlag.Bits.DiscOutVol)
			{
				ADC_Calc.Branch=2;
				break;
			}
			
			ADC_VrefSourceConfig(ADC_Reference_Voltage_1V);
			ADC_CHSRStatusConfig(ADC_InputMode_Single,ADC_Offex_Normal);
			ADC_ChannelSwitch(ADC_Channel_18);
			break;
		case 1:
			if(ADC_Common() == RESET)
				break;
			
			if(StateFlag.Bits.DiscOutVol)
			{
				ADC_Calc.Branch=2;
				break;
			}
			
			ADC_Result.TypeA12V_FastCurrent = ADC_Calc.Sum;
			
			ADC_Result.TypeA12V_SlideCurrent = Slide_Average(ADC_Calc.Sum,&(ADC_Calc.TypeA12V_SlideSum),ADC_Result.TypeA12V_SlideCurrent,ADC_SlideAverage_Times);
			break;
		case 2://AIN9N
			ADC_VrefSourceConfig(ADC_Reference_Voltage_1V);
			ADC_CHSRStatusConfig(ADC_InputMode_Single,ADC_Offex_Exchange);
			ADC_ChannelSwitch(ADC_Channel_19);
			break;
		case 3:
			if(ADC_Common() == RESET)
				break;
			
			ADC_Result.TypeA5V_FastCurrent = ADC_Calc.Sum;
			
			ADC_Result.TypeA5V_SlideCurrent = Slide_Average(ADC_Calc.Sum,&(ADC_Calc.TypeA5V_SlideSum),ADC_Result.TypeA5V_SlideCurrent,ADC_SlideAverage_Times);
			break;
		case 4://AIN8P
			ADC_VrefSourceConfig(ADC_Reference_Voltage_1V);
			ADC_CHSRStatusConfig(ADC_InputMode_Diff,ADC_Offex_Normal);
			ADC_ChannelSwitch(ADC_Channel_16);
			break;
		case 5:
			if(ADC_Common() == RESET)
				break;
			if(ADC_Calc.Sum >= 2048)
				ADC_Calc.Sum -= 2048;
			else
				ADC_Calc.Sum = 0;
			
			ADC_Calc.Sum <<= 1;
			if(ADC_Calc.bPseudo)
				ADC_Calc.Sum++;

			ADC_Result.TypeC_FastCurrent = ADC_Calc.Sum;
			
			ADC_Result.TypeC_SlideCurrent = Slide_Average(ADC_Calc.Sum,&(ADC_Calc.TypeC_SlideSum),ADC_Result.TypeC_SlideCurrent,ADC_SlideAverage_Times);
			break;
		case 6://AIN0N
			#if K_Temp_Protect			
				#if K_Simulation	
					ADC_Calc.Branch=8;
					break;	
				#else
					ADC_VrefSourceConfig(ADC_Reference_Voltage_2V);
					ADC_CHSRStatusConfig(ADC_InputMode_Single,ADC_Offex_Exchange);
					ADC_ChannelSwitch(ADC_Channel_1);
					break;
				#endif
			#else
				ADC_Calc.Branch=8;
				break;
			#endif
		case 7:
			if(ADC_Common() == RESET)
				break;
			
			ADC_Result.NTC_Fast = ADC_Calc.Sum;
			
			ADC_Result.NTC_Slide = Slide_Average(ADC_Calc.Sum,&(ADC_Calc.NTC_SlideSum),ADC_Result.NTC_Slide,ADC_SlideAverage_Times);
			break;
			
		case 8://AIN3P
			if((AP_QCOutA.B_Data_Scan)||(AP_QCOutA.B_DataIN_Scan)||(AP_QCOutA.B_HVOut_TRx_EN))
			{
				ADC_Calc.Branch=10;
				break;
			}
			
			ADC_VrefSourceConfig(ADC_Reference_Voltage_3V);
			ADC_CHSRStatusConfig(ADC_InputMode_Single,ADC_Offex_Normal);
			ADC_ChannelSwitch(ADC_Channel_6);
			break;
		case 9:
			if(ADC_Common() == RESET)
				break;
			
			AP_QCOutA.R_DMxVol = ADC_Calc.Sum;	
			break;	
			
		case 10://AIN3N
			if(AP_QCOutA.B_HVOut_TRx_EN)
			{
				ADC_Calc.Branch=12;
				break;
			}
		
			ADC_VrefSourceConfig(ADC_Reference_Voltage_3V);
			ADC_CHSRStatusConfig(ADC_InputMode_Single,ADC_Offex_Exchange);
			ADC_ChannelSwitch(ADC_Channel_7);
			break;
		case 11:
			if(ADC_Common() == RESET)
				break;
			
			AP_QCOutA.R_DPxVol = ADC_Calc.Sum;
			break;			
			
		case 12://AIN2P
			if((AP_QCOutB.B_Data_Scan)||(AP_QCOutB.B_DataIN_Scan)||(AP_QCOutB.B_HVOut_TRx_EN))
			{
				ADC_Calc.Branch=14;
				break;
			}
			
			ADC_VrefSourceConfig(ADC_Reference_Voltage_3V);
			ADC_CHSRStatusConfig(ADC_InputMode_Single,ADC_Offex_Normal);
			ADC_ChannelSwitch(ADC_Channel_4);
			break;
		case 13:
			if(ADC_Common() == RESET)
				break;
			
			AP_QCOutB.R_DMxVol = ADC_Calc.Sum;
			break;	
			
		case 14://AIN2N
			if(AP_QCOutB.B_HVOut_TRx_EN)
			{
				ADC_Calc.Branch=0;
				break;
			}
			ADC_VrefSourceConfig(ADC_Reference_Voltage_3V);
			ADC_CHSRStatusConfig(ADC_InputMode_Single,ADC_Offex_Exchange);
			ADC_ChannelSwitch(ADC_Channel_5);
			break;
		case 15:
			if(ADC_Common() == RESET)
				break;
			
			AP_QCOutB.R_DPxVol = ADC_Calc.Sum;
			break;			
			
		default:
			ADC_Calc.Branch = 0;
			break;
	}
}

void ADC_ChannelSwitch(uint8_t Channel){
	ADC_Calc.Channel = Channel;
	ADC_ChannelConfig(Channel,ADC_SampleCycle);
	ADC_SoftwareStartConvCmd();
	ADC_ClearFlag(ADC_FLAG_ADF);
	ADC_Calc.Branch++;
}

FlagStatus ADC_Common(void){
	uint16_t Temp;
	
	if(ADC_Calc.ErrorTime >= ADC_Error_Time){
		ADConvertInit();		//发生错误,重新初始化AD模块
		return RESET;
	}
	
	if(ADC_GetSoftwareStartConvStatus())	
		return RESET;
	ADC_ClearFlag(ADC_FLAG_ADF);
	ADC_Calc.ErrorTime = 0;
	
	if(ADC_Calc.Count++ < 2){
		ADC_Calc.Sum = 0;
		ADC_Calc.MaxData = 0;
		ADC_Calc.MinData = 0xFFFF;
		
		ADC_SoftwareStartConvCmd();
		return RESET;
	}else{
		Temp = (*(&(ADC->ADDR0)+ADC_Calc.Channel))&0xFFF;
		ADC_Calc.Sum += Temp;
		ADC_SoftwareStartConvCmd();
		
		if(Temp > ADC_Calc.MaxData)
			ADC_Calc.MaxData = Temp;
		if(Temp <  ADC_Calc.MinData)
			ADC_Calc.MinData = Temp;
		
		if(ADC_Calc.Count < 12)
			return RESET;
		
		ADC_Calc.Count = 0;		
		
		if(ADC_Calc.Sum > (ADC_Calc.MinData + ADC_Calc.MaxData)){
			ADC_Calc.Sum -= ADC_Calc.MinData;
			ADC_Calc.Sum -= ADC_Calc.MaxData;
		}else{
			ADC_Calc.Sum = 0;
		}
		
		ADC_Calc.bPseudo = RESET;
		if(ADC_Calc.Sum >= 4)
			ADC_Calc.bPseudo = SET;
		
		ADC_Calc.Sum >>= 3;
		ADC_Calc.Branch++;
		return SET;		
	}	
}

/**
  * @brief  滑动平均
  * @param  ADVal: 当前采样的AD值
  * @param  pADSum: 累加和指针
  * @param  ADAverage: 上一次平滑滤波的平均
  * @param  Times: 平滑滤波的次数
  * @retval 本次平滑滤波的平均值
  */
uint16_t Slide_Average(uint16_t ADVal,uint32_t * pADSum,uint16_t ADAverage,uint8_t Times){
	if(*pADSum == 0)
		*pADSum = ADVal;
	
	if(*pADSum > ADAverage)
		*pADSum -= ADAverage;
	else
		*pADSum = 0;

	*pADSum += ADVal;	
	return (*pADSum)/Times;
}

void Polling_ErrorTime(void){
	if(ADC_Calc.ErrorTime<100)
		ADC_Calc.ErrorTime ++;
}

void Reset_ErrorTime(void){
	ADC_Calc.ErrorTime=10;
}

