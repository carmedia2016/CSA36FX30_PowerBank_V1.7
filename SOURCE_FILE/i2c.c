#include "global_define.h"

uint8_t BSP_I2C_QC1Check(void);
void BSP_I2C_QC1Short_ON(void);
void BSP_I2C_QC1Short_OFF(void);		

//-----------------------------------------------
//I2C驱动
void BSP_I2C_Start(void);
void BSP_I2C_Stop(void);
void BSP_I2C_WriteByte(uint8_t data);
uint8_t BSP_I2C_ReadByte(void);

void BSP_I2C_Power_Control(void);	
uint8_t BSP_I2C_QC1Check(void);
void BSP_I2C_QC1Short_ON(void);
void BSP_I2C_QC1Short_OFF(void);		

uint16_t R_Vbus_Reg;
uint8_t R_Vbus_Reg_H,R_Vbus_Reg_L;

//===============================================
//I2C协议----起始信号
//===============================================
void BSP_I2C_Start(void)
{
	GPIOB->PX10_DOUT =1;//GPIO_WriteBit(PT_I2C_SDA,PIN_I2C_SDA,Bit_SET);	

	GPIOA->PX0_DOUT =1;//GPIO_WriteBit(PT_I2C_SCL,PIN_I2C_SCL,Bit_SET);	
	
	GPIOB->PX10_DOUT =0;//GPIO_WriteBit(PT_I2C_SDA,PIN_I2C_SDA,Bit_RESET);	
	
	GPIOA->PX0_DOUT =0;//GPIO_WriteBit(PT_I2C_SCL,PIN_I2C_SCL,Bit_RESET);	
}

//===============================================
//I2C协议----结束信号
//===============================================
void BSP_I2C_Stop(void)
{
	GPIOB->PX10_DOUT =0;//GPIO_WriteBit(PT_I2C_SDA,PIN_I2C_SDA,Bit_RESET);	
	
	GPIOA->PX0_DOUT =0;//GPIO_WriteBit(PT_I2C_SCL,PIN_I2C_SCL,Bit_RESET);	
	
	GPIOA->PX0_DOUT =1;//GPIO_WriteBit(PT_I2C_SCL,PIN_I2C_SCL,Bit_SET);	
	
	GPIOB->PX10_DOUT =1;//GPIO_WriteBit(PT_I2C_SDA,PIN_I2C_SDA,Bit_SET);	
	
}

//===============================================
//I2C协议----写字节
//===============================================
void BSP_I2C_WriteByte(uint8_t data)
{
	uint8_t R_Count;
	
	GPIOB->PX10_DOUT =1;//GPIO_WriteBit(PT_I2C_SDA,PIN_I2C_SDA,Bit_SET);		
	
	for(R_Count=8;R_Count>0;R_Count--)
	{
		GPIOA->PX0_DOUT =0;//GPIO_WriteBit(PT_I2C_SCL,PIN_I2C_SCL,Bit_RESET);			
		
		if(data & 0x80)
		{
			GPIOB->PX10_DOUT =1;//GPIO_WriteBit(PT_I2C_SDA,PIN_I2C_SDA,Bit_SET);	
					
		}
		else
		{
			GPIOB->PX10_DOUT =0;//GPIO_WriteBit(PT_I2C_SDA,PIN_I2C_SDA,Bit_RESET);	
		
		}
		
		GPIOA->PX0_DOUT =1;//GPIO_WriteBit(PT_I2C_SCL,PIN_I2C_SCL,Bit_SET);
		
		data <<= 1;
	}    

	GPIOA->PX0_DOUT =0;//GPIO_WriteBit(PT_I2C_SCL,PIN_I2C_SCL,Bit_RESET);	

	__set_PRIMASK(1);
	GPIOB->PX_PMD &= ~(3<<(10*2));	
	GPIOB->PX_PMD |=(GPIO_Mode_IN<<(10*2));//GPIO_ModeConfig(PT_I2C_SDA,PIN_I2C_SDA,GPIO_Mode_IN);
	__set_PRIMASK(0);
	
	GPIOA->PX0_DOUT =1;//GPIO_WriteBit(PT_I2C_SCL,PIN_I2C_SCL,Bit_SET);
	
	GPIOA->PX0_DOUT =0;//GPIO_WriteBit(PT_I2C_SCL,PIN_I2C_SCL,Bit_RESET);
	
	GPIOB->PX10_DOUT =1;//GPIO_WriteBit(PT_I2C_SDA,PIN_I2C_SDA,Bit_SET);
	
	__set_PRIMASK(1);	
	GPIOB->PX_PMD &= ~(3<<(10*2));
	GPIOB->PX_PMD |=(GPIO_Mode_OUT_PP<<(10*2));//GPIO_ModeConfig(PT_I2C_SDA,PIN_I2C_SDA,GPIO_Mode_OUT_PP);;
	__set_PRIMASK(0);	
}

//===============================================
//I2C协议----读字节
//===============================================
uint8_t BSP_I2C_ReadByte(void)
{
	uint8_t R_Count,data=0;

	__set_PRIMASK(1);	
	GPIOB->PX_PMD &= ~(3<<(10*2));	
	GPIOB->PX_PMD |=(GPIO_Mode_IN<<(10*2));//GPIO_ModeConfig(PT_I2C_SDA,PIN_I2C_SDA,GPIO_Mode_IN);
	__set_PRIMASK(0);
	
	for(R_Count=8;R_Count>0;R_Count--)
	{
		data <<= 1;
		
		GPIOA->PX0_DOUT =1;//GPIO_WriteBit(PT_I2C_SCL,PIN_I2C_SCL,Bit_SET);		

		if(GPIO_ReadInputDataBit(PT_I2C_SDA,PIN_I2C_SDA))
		{
			data++;				
		}
		GPIOA->PX0_DOUT =0;//GPIO_WriteBit(PT_I2C_SCL,PIN_I2C_SCL,Bit_RESET);
	}    
	GPIOB->PX10_DOUT =1;//GPIO_WriteBit(PT_I2C_SDA,PIN_I2C_SDA,Bit_SET);	

	__set_PRIMASK(1);	
	GPIOB->PX_PMD &= ~(3<<(10*2));	
	GPIOB->PX_PMD |=(GPIO_Mode_OUT_PP<<(10*2));//GPIO_ModeConfig(PT_I2C_SDA,PIN_I2C_SDA,GPIO_Mode_OUT_PP);
	__set_PRIMASK(0);
	
	GPIOA->PX0_DOUT =1;//GPIO_WriteBit(PT_I2C_SCL,PIN_I2C_SCL,Bit_SET);	
	
	GPIOA->PX0_DOUT =0;//GPIO_WriteBit(PT_I2C_SCL,PIN_I2C_SCL,Bit_RESET);
			
	return 	data;
}

//===============================================
//I2C协议----写寄存器
//===============================================
void BSP_I2C_WriteReg(uint8_t WriteAdd,uint8_t WriteData)
{	
	BSP_I2C_Start();	
	BSP_I2C_WriteByte(C_I2C_WriteAddR);
	BSP_I2C_WriteByte(WriteAdd);
	BSP_I2C_WriteByte(WriteData);	
	BSP_I2C_Stop();
}

//===============================================
//I2C协议----读寄存器
//===============================================
uint8_t BSP_I2C_ReadReg(uint8_t ReadAdd)
{	
	uint8_t ReadData=0;
	
	BSP_I2C_Start();	
	BSP_I2C_WriteByte(C_I2C_WriteAddR);
	BSP_I2C_WriteByte(ReadAdd);
	
	BSP_I2C_Start();	
	BSP_I2C_WriteByte(C_I2C_ReadAddR);
	ReadData = BSP_I2C_ReadByte();	
	BSP_I2C_Stop();
	
	return 	ReadData;
}

//===============================================
//I2C协议----QC1输入识别控制
//===============================================
void BSP_I2C_QC1IN_Control(uint8_t QC1IN_Data)
{	
	//-------------------------------------------
	//
	BSP_I2C_WriteReg(0x1a,QC1IN_Data);	
}

//===============================================
//I2C协议----充电使能!!!
//===============================================
void BSP_I2C_Buck_En(void)
{	
	//-------------------------------------------
	//使能CS8812A充电，PWM频率：300KHZ,死区时间：60ns
	BSP_I2C_WriteReg(0x09,0x06);
	
	//-------------------------------------------
	//充电电流1.0A
	R_ChargeCur_Data = C_CHIPSEA_ChargeCur_Init;
	BSP_I2C_WriteReg(0x05,C_CHIPSEA_ChargeCur_Init);
	
	//-------------------------------------------
	//限制IBAT=3A(Max)
	BSP_I2C_WriteReg(0x06,0x3f);
	
	//-------------------------------------------
	//充电自适应
	BSP_I2C_WriteReg(0x07,C_CHIPSEA_Buck_Vinreg5V);
	
	//-------------------------------------------
	//RATIO	
	BSP_I2C_WriteReg(0x08,C_CHIPSEA_RATIO);	
	
	//-------------------------------------------
	//充饱开关
	BSP_I2C_WriteReg(0x0a,0x91);
	
}


//===============================================
//I2C协议----放电使能!!!
//===============================================
void BSP_I2C_Boost_En(void)
{	
	//-------------------------------------------
	//输出5.25V
	BSP_I2C_WriteReg(0x01,C_CHIPSEA_Vout5VH_I);
	
	//-------------------------------------------
	//外部输出5.25V	
	BSP_I2C_WriteReg(0x03,C_CHIPSEA_Vout5VH_E);
	BSP_I2C_WriteReg(0x04,0x40);
	
	//-------------------------------------------
	//放电电流限制6.0A
	BSP_I2C_WriteReg(0x05,0xff);
	
	//-------------------------------------------
	//总功率限制IBAT=12A(Max)
	BSP_I2C_WriteReg(0x06,0xff);
	
	//-------------------------------------------
	//RATIO	
	BSP_I2C_WriteReg(0x08,C_CHIPSEA_RATIO);	
	
	//-------------------------------------------
	//输出电压基准设置
	if(Input.PDBoost) 
	{
		BSP_I2C_WriteReg(0x0a,0x81);
	}
	else
	{
		BSP_I2C_WriteReg(0x0a,0x91);
	}
	
	//-------------------------------------------
	//使能CS8812A放电，PWM频率：300KHZ,死区时间：20ns
	BSP_I2C_WriteReg(0x09,0x84);
}


//===============================================
//I2C协议----中断状态查询!!!
//===============================================
uint8_t BSP_I2C_IntCheck(uint8_t FirstOnFlag)
{
	uint8_t Readdata=0;
	
	Readdata = BSP_I2C_ReadReg(0x17);
	
	if(FirstOnFlag)
		Readdata &=0x48;

	return 	Readdata;
}

//===============================================
//初始化I2C
//===============================================
void BSP_I2C_Init(void)
{
	GPIO_WriteBit(PT_I2C_SCL,PIN_I2C_SCL,Bit_SET);
	GPIO_WriteBit(PT_I2C_SDA,PIN_I2C_SDA,Bit_SET);

	GPIO_ModeConfig(PT_I2C_SCL,PIN_I2C_SCL,GPIO_Mode_OUT_PP);	//推挽输出
	GPIO_ModeConfig(PT_I2C_SDA,PIN_I2C_SDA,GPIO_Mode_OUT_PP);	//推挽输出
	GPIO_PupdConfig(PT_I2C_SCL,PIN_I2C_SCL,GPIO_PuPd_UP);	
	GPIO_PupdConfig(PT_I2C_SDA,PIN_I2C_SDA,GPIO_PuPd_UP);
}

//===============================================
//I2C协议----电池电压查询
//===============================================
uint16_t BSP_I2C_VbatCheck(void)
{
	uint16_t Readdata=0;
	
	Readdata = BSP_I2C_ReadReg(0x0f);
	Readdata <<= 8;
	
	Readdata |= BSP_I2C_ReadReg(0x10);
	Readdata >>= 6;
	
	
	return 	Readdata;
}

//===============================================
//I2C协议----输出电压查询
//===============================================
uint16_t BSP_I2C_VbusCheck(void)
{
	uint16_t Readdata=0;
	
	Readdata = BSP_I2C_ReadReg(0x0d);
	Readdata <<= 8;
	
	Readdata |= BSP_I2C_ReadReg(0x0e);
	Readdata >>= 6;
	
	
	return 	Readdata;
}

//===============================================
//I2C协议----输出电压寄存器查询
//===============================================
uint16_t BSP_I2C_VbusRegCheck(void)
{
	uint16_t Readdata=0;
	
	Readdata = BSP_I2C_ReadReg(0x01);
	Readdata <<= 8;
	
	Readdata |= BSP_I2C_ReadReg(0x02);
	Readdata >>= 6;
	
	
	return 	Readdata;
}
//===============================================
//I2C协议----输出电流查询
//===============================================
uint16_t BSP_I2C_IbusCheck(void)
{
	uint16_t Readdata=0;
	
	Readdata = BSP_I2C_ReadReg(0x11);
	Readdata <<= 8;
	
	Readdata |= BSP_I2C_ReadReg(0x12);
	Readdata >>= 6;
	
	
	return 	Readdata;
}

//===============================================
//I2C协议----电池电流查询
//===============================================
uint16_t BSP_I2C_IbatCheck(void)
{
	uint16_t Readdata=0;
	
	Readdata = BSP_I2C_ReadReg(0x13);
	Readdata <<= 8;
	
	Readdata |= BSP_I2C_ReadReg(0x14);
	Readdata >>= 6;
	
	
	return 	Readdata;
}


//===============================================
//I2C协议----SC8812A初始化
//===============================================
void BSP_SC8812A_Init(void)
{	
	//-------------------------------------------
	//电池内阻：0mO,电池电压内部设定，3S电池，4.2V
	BSP_I2C_WriteReg(0x00,C_CHIPSEA_Bat);
	
	//-------------------------------------------
	//内部输出5.25V
	BSP_I2C_WriteReg(0x01,C_CHIPSEA_Vout5VH_I);		
	BSP_I2C_WriteReg(0x02,0x40);
	
	//-------------------------------------------
	//外部输出5.25V
	BSP_I2C_WriteReg(0x03,C_CHIPSEA_Vout5VH_E);	
	BSP_I2C_WriteReg(0x04,0x40);
	
	//-------------------------------------------
	//充电电流0.5A
	BSP_I2C_WriteReg(0x05,0x15);
	
	//-------------------------------------------
	//充电自适应
	BSP_I2C_WriteReg(0x07,0xdc);
	
	//-------------------------------------------
	//总功率限制IBAT=12A(Max)
	BSP_I2C_WriteReg(0x06,0xff);
	
	//-------------------------------------------
	//RATIO		
	BSP_I2C_WriteReg(0x08,C_CHIPSEA_RATIO);
	
	//-------------------------------------------
	//CTRL0_SET
	BSP_I2C_WriteReg(0x09,0x04);

	//-------------------------------------------
	//CTRL2_SET
	BSP_I2C_WriteReg(0x0b,0x08);
	
	//-------------------------------------------
	//CTRL3_SET
	BSP_I2C_WriteReg(0x0c,0x28);
	
	//-------------------------------------------
	//MASK
	BSP_I2C_WriteReg(0x19,0xf7);
	
	//-------------------------------------------
	//DP/DM设置
	BSP_I2C_WriteReg(0x1a,0x88);	
}

//===============================================
//I2C协议----SC8812A休眠
//===============================================
void BSP_SC8812A_Sleep(void)
{	
	//-------------------------------------------
	//充电电流0.5A
	BSP_I2C_WriteReg(0x05,0x15);
	
	//-------------------------------------------
	//充电自适应
	BSP_I2C_WriteReg(0x07,0xdc);
	
	//-------------------------------------------
	//CTRL0_SET
	BSP_I2C_WriteReg(0x09,0x04);
	
	//-------------------------------------------
	//CTRL3_SET
	BSP_I2C_WriteReg(0x0c,0x08);
	
	//-------------------------------------------
	//MASK
	BSP_I2C_WriteReg(0x19,0x87);
	
	//-------------------------------------------
	//DP/DM设置
	BSP_I2C_WriteReg(0x1a,0x88);
}

//===============================================
//I2C协议----OTG打开
//===============================================
void BSP_I2C_OTG_ON(void)
{	
	//-------------------------------------------
	//CTRL0_SET
	BSP_I2C_WriteReg(0x09,0x06);
	
	Charge.IbatLim_Deal=1;
	TimeFlag.Bits.First1S_OK=0;
	R_1sBranch = 0;
}

//===============================================
//I2C协议----OTG关闭
//===============================================
void BSP_I2C_OTG_OFF(void)
{	
	//-------------------------------------------
	//CTRL0_SET
	BSP_I2C_WriteReg(0x09,0x86);
}

//===============================================
//I2C协议----Micro充电打开
//===============================================
void BSP_I2C_MICRO_ON(void)
{	
	//-------------------------------------------
	//Micro充电打开
	BSP_I2C_WriteReg(0x0c,0x28|0x80);
}

//===============================================
//I2C协议----Micro充电关闭
//===============================================
void BSP_I2C_MICRO_OFF(void)
{	
	//-------------------------------------------
	//Micro充电关闭
	BSP_I2C_WriteReg(0x0c,0x28);
}

//===============================================
//I2C协议----充电电流控制
//===============================================
void BSP_I2C_ChargeCur_Control(uint8_t R_ChargeCur_Data)
{	
	//-------------------------------------------
	//充电电流设置
	BSP_I2C_WriteReg(0x05,R_ChargeCur_Data);
}


//===============================================
//I2C协议----充电自适应控制
//===============================================
	void BSP_I2C_Buck_Vinreg(void)
{	
	//-------------------------------------------
	//充电自适应
	uint8_t BuckVol=C_CHIPSEA_Buck_Vinreg5V;

	if(VoltFlag==C_QC9V_Flag) BuckVol=C_CHIPSEA_Buck_Vinreg9V;	
	if(VoltFlag==C_QC12V_Flag) BuckVol=C_CHIPSEA_Buck_Vinreg12V;
	if(VoltFlag==C_QC15V_Flag) BuckVol=C_CHIPSEA_Buck_Vinreg15V;
	if(VoltFlag==C_QC20V_Flag) BuckVol=C_CHIPSEA_Buck_Vinreg20V;

	//-------------------------------------------
	//充电温度过高动作			
	if(!Temp.ChargeTemp_OK)  BuckVol=220;
	//-------------------------------------------
	
	BSP_I2C_WriteReg(0x07,BuckVol);

}

//===============================================
//I2C协议----充电关闭
//===============================================
void BSP_I2C_Buck_Close(void)
{			
	//-------------------------------------------
	//充电自适应
	BSP_I2C_WriteReg(0x07,0xdc);
	
	//-------------------------------------------
	//充电电流0.5A
	BSP_I2C_WriteReg(0x05,0x15);
	
	//-------------------------------------------
	//死区时间：20ns
	BSP_I2C_WriteReg(0x09,0x04);

}


//===============================================
//I2C协议----关闭输出
//===============================================
void BSP_I2C_USB_AllOFF(void)
{	
	//-------------------------------------------
	//关闭输出
	BSP_I2C_WriteReg(0x0c,0x28);
}

//===============================================
//I2C协议----开全部输出
//===============================================
void BSP_I2C_USB_AllON(void)
{	
	//-------------------------------------------
	//开全部输出
	BSP_I2C_WriteReg(0x0c,0x68);
}

//===============================================
//I2C协议----升压后输出
//===============================================
void BSP_I2C_USB_ON(void)
{	
	//-------------------------------------------
	//升压后输出
	if(Input.PDBoost)
		BSP_I2C_WriteReg(0x0c,0x28);
	else
	{
		if(Input.Load1_IN)
			BSP_I2C_WriteReg(0x0c,0x68);
		else
			BSP_I2C_WriteReg(0x0c,0x28);
	}
}

//===============================================
//I2C协议----USB输出
//===============================================
void BSP_I2C_USB_En(void)
{	
	//-------------------------------------------
	//USB输出
	if(VoltFlag==C_QC5V_Flag)
	{
		if(Input.Load1_IN)
			BSP_I2C_WriteReg(0x0c,0x68);	
		else 
			BSP_I2C_WriteReg(0x0c,0x28);
	}
}

//===============================================
//I2C协议----输出电压调整
//===============================================
void BSP_I2C_OutVol_Control(uint8_t OutVol,uint8_t CHIPSEA_Vout5VH_I,uint8_t CHIPSEA_Vout9VH_I,uint8_t CHIPSEA_Vout12VH_I,uint8_t CHIPSEA_Vout15VH_I,uint8_t CHIPSEA_Vout20VH_I,uint8_t CHIPSEA_Vout5VH_E)
{	
	uint32_t OutVol_PPS,OutVol_PPS_H,OutVol_PPS_L;	
	if(AP_PDB.B_PPS_APDO)
	{
		R_PPS_Request_Volt_BK=AP_PDB.R_PPS_Request_Volt;
		R_PPS_Request_Cur_BK = ((((AP_PDB.R_PPS_Request_Cur * 50)/6)*256)/1000)- 1;	//Ibus_Limit_Set = (((Ibus_Limit)/((10mΩ/RS1)*IBUS_RATIO)*256) - 1	 RS1电路上为10mΩ,IBUS_RATIO初始化为6
		OutVol_PPS=((AP_PDB.R_PPS_Request_Volt*1000)/1009)+1;
		
		OutVol_PPS <<= 6;
		OutVol_PPS_H =OutVol_PPS;
		OutVol_PPS_L =OutVol_PPS;
		
		OutVol_PPS_H >>=8;
		OutVol_PPS_H &=0x00ff;
		
		OutVol_PPS_L &=0x00C0;
		
		BSP_I2C_WriteReg(0x03,OutVol_PPS_H);
		BSP_I2C_WriteReg(0x04,OutVol_PPS_L);
		BSP_I2C_WriteReg(0x0a,0x91);
		BSP_I2C_WriteReg(0x01,CHIPSEA_Vout5VH_I);
		BSP_I2C_WriteReg(0x05,R_PPS_Request_Cur_BK);
	}
	else if(AP_QCOutA.HVOutput.B_SCPScan_OK)
	{
		//例：Vout->5.0V, R_SCP_Vout =5000/20=250
		OutVol_PPS=(((AP_QCOutA.HVOutput.R_SCPOut_Vol*10+3000)*50)/1009)+1;  //OutVol_PPS =250*1000/1009+1=248    Vout =248*2*10.09 =5.0046V    注：10.09=1+100K/11K

		OutVol_PPS <<= 6;
		OutVol_PPS_H =OutVol_PPS;
		OutVol_PPS_L =OutVol_PPS;
		
		OutVol_PPS_H >>=8;
		OutVol_PPS_H &=0x00ff;
		
		OutVol_PPS_L &=0x00C0;
		
		BSP_I2C_WriteReg(0x03,OutVol_PPS_H);
		BSP_I2C_WriteReg(0x04,OutVol_PPS_L);
		BSP_I2C_WriteReg(0x0a,0x91);
		BSP_I2C_WriteReg(0x01,C_CHIPSEA_Vout5VH_I);
		BSP_I2C_WriteReg(0x05,0xff);
	}
	else if(AP_QCOutB.HVOutput.B_SCPScan_OK)
	{
		//例：Vout->5.0V, R_SCP_Vout =5000/20=250
		OutVol_PPS=(((AP_QCOutB.HVOutput.R_SCPOut_Vol*10+3000)*50)/1009)+1;  //OutVol_PPS =250*1000/1009+1=248    Vout =248*2*10.09 =5.0046V    注：10.09=1+100K/11K

		OutVol_PPS <<= 6;
		OutVol_PPS_H =OutVol_PPS;
		OutVol_PPS_L =OutVol_PPS;
		
		OutVol_PPS_H >>=8;
		OutVol_PPS_H &=0x00ff;
		
		OutVol_PPS_L &=0x00C0;
		
		BSP_I2C_WriteReg(0x03,OutVol_PPS_H);
		BSP_I2C_WriteReg(0x04,OutVol_PPS_L);
		BSP_I2C_WriteReg(0x0a,0x91);
		BSP_I2C_WriteReg(0x01,C_CHIPSEA_Vout5VH_I);
		BSP_I2C_WriteReg(0x05,0xff);
	}
	else if(AP_QCOutA.HVOutput.B_QC30Scan_OK)
	{
		BSP_I2C_WriteReg(0x01,AP_QCOutA.HVOutput.R_QC30Out_Vol);
		BSP_I2C_WriteReg(0x0a,0x81);
		BSP_I2C_WriteReg(0x05,0xff);
	}
	else if(AP_QCOutB.HVOutput.B_QC30Scan_OK)
	{			
			BSP_I2C_WriteReg(0x01,AP_QCOutB.HVOutput.R_QC30Out_Vol);
			BSP_I2C_WriteReg(0x0a,0x81);
			BSP_I2C_WriteReg(0x05,0xff);
	}
	else if(AP_QCOutA.HVOutput.B_VOOCScan_OK)
	{
		//例：Vout->5.0V, R_VOOC_Vout =(5000-3404)/26=100
		OutVol_PPS=(((AP_QCOutA.HVOutput.R_VOOCOut_Vol)*50)/1009)+1;  //OutVol_PPS =5000*(1000/20)/1009+1=248    Vout =248*2*10.09 =5.0046V    注：10.09=1+100K/11K

		OutVol_PPS <<= 6;
		OutVol_PPS_H =OutVol_PPS;
		OutVol_PPS_L =OutVol_PPS;
		
		OutVol_PPS_H >>=8;
		OutVol_PPS_H &=0x00ff;
		
		OutVol_PPS_L &=0x00C0;
		
		BSP_I2C_WriteReg(0x03,OutVol_PPS_H);
		BSP_I2C_WriteReg(0x04,OutVol_PPS_L);
		BSP_I2C_WriteReg(0x0a,0x91);
		BSP_I2C_WriteReg(0x01,C_CHIPSEA_Vout5VH_I);
		BSP_I2C_WriteReg(0x05,0xff);
	}
	else if(AP_QCOutB.HVOutput.B_VOOCScan_OK)
	{
		//例：Vout->5.0V, R_VOOC_Vout =(5000-3404)/26=100
		OutVol_PPS=(((AP_QCOutB.HVOutput.R_VOOCOut_Vol)*50)/1009)+1;  //OutVol_PPS =5000*(1000/20)/1009+1=248    Vout =248*2*10.09 =5.0046V    注：10.09=1+100K/11K

		OutVol_PPS <<= 6;
		OutVol_PPS_H =OutVol_PPS;
		OutVol_PPS_L =OutVol_PPS;
		
		OutVol_PPS_H >>=8;
		OutVol_PPS_H &=0x00ff;
		
		OutVol_PPS_L &=0x00C0;
		
		BSP_I2C_WriteReg(0x03,OutVol_PPS_H);
		BSP_I2C_WriteReg(0x04,OutVol_PPS_L);
		BSP_I2C_WriteReg(0x0a,0x91);
		BSP_I2C_WriteReg(0x01,C_CHIPSEA_Vout5VH_I);
		BSP_I2C_WriteReg(0x05,0xff);
	}	
	else
	{
		BSP_I2C_WriteReg(0x05,0xff);
		if(Input.PDBoost)
		{
			switch(OutVol)
			{
				case  1:
					BSP_I2C_WriteReg(0x01,CHIPSEA_Vout5VH_I);
					break;

				case 2:
					BSP_I2C_WriteReg(0x01,CHIPSEA_Vout9VH_I);
					break;

				case 3:
					BSP_I2C_WriteReg(0x01,CHIPSEA_Vout12VH_I);
					break;
				
				case 4:
					BSP_I2C_WriteReg(0x01,CHIPSEA_Vout15VH_I);
					break;
				
				case 5:
					BSP_I2C_WriteReg(0x01,CHIPSEA_Vout20VH_I);
					break;

				default:
					break;
			}
			BSP_I2C_WriteReg(0x0a,0x81);
		}
		else
		{
			BSP_I2C_WriteReg(0x03,CHIPSEA_Vout5VH_E);
			BSP_I2C_WriteReg(0x04,0x40);
			BSP_I2C_WriteReg(0x0a,0x91);
			BSP_I2C_WriteReg(0x01,CHIPSEA_Vout5VH_I);
		}
	}
}

 //===============================================
//I2C协议----关闭放电
//===============================================
void BSP_I2C_Boost_Close(void)
{			
	//-------------------------------------------
	//关闭USB-A输出
	BSP_I2C_WriteReg(0x0c,0x28);	
	
	//-------------------------------------------
	//充电自适应
	BSP_I2C_WriteReg(0x07,0xdc);
	
	//-------------------------------------------
	//关闭放电
	BSP_I2C_WriteReg(0x09,0x04);
}  

//===============================================
//I2C协议----QC状态查询
//===============================================
uint8_t BSP_I2C_QC1Check(void)
{
	uint8_t Readdata=0;
	
	Readdata = BSP_I2C_ReadReg(0x1b);
	
	Readdata &=0x0f;

	return 	Readdata;
}

//===============================================
//I2C协议----QC识别短路控制
//===============================================
void BSP_I2C_QC1Short_ON(void)
{	
	//-------------------------------------------
	//QC识别短路
	BSP_I2C_WriteReg(0x1b,0x10);	
}

void BSP_I2C_QC1Short_OFF(void)
{	
	//-------------------------------------------
	//QC识别断路
	BSP_I2C_WriteReg(0x1b,0x00);	
}

//===============================================
//SC8812A小电流检测 
//===============================================
void BSP_I2C_InitCur(void)
{	
//	uint8_t i=0;
	
	R_Ibus_SmallCurL=0;
						
//	for(i=0;i<16;i++)
//		R_Ibus_SmallCurL += BSP_I2C_IbusCheck();

//	R_Ibus_SmallCurL>>=4;
//	
//	R_Ibus_SmallCurL+=TypeC_SmallCur;
	R_Ibus_SmallCurL = C_TypeC_SmallCur;
	R_Ibus_SmallCurL2=R_Ibus_SmallCurL+2;
	R_Ibus_SmallCurH=R_Ibus_SmallCurL2+4;
}
