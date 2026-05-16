#ifndef __MAIN_H
#define __MAIN_H

#include "stdint.h"

#define	K_Simulation		1		
#define	K_PowerLim			0	
#define	K_Temp_Protect		0
#define	K_QCInput_Control	1
#define	K_QC1Input_Control	1
#define	K_QCOutput_Control	1

#define	K_Battery_Num2		0		//2串电芯
#define	K_Battery_Num3		1		//3串电芯
#define	K_Battery_Num4		0		//4串电芯

//===============================================
//IO口定义
//===============================================
//-----------------------------------------------
//QC使能控制:PA11
#define PT_QC_EN			GPIOA
#define IO_QC_EN			GPIO_Pin_11
#define PIN_QC_EN			GPIO_PinSource11


#define	B_Time_1ms			R_Time_Flag.b00
#define	B_DFP_Done			R_Time_Flag.b01
#define	B_UFP_Done			R_Time_Flag.b02
#define	B_Time_500us		R_Time_Flag.b08

//mv/ma为单位
#define VOLT_3V3			3300
#define VOLT_4V5			4500
#define VOLT_5V				5000
#define VOLT_6V				6000
#define VOLT_9V				9000
#define VOLT_12V			12000
#define VOLT_15V			15000
#define VOLT_11V			11000
#define VOLT_20V			20000

#define CURR_1A0			1000
#define CURR_1A5			1500
#define CURR_1A6			1600
#define CURR_2A0			2000
#define CURR_2A2			2250
#define CURR_2A4			2400
#define CURR_2A5			2500
#define CURR_3A0			3000
#define CURR_4A0			4000
#define CURR_5A0			5000

#define VID					0x2DC0ul
#define PID					0x020Bul
#define XID					0x00000000ul
#define SVID				0xFF00ul
#define FW_VERSION			0x30ul
#define HW_VERSION			0x10ul

//--------------------------------------------
//SourceCap数据  
//B19...10,电压值单位50mv;B9...0,电流值单位10mA
#define C_SourceCapH_Cnt			7		
#define C_SourceCapH_PPS_Place		6	

#define C_SourceCapH_Data0			(0x280<<20) + ( VOLT_5V/50<<10) + CURR_2A4/10	// 5V/2.4A
#define C_SourceCapH_Data1			(0x000<<20) + ( VOLT_9V/50<<10) + CURR_3A0/10	// 9V/2.0A
#define C_SourceCapH_Data2			(0x000<<20) + (VOLT_12V/50<<10) + CURR_3A0/10	//12V/2.0A
#define C_SourceCapH_Data3			(0x000<<20) + (VOLT_15V/50<<10) + CURR_2A5/10	//15V/2.5A
#define C_SourceCapH_Data4			(0x000<<20) + (VOLT_20V/50<<10) + CURR_2A2/10	//20V/2.25A
//B24...17,电压最大值单位100mv;B15...8,电压最小值单位100mv;电流最大值单位50mA
#define C_SourceCapH_PPS1			(0x60ul<<25) +((VOLT_6V/100)<<17) + ((VOLT_3V3/100)<<8) + CURR_2A5/50 
#define C_SourceCapH_PPS2			(0x60ul<<25) +((VOLT_11V/100)<<17) + ((VOLT_3V3/100)<<8) + CURR_4A0/50 

#define C_SourceCapL_Cnt			1		
#define C_SourceCapL_PPS_Place		6	

#define C_SourceCapL_Data0			(0x280<<20) + ( VOLT_5V/50<<10) + CURR_3A0/10	// 5V/2.4A
#define C_SourceCapL_Data1			(0x000<<20) + ( VOLT_9V/50<<10) + CURR_3A0/10	// 9V/3A
#define C_SourceCapL_Data2			(0x000<<20) + (VOLT_12V/50<<10) + CURR_2A5/10	//12V/2.5A
#define C_SourceCapL_Data3			(0x000<<20) + (VOLT_15V/50<<10) + CURR_2A0/10	//15V/2A
#define C_SourceCapL_Data4			(0x000<<20) + (VOLT_20V/50<<10) + CURR_1A5/10	//20V/1.5A

//--------------------------------------------
//SinkCap数据  
//B19...10,电压值单位50mv;B9...0,电流值单位10mA

#define C_SinkCapH_Cnt				2	
#define C_SinkCapL_Cnt				1	

#define C_SinkCapH_Data0			(0x380<<20) + ( VOLT_5V/50<<10) + CURR_3A0/10 	// 5V/3.0A
#define C_SinkCapH_Data1			(0x000<<20) + (VOLT_20V/50<<10) + CURR_2A0/10 	//20V/2.25A
#define C_SinkCapH_Data2			(0x000<<20) + (VOLT_12V/50<<10) + CURR_2A5/10 	//9V/2.5A





typedef struct 
{
    unsigned char	b00:1;
    unsigned char	b01:1;
    unsigned char	b02:1;
    unsigned char	b03:1;
    unsigned char	b04:1;
    unsigned char	b05:1;
    unsigned char	b06:1;
    unsigned char	b07:1;
	  unsigned char	b08:1;
} IsrFlag_Char;


typedef struct 
{
    unsigned long	b00:1;
    unsigned long	b01:1;
    unsigned long	b02:1;
    unsigned long	b03:1;
    unsigned long	b04:1;
    unsigned long	b05:1;
    unsigned long	b06:1;
    unsigned long	b07:1;
    unsigned long	b08:1;
    unsigned long	b09:1;
    unsigned long	b0a:1;
    unsigned long	b0b:1;
    unsigned long	b0c:1;
    unsigned long	b0d:1;
    unsigned long	b0e:1;
    unsigned long	b0f:1;
    unsigned long	b10:1;
    unsigned long	b11:1;
    unsigned long	b12:1;
    unsigned long	b13:1;
    unsigned long	b14:1;
    unsigned long	b15:1;
    unsigned long	b16:1;
    unsigned long	b17:1;
    unsigned long	b18:1;
    unsigned long	b19:1;
    unsigned long	b1a:1;
    unsigned long	b1b:1;
    unsigned long	b1c:1;
    unsigned long	b1d:1;
    unsigned long	b1e:1;
    unsigned long	b1f:1;
} IsrFlag_Long;

extern volatile IsrFlag_Char  	R_Time_Flag;

void F_TypeC_Attached_SRC_Deal(void);
void F_TypeC_NoDetect_Deal(void);
void F_TypeC_Attached_SNK_Deal(void);
void F_TypeC_Hard_Reset_Deal(void);
void BSP_VbusDisc_Deal(void);
void BSP_VbusDisc_DealEnd(void);
void F_TypeC_PR_Swap_Deal(void);
void typec_send_pr_swap(void);

//===============================================
//寄存器定义
//===============================================
typedef struct{			
	struct{
		uint8_t FirstOnMode2:	1;
		uint8_t First1S_OK:		1;
		uint8_t Error_En:		1;	
	
	}Bits;
}TypeOfTimeFlag;

extern TypeOfTimeFlag TimeFlag;


typedef union{
	uint8_t State;
	struct{
		uint8_t OutPut_Reset:	1;
		__IO uint8_t DFP_OK:	1;
		uint8_t CC_EN:			1;
		uint8_t Head_Reset:		1;	
		uint8_t DiscOutVol:		1;
		uint8_t Sleep_Enter:	1;
		uint8_t SYS_PR_Source_PR_Swap: 1;
		uint8_t VbusDeal_Flag: 	1;
		
	}Bits;
}TypeOfStateFlag;

extern TypeOfStateFlag StateFlag;

//extern uint8_t R_MainBranch,R_100msBranch,R_1sBranch;
extern uint8_t R_SC8812AInt_Status;
extern uint8_t R_Error_Time,R_PPS_Request_Volt_BK;
extern uint32_t R_PPS_Request_Cur_BK;
extern uint16_t R_VbusVol_Value,R_VbatVol_Value,R_IbusCur_Value,R_IbatCur_Value;
//extern  TypeOf_TypeC AP_TypeCA;
extern  TypeOf_TypeC AP_TypeCB; 
//extern  TypeOf_PD	 AP_PDA;
extern  TypeOf_PD	 AP_PDB;
#endif

