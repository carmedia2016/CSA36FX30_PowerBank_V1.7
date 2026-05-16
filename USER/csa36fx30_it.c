/* 
 * Copyright(C)
 * By Chipsea Technology Ltd.
 * All right reserved..
 */

/* Includes ------------------------------------------------------------------*/
#include "global_define.h"

/** @addtogroup Template_Project
  * @{
  */

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/**
  * @brief  This function handles NMI exception.
  * @param  None
  * @retval None
  */
void NMI_Handler(void)
{
}

void HardFault_Handler(void)
{
  /* Go to infinite loop when Hard Fault exception occurs */
  while (1)
  {
  }
}

void SVC_Handler(void)
{
  /* Go to infinite loop when Memory Manage exception occurs */
  while (1)
  {
  }
}

void PendSV_Handler(void)
{
  /* Go to infinite loop when Bus Fault exception occurs */
  while (1)
  {
  }
}

void SysTick_Handler(void)
{
	 B_Time_1ms = 1;
	 AP_QCOutA.B_HVTime_1ms = 1;
	 SysTickIntCnt++;
	 F_TypeC_Time(&AP_TypeCB);
	 F_PD_IT_SysTick(&AP_PDB,&AP_TypeCB);
}

void BOD_IRQHandler(void)
{
}

void WDT_IRQHandler(void)
{
}

void EINT0_IRQHandler(void)
{
	
}

void EINT1_IRQHandler(void)
{
 
}

void EINT2_IRQHandler(void)
{
 
}

void GPAB_IRQHandler(void)
{
	if(PT_FCP_SDA0->PX_ISRC & IO_FCP_SDA0){//if(GPIO_GetEXITFlagStatus(PT_FCP_SDA0,IO_FCP_SDA0)){
		PT_FCP_SDA0->PX_ISRC |= IO_FCP_SDA0;//GPIO_ClearEXITFlag(PT_FCP_SDA0,IO_FCP_SDA0);
		FCP_Read_Data(&AP_QCOutA);	
	}	
	if(PT_FCP_CLK0->PX_ISRC & IO_FCP_CLK0){//if(GPIO_GetEXITFlagStatus(PT_FCP_SDA0,IO_FCP_SDA0)){
		PT_FCP_CLK0->PX_ISRC |= IO_FCP_CLK0;//GPIO_ClearEXITFlag(PT_FCP_SDA0,IO_FCP_SDA0);
		AP_QCOutA.B_HVOut_TRx_IdeCode_Cnt ++;	
	}		
	if(GPIO_GetEXITFlagStatus(GPIOB,GPIO_Pin_7)){
		GPIO_ClearEXITFlag(GPIOB,GPIO_Pin_7);
	}
	if(GPIO_GetEXITFlagStatus(GPIOB, GPIO_Pin_11)){
		GPIO_ClearEXITFlag(GPIOB, GPIO_Pin_11);
	}
}

void TMR0_IRQHandler(void)
{
 	TIM_ClearITflag(TIM0); 
	TIM_Cmd(TIM0,DISABLE);  
	TIM_ITConfig(TIM0,DISABLE);
	FCP_Send_Deal(&AP_QCOutA);	
}

void TMR1_IRQHandler(void)
{
	TIM_ClearITflag(TIM1);  
}

void TMR2_IRQHandler(void)
{
 
}

void UART0_IRQHandler(void)
{
 
}

void SPI0_IRQHandler(void)
{
 
}

void I2C0_IRQHandler(void)
{
 
}

void UPD0_IRQHandler(void)
{
 
}

void UPD1_IRQHandler(void)
{
	//======================发送超时中断使能位============================================
	if(PD_GetITStatus(AP_PDB.Initial,PD_FLAG_TMOUTIE))	
	{
		if(PD_GetFlagStatus(AP_PDB.Initial,PD_FLAG_TMOUTIF))
		{
			PD_ClearFlag(AP_PDB.Initial,PD_FLAG_TMOUTIF);
			//发送超时中断使能位
//			UPD1->TX_HEAD &= ~0x0000001F;
			F_PD_IT_TMOUTIE(&AP_PDB);
				
		}
	}
	//======================发送中断使能位============================================
	if(PD_GetITStatus(AP_PDB.Initial,PD_FLAG_TXIE))	
  {		
		if(PD_GetFlagStatus(AP_PDB.Initial,PD_FLAG_TXIF))
		{
			PD_ClearFlag(AP_PDB.Initial,PD_FLAG_TXIF);
			//发送中断使能位
			F_PD_IT_TXIE(&AP_PDB,&AP_TypeCB);
			
		}
	}
	if(PD_GetITStatus(AP_PDB.Initial,PD_FLAG_RXIE))	
	{
		if(PD_GetFlagStatus(AP_PDB.Initial,PD_FLAG_RXIF))
		{
			PD_ClearFlag(AP_PDB.Initial,PD_FLAG_RXIF);
			
			F_PD_Receive_Deal(&AP_PDB,&AP_TypeCB);
			if(B_DFP_Done)
			{			
					if(((PDB->PD_SOP & 0x00000200)>>8) != 0x00000002)
					{
						GPIO_WriteBit(PT_QC_EN,PIN_QC_EN,Bit_RESET);
						StateFlag.Bits.DFP_OK=1;
						AP_QCOutA.HVInput.K_HVScan_EN =0;
						AP_QCOutA.HVInput.K_HVScan_DIR = C_HVDisCharge;
						HV_Control(&AP_QCOutA);
					}
			}
		
			if(B_UFP_Done)
			{
				AP_QCOutA.HVInput.K_HVScan_EN =0;
				AP_QCOutA.HVInput.K_HVScan_DIR = C_HVCharge;
				HV_Control(&AP_QCOutA);						
			}
		}	
	}
	
	if(PD_GetITStatus(AP_PDB.Initial,PD_FLAG_CCIDLEIE))
	{
		if(PD_GetFlagStatus(AP_PDB.Initial,PD_FLAG_CCIDLEIF))
		{
			PD_ClearFlag(AP_PDB.Initial,PD_FLAG_CCIDLEIF);
			//CC口控制中断使能位
			
		}
	}
	if(PD_GetITStatus(AP_PDB.Initial,PD_FLAG_BISTEXIE))
	{
		if(PD_GetFlagStatus(AP_PDB.Initial,PD_FLAG_BISTEXIF))
		{
			PD_ClearFlag(AP_PDB.Initial,PD_FLAG_BISTEXIF);
			//BIST模式退出中断使能位
			
			
		}
	}
	if(PD_GetITStatus(AP_PDB.Initial,PD_FLAG_RXBRKNIE))
	{
		if(PD_GetFlagStatus(AP_PDB.Initial,PD_FLAG_RXBRKNIF))
		{
			PD_ClearFlag(AP_PDB.Initial,PD_FLAG_RXBRKNIF);
			//接收异常中断使能位
			
			
		}
	}
	if(PD_GetITStatus(AP_PDB.Initial,PD_FLAG_RFIFOOVIE))	
	{ 
		if(PD_GetFlagStatus(AP_PDB.Initial,PD_FLAG_RFIFOOVIF))
		{
			PD_ClearFlag(AP_PDB.Initial,PD_FLAG_RFIFOOVIF);
			//RXFIFO溢出中断使能位
			
			
		}
	}
	if(PD_GetITStatus(AP_PDB.Initial,PD_FLAG_TFIFOFIE))
	{
		if(PD_GetFlagStatus(AP_PDB.Initial,PD_FLAG_TFIFOFIF))
		{
			PD_ClearFlag(AP_PDB.Initial,PD_FLAG_TFIFOFIF);
			//发送FIFO满中断使能位
			
			
		}
	}

}

void ADC_IRQHandler(void)
{
 
}

void DAC_IRQHandler(void)
{
 
}

void ACMP0_IRQHandler(void)
{
 
}

void ACMP1_IRQHandler(void)
{
 
}

void PD_WU_IRQHandler(void)
{
 
}

void TYPEC_IRQHandler(void)
{
 	if(TypeC_GetITStatus (TypeC_IF_SCNB))
	{	
		TypeC_ClearITFlag (TypeC_IF_SCNB);
		
	}
}




/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
