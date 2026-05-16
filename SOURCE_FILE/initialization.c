/* PROJECT NAME: CSA36FX30_PD_Demo				   */
/* CAMPANY     : Chipsea technologies Co., LTD.    */
/* LANGUAGE    : C                                 */
/* EDITOR      : Lai-yi-jia                        */
/* DATE        : 2018.03.01                        */
/*-------------------------------------------------*/
//
//-------------------------------------------------
//Include Header
#include "global_define.h"

//extern void RCC_HSICmd(FunctionalState NewState);
/*----------------------------------------------------------------------------
函数名称：F_MCU_Initialization
具体描述：初始化Mcu的配置
----------------------------------------------------------------------------*/
void F_MCU_Initialization(void)
{
	RCC_HSXInitTypeDef 	InitType;
	WWDG_InitTypeDef  WWDG_InitStruct;
	
	//================================================================
	//系统时钟RCC配置
	//================================================================
	RCC_HSICmd (ENABLE);	//打开内部高速24MZH时钟
	RCC_LSICmd (ENABLE);	//打开内部低速时钟
	
	InitType.RCC_XT_CFG = RCC_XT_CFG_OFF;
	InitType.RCC_XT_GM = RCC_XT_GM_H;
	InitType.RCC_XT_SCNT = RCC_XT_SCNT_4096;
	RCC_HSELSECmd (InitType,DISABLE);		//关闭外部晶振

	RCC_AHBPeriphClockCmd (RCC_AHBPeriph_GPIO | RCC_AHBPeriph_TICK,ENABLE); //开启PD1、GPIO、Tick时钟
	
	RCC_APBPeriphClockCmd (RCC_APBPeriph_DAC | RCC_APBPeriph_ADC | RCC_APBPeriph_ACMP01 | RCC_APBPeriph_TMR2
						  | RCC_APBPeriph_TMR1 | RCC_APBPeriph_TMR0 | RCC_APBPeriph_I2C | RCC_APBPeriph_UART0 | RCC_APBPeriph_WWDT, ENABLE);

	
	RCC_SysTickCLKConfig (RCC_SysTickCLK_HSI_DIV2); 	//Tick定时器选择内部 10K 作为时钟源
	RCC_HCLKConfig (RCC_HCLK_HSI, RCC_HCLKDIV_1);		//HCLK选取内部高速时钟作为时钟源，1分频
	RCC_TMR2CLKConfig (RCC_TMR2CLK_HSI);				//定时器2选HSI作为时钟源
	RCC_TMR1CLKConfig (RCC_TMR1CLK_HSI);				//定时器1选HSI作为时钟源
	RCC_TMR0CLKConfig (RCC_TMR0CLK_HSI);				//定时器0选HSI作为时钟源
	RCC_I2CCLKConfig (RCC_I2CCLK_HSI);					//IIC选HSI作为时钟源
	RCC_UARTCLKConfig (RCC_UARTCLK_HSI,RCC_UARTDIV_8);	//UART选HSI作为时钟源,8分频
	RCC_ADCCLKConfig (RCC_ADCCLK_HSI,RCC_ADCDIV_8);   	//ADC选HSI作为时钟源，8分频
	RCC_WWDTCLKConfig(RCC_WWDTCLK_HCLK_DIV2048);
	
	RCC_FRQDIVCLKConfig (RCC_FRQDIVCLK_HCLK, RCC_FDIV_2);

	//================================================================
	//开门狗配置
	//================================================================	
	WWDG_InitStruct.WWDG_WINCMP = 0x1f; 
	WWDG_InitStruct.WWDG_PERIODSEL = WWDG_PERIODSEL_10;
	WWDG_InitStruct.WWDG_WWDTIE = DISABLE;
	WWDG_InitStruct.WWDG_WWTEN = ENABLE;
	WWDG_Init (&WWDG_InitStruct);

	//================================================================
	//SysTick配置
	//================================================================
	SysTick_SetReload (11500);							//定时1ms


	//================================================================
	//电源管理单元配置
	//================================================================	
	PWR_VRINCmd (ENABLE);
	//Added  by dengxb,2018.12.13 for CSA36FX30AB
	GCR->METCH = 0x000001c0;
	//================================================================
	//GPIO配置
	//================================================================	
	
#if K_Simulation	

#else
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource1,GPIO_AF_GPIO);
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource2,GPIO_AF_GPIO);
#endif
	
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

	GPIO_ModeConfig(GPIOB,GPIO_PinSource11,GPIO_Mode_IN);		
	GPIO_PupdConfig(GPIOB,GPIO_PinSource11,GPIO_PuPd_UP);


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
	if(!Uart_tx)
	{
	GPIO_WriteBit(pnSEG6,Bit_RESET);
	GPIO_ModeConfig(pnSEG6,GPIO_Mode_OUT_PP);
	}
	GPIO_WriteBit(pnSEG7,Bit_RESET);
	GPIO_ModeConfig(pnSEG7,GPIO_Mode_OUT_PP);

	GPIO_WriteBit(GPIOB, GPIO_PinSource12, Bit_RESET);
	GPIO_ModeConfig(GPIOB, GPIO_PinSource12,GPIO_Mode_OUT_PP);
	
	GPIO_WriteBit(GPIOB, GPIO_PinSource2, Bit_RESET);
	GPIO_ModeConfig(GPIOB, GPIO_PinSource2,GPIO_Mode_OUT_PP);
	
	GPIO_WriteBit(GPIOB, GPIO_PinSource3, Bit_RESET);
	GPIO_ModeConfig(GPIOB, GPIO_PinSource3,GPIO_Mode_OUT_PP);
	
	GPIO_WriteBit(GPIOA, GPIO_PinSource3, Bit_RESET);
	GPIO_ModeConfig(GPIOA, GPIO_PinSource3,GPIO_Mode_OUT_PP);
	
	GPIO_WriteBit(PT_QC_EN,PIN_QC_EN,Bit_SET);
	GPIO_ModeConfig(PT_QC_EN,PIN_QC_EN,GPIO_Mode_OUT_PP);	//推挽输出	
	
	GPIO_WriteBit(PT_I2C_SCL,PIN_I2C_SCL,Bit_SET);
	GPIO_WriteBit(PT_I2C_SDA,PIN_I2C_SDA,Bit_SET);

	GPIO_ModeConfig(PT_I2C_SCL,PIN_I2C_SCL,GPIO_Mode_OUT_PP);	//推挽输出
	GPIO_ModeConfig(PT_I2C_SDA,PIN_I2C_SDA,GPIO_Mode_OUT_PP);	//推挽输出
	GPIO_PupdConfig(PT_I2C_SCL,PIN_I2C_SCL,GPIO_PuPd_UP);	
	GPIO_PupdConfig(PT_I2C_SDA,PIN_I2C_SDA,GPIO_PuPd_UP);
	
	
	GPIO_WriteBit(GPIOA,GPIO_PinSource2,Bit_RESET);
	GPIO_ModeConfig(GPIOA,GPIO_PinSource2,GPIO_Mode_OUT_PP);	//推挽输出

	//================================================================
	//比较器配置
	//================================================================	
	
	//================================================================
	//串口 配置
	//================================================================	
//#if K_Uart
//	UartInit();
//#endif
	 #if Uart_tx
	   UartInit();
   	#endif	
   
	//================================================================
	//中断配置
	//================================================================	
	SysTick_ITConfig (SysTick_TICKINT_Enable);							//开启Tick定时中断
	NVIC_IRQxEnable(IRQ_GPAB_INT);
	
		
	//================================================================
	//初始化完毕
	//================================================================	
	SysTick_CounterCmd (SysTick_Counter_Clear);
	SysTick_CounterCmd (SysTick_Counter_Enable);						//开启Tick定时器
 


	
}


/*----------------------------------------------------------------------------
函数名称：F_Initial_Ram
具体描述：初始化系统的配置
----------------------------------------------------------------------------*/
//void F_Initial_Ram(void)
//{
////	R_TypeC_Mode = C_Unattached_SNK;	
//	
//}



