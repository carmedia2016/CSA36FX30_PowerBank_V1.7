#ifndef __QC_H
#define __QC_H
#include "csa36fx30.h"
#include "stdint.h"

//-----------------------------------------------
//PA7 DP0 FCP时钟定义
#define PT_FCP_CLK0			GPIOA				
#define IO_FCP_CLK0			GPIO_Pin_7			
#define PIN_FCP_CLK0		GPIO_PinSource7

//-----------------------------------------------
//PA6 DM0 FCP数据接口定义
#define PT_FCP_SDA0			GPIOA		
#define IO_FCP_SDA0			GPIO_Pin_6			
#define PIN_FCP_SDA0		GPIO_PinSource6

//-----------------------------------------------
//PA5  DP1 FCP时钟定义
#define PT_FCP_CLK1			GPIOA				
#define IO_FCP_CLK1			GPIO_Pin_5			
#define PIN_FCP_CLK1		GPIO_PinSource5

//-----------------------------------------------
//PA4  DM1 FCP数据定义
#define PT_FCP_SDA1			GPIOA				
#define IO_FCP_SDA1			GPIO_Pin_4			
#define PIN_FCP_SDA1		GPIO_PinSource4

//-----------------------------------------------
//FCP/AFC输入用户配置
#define	C_QC20IN_En		1						//QC2.0使能位  1:有QC2.0  0:无QC2.0		
#define C_QC20INVol		2						//QC2.0输出电压选择 1:5V  2:9V  3:12V			

#define	C_QC30IN_En		1						//QC3.0使能位 1:有QC3.0  0:无QC3.0		
#define C_QC30INVol		0x0168			//QC3.0 充电电压设定9.0V:(9000mV/25)			

#define	C_FCPIN_En		1						//FCP使能位 1:有FCP 0:无FCP			//外部使用
#define C_FCPINVol		1						//FCP输出电压选择 1:9V  2:12V				//外部使用

#define	C_AFCIN_En		1						//AFC使能位 1:有AFC 0:无AFC			//外部使用
#define C_AFCINVol		1						//AFC输出电压选择 1:9V  2:12V				//外部使用

//-----------------------------------------------
//VOOC线阻配置
#define C_CABLE_RES		400						//VOOC线材线阻阈值设定:单位mΩ

typedef enum
{
	C_QCOutA		= 0x00,       //DM0,DP0 通道
	C_QCOutB		= 0x01,       //DM1,DP1 通道                    
}QCOutx_TypeDef;

typedef enum
{
	C_HVCharge		= 0x00,   //充电模式
	C_HVDisCharge	= 0x01,   //放电模式                       
}HVDIRx_TypeDef;

//--------中间变量，忽略--------
typedef struct{
	struct{
		volatile uint8_t bit:	1;
		volatile uint8_t time:	7;
	}bitBuf[200];
	volatile uint8_t bitLength;
}TypeOfSendBitBuf;    

typedef struct{
	uint8_t buffer[16];
	uint8_t length;	
}TypeOfPreLoadBuf;

typedef struct{
	uint8_t buffer[19];
	uint8_t length;	
}TypeOfReadBuf;

typedef struct{
	volatile uint32_t Pluse_New_Value;
	volatile uint32_t Pluse_Old_Value;	
	volatile uint32_t Pluse_Value;	
}TypeOfReadPluse;
//--------中间变量，忽略--------

typedef struct{
	volatile 	uint8_t 		K_HVScan_EN;    //快充扫描使能		
	volatile 	HVDIRx_TypeDef 	K_HVScan_DIR;		//模式设置：充电模式: C_HVCharge 放电模式：C_HVDisCharge
	
	volatile 	uint8_t 		K_Vbus_HVFlag;		//VBUS>5V时，置1；VBUS<=5V时，清0；		
	
	volatile 	uint8_t 	K_QCIN_EN;   
	volatile 	uint8_t 	K_QC30IN_EN; 
	volatile 	uint8_t 	K_FCPIN_EN;  //FCP3.0充电使能
	volatile 	uint8_t 	K_SCPIN_EN;  //SCP3.0充电使能
	volatile 	uint8_t 	K_AFCIN_EN;  //AFC3.0充电使能

	volatile 	uint8_t 	R_QC20IN_Num; 
	volatile 	uint16_t 	R_QC30IN_Vol; 
	volatile 	uint8_t 	R_FCPIN_Num;  //FCP充电电压档位选择
	volatile 	uint8_t 	R_SCPIN_Vol;  //SCP电压档位选择
	volatile 	uint8_t 	R_AFCIN_Num;	//AFC充电电压档位选择
	
	volatile 	uint8_t 	K_QCOut_EN; //QC2.0放电使能
	volatile 	uint8_t 	K_QC30Out_EN; //QC3.0放电使能
	volatile 	uint8_t 	K_QC30OutLVol_EN; //内部变量忽略
	volatile 	uint8_t 	K_FCPOut_EN; //FCP放电使能
	volatile 	uint8_t 	K_SCPOut_EN; //SCP放电使能
	volatile 	uint8_t 	K_AFCOut_EN; //AFC放电使能
	volatile 	uint8_t 	K_VOOCOut_EN; //VOOC放电使能
	volatile 	uint8_t 	K_CABLEDet_EN; //USB线识别
}TypeOfHVInput;											

typedef struct{
	volatile 	uint8_t 	B_HVDCP_Flag;	
	
	volatile 	uint8_t 	B_QC20Scan_OK;
	volatile 	uint8_t 	B_QC30Scan_OK;
	volatile 	uint8_t 	B_FCPScan_OK;
	volatile 	uint8_t 	B_SCPScan_OK;
	volatile 	uint8_t 	B_AFCScan_OK;
	volatile 	uint8_t 	B_VOOCScan_OK;
	
	volatile 	uint8_t 	R_QC20Out_Num; //QC2.0电压放电电压档位选择
	volatile 	uint8_t 	R_QC30Out_Vol; //QC3.0放电电压
	volatile 	uint8_t 	R_FCPOut_Num; //FCP放电电压档位选择
	volatile 	uint8_t 	R_SCPOut_Vol; //SCP放电电压档位选择
	volatile 	uint8_t 	R_AFCOut_Num;	//AFC放电电压
	volatile 	uint16_t 	R_VOOCOut_Vol;
}TypeOfHVOutput;										

typedef struct{
	volatile 	uint8_t 	B_HVOut_ON; 
	volatile 	uint8_t 	B_HVOutOK_Flag1;
	volatile 	uint8_t 	B_HVOutOK_Flag2;
	volatile 	uint8_t 	B_HVOut_NG;
	volatile 	uint8_t 	B_AndroidOK;	
	
	volatile 	uint8_t 	B_DataIN_Scan;		//外部使用
	volatile 	uint8_t 	B_DataIN_Scan_OK;	
	volatile 	uint8_t 	B_DataIN_OvTime_Det;	
	volatile 	uint8_t 	B_DataIN_Wait_Ping_Reply;
	volatile 	uint8_t 	B_MasterPing;
	volatile 	uint8_t 	B_FC_Low;
	volatile 	uint8_t 	B_Wait_Master;	
	volatile 	uint8_t 	B_SendData_OK;		
	volatile 	uint8_t 	B_RecData_OK;	
	volatile 	uint8_t 	B_MasterPing_IN;
	volatile 	uint8_t 	B_FC_Low_IN;
	volatile 	uint8_t 	B_Wait_Slave;		
	volatile 	uint8_t 	B_MasterPing_IN_OK;
	volatile 	uint8_t 	B_FCPIN_Scan_NG;	
	
	volatile 	uint8_t 	B_Data_Scan;		//外部使用
	volatile 	uint8_t 	B_Data_Scan_OK;	
	volatile 	uint8_t 	B_SCP_Reset;			
	volatile 	uint8_t 	B_ReadData_OK;
	volatile 	uint8_t 	B_ReadData_End;
	volatile 	uint8_t 	B_ReadData_EN;
	volatile 	uint8_t 	B_FCP_Vbus_Check_EN;
	volatile 	uint8_t 	B_FCP_Try_9V_OK;
	volatile 	uint8_t 	B_ReadParity_Error;	
	
	volatile 	uint8_t 	R_BitNum;
	volatile 	uint8_t 	R_ReadData_Count;
	volatile 	uint8_t 	R_ReadData;
	volatile 	uint8_t 	R_Parity;
	volatile 	uint8_t 	R_RecData_Cnt;
	volatile 	uint8_t 	R_SendPing_Cnt;	
	volatile 	uint8_t 	R_FCP_Vbus_Check_Cnt;
	volatile 	uint8_t 	R_Length;
	volatile 	uint8_t 	R_ReadByte;		
	volatile 	uint8_t 	R_Control0;
	volatile 	uint8_t 	R_Control1;
	volatile 	uint8_t 	R_VolLimitH;
	volatile 	uint8_t 	R_VolLimitL;
	volatile 	uint8_t 	R_CurLimitH;
	volatile 	uint8_t 	R_CurLimitL;
	volatile 	uint8_t 	R_StatusData0;
	volatile 	uint8_t 	R_StatusData1;
	volatile 	uint32_t 	R_SCP_Vsset;
	volatile 	uint32_t 	R_SCP_Isset;
	volatile 	uint32_t 	R_SCP_VssetH;
	volatile 	uint32_t 	R_SCP_VssetL;
	volatile 	uint32_t 	R_SCP_IssetH;	
	volatile 	uint32_t 	R_SCP_IssetL;	
	volatile  uint8_t	  R_SCP_Vbus_Compensate;	
	volatile 	uint8_t 	R_AFC5V_Cnt;
	volatile 	uint8_t 	R_AFC9V_Cnt;
	volatile 	uint8_t 	R_AFC12V_Cnt;
	volatile 	uint8_t 	R_FCPIN_Retry_Cnt;

	volatile 	uint16_t 	R_DPxVol;				//D+电压
	volatile 	uint16_t 	R_DMxVol;				//D-电压

	volatile 	uint8_t 	R_HVJud_Time;
	volatile 	uint16_t 	R_HVOutEnd_Time;
	volatile 	uint16_t 	R_HVOut_Time;
	volatile 	uint8_t 	R_HVOut_0V6_Flag;
	volatile 	uint8_t 	R_HVOut_WaitTime;	
	volatile 	uint8_t 	R_HVOut_Mode;
	volatile 	uint8_t 	R_HVOut_ModeBK;
	
	volatile 	uint8_t 	R_QC30_Step;
	volatile 	uint8_t 	R_QC30_IncCnt;
	volatile 	uint8_t 	R_QC30_DecCnt;	
	volatile 	uint8_t 	R_QC30_AddVol;
	volatile 	uint8_t 	R_QC30_SubVol;	
	
	volatile 	uint8_t 	B_HVIN_EN;
	volatile 	uint8_t 	B_HVIN_Out;
	volatile 	uint8_t 	B_HVIN_5V;
	volatile 	uint8_t 	B_HVIN_9V;
	volatile 	uint8_t 	B_HVIN_12V;
	volatile 	uint8_t 	B_HVIN_Mode;
	volatile 	uint8_t 	B_HVIN_ModeBK;
	volatile 	uint8_t 	B_HVIN_ModeAdd;
	volatile 	uint8_t 	B_HVIN_ModeSub;
	volatile 	uint8_t 	B_HVIN_ModeFall;
	
	volatile 	uint8_t 	R_HVIN_Num;
	volatile 	uint8_t 	R_HVIN_Time;
	volatile 	uint8_t 	R_QC30Wait_Time;
	volatile 	uint8_t 	R_HVIN_ModeTime;
	volatile 	uint8_t 	R_HVIN_QC30_Fail_Cnt;
	volatile 	uint8_t 	R_DataIN_OvTime_Cnt;
	volatile 	uint8_t 	B_QC_Scan_Reset;
	
	volatile 	uint8_t 	B_HVTime_100uS;
	volatile 	uint8_t 	B_HVTime_1ms;		//1ms计时标志
	volatile 	uint8_t 	R_HVTime_10ms;
	volatile 	uint16_t 	R_HVTime_100ms;
	volatile 	uint8_t 	R_HVTime_Request;
	volatile 	uint8_t 	R_HVTime_FCPRequest;	
	volatile 	uint16_t 	R_HV_VbusVol;			//vbus电压
	volatile 	uint16_t 	R_HV_IbusCur;			//ibus电流
	volatile 	uint8_t 	B_HV_WaitTime;
	
	volatile 	uint8_t 	B_HVOut_TRx_EN;			//外部使用
	volatile 	uint8_t 	B_HVOut_TRx_OK;	
	volatile 	uint8_t 	B_HVOut_TRx_HVEN;	
	volatile 	uint8_t 	B_HVOut_TRx_HVOK;	
	volatile 	uint8_t 	B_HVOut_TRx_PBEN;		
	volatile 	uint8_t 	B_HVOut_TRx_PBOK;	
	volatile 	uint16_t 	B_HVOut_TRx_Impedance;
	volatile 	uint8_t 	B_HVOut_TRx_Start;	
	volatile 	uint8_t 	B_HVOut_Tx;	
	volatile 	uint8_t 	B_HVOut_Rx;	
	volatile 	uint8_t 	R_HVOut_TxCnt;	
	volatile 	uint8_t 	R_HVOut_TxBuffer;		
	volatile 	uint16_t 	R_HVOut_RxBuffer;	
	volatile 	uint16_t 	R_HVOut_RxBuffer_BK;		
	volatile 	uint8_t 	B_HVOut_ReadData;	
	volatile 	uint8_t 	B_HVOut_ReadData_OK;		
	volatile 	uint8_t 	B_HVOut_ReadDataCnt;	
	volatile 	uint8_t 	B_HVOut_TxTask;		

	volatile 	uint8_t 	B_HVOut_TRx_VbusInc;	
	volatile 	uint8_t 	B_HVOut_TRx_VbusDec;	
	volatile 	uint8_t 	B_HVOut_TRx_VbusErr;	
	volatile 	uint16_t 	B_HVOut_TRx_CurMax;		
	volatile 	uint16_t 	B_HVOut_TRx_CurMin;	
	volatile 	uint16_t 	B_HVOut_TRx_BatVol;	
	volatile 	uint16_t 	B_HVOut_TRx_BatVol_BK;		
	volatile 	uint16_t 	B_HVOut_TRx_CCCurL;	
	volatile 	uint16_t 	B_HVOut_TRx_CCCurH;	
	volatile 	uint8_t 	B_HVOut_TRx_CCCur2A;	
	volatile 	uint8_t 	B_HVOut_TRx_CCCur3A;	
	volatile 	uint8_t 	B_HVOut_TRx_Reset;		//外部使用	
	volatile 	uint8_t 	B_HVOut_TRx_OTP;		//外部使用
	volatile 	uint8_t 	B_HVOut_TRx_OCP;		
	volatile 	uint8_t 	B_HVOut_TRx_SmallCurCnt;
	volatile 	uint8_t 	B_HVOut_TRx_USBNGCnt;	

	volatile 	uint8_t 	B_HVOut_TRx_IdeCode_Cnt;	//外部使用	
	volatile 	uint8_t 	B_HVOut_TRx_End_Cnt;
	
	volatile 	uint8_t 	B_HVOut_TRx_IDTask;	
	volatile 	uint8_t 	B_HVOut_TRx_IDWriteData;		
	volatile 	uint8_t 	B_HVOut_TRx_IDReadData;	
	//20190729
	volatile 	uint8_t   	B_HVOut_TRxID_EN;
	volatile 	uint8_t   	B_HVOut_TRx_VoocUsb;
	volatile 	uint8_t 	B_HVOut_TRx_RomIDTask;	
	volatile 	uint8_t 	B_HVOut_TRx_RomIDOk;
	volatile 	uint8_t 	B_HVOut_TRx_EpromIDOk;
	volatile 	uint8_t   	B_HVOut_TRx_IDResetOk;	
	volatile 	uint8_t   	B_HVOut_TRx_IDWriteDataOk;
	volatile 	uint8_t   	B_HVOut_TRx_IDReadDataOk;	
	volatile 	uint8_t 	B_HVOut_TRx_UsbIDTask;	
	volatile 	uint8_t 	B_HVOut_TRx_UsbIDDetOk;	
	uint8_t   	B_HVOut_TRx_RomIDBuf[8];
	uint8_t   	B_HVOut_TRx_EpromIDBuf[8];

	TypeOfSendBitBuf 		SendBitBuf;
	TypeOfPreLoadBuf 		PreLoadBuf;
	TypeOfReadBuf 			ReadBuf;
	TypeOfReadPluse 		ReadPluse;	
	TypeOfHVInput			HVInput;
	TypeOfHVOutput			HVOutput;

	QCOutx_TypeDef 			QCOutx;
	
}TypeOfQCOut;

#define READ_ID_CMD                      0x33
#define SKIP_ROM_CMD                     0xCC
#define EPROM_CMD                        0x0F
#define READ_PAGE_ID_CMD                 0xF0
#define FIELD_ID_CMD                     0xC3
#define ADDR_LOW                         0x20
#define ADDR_HIGH                        0x0
#define USB_AUTHEN_FAIL                   0
#define USB_AUTHEN_SUCCESS                1
#define USB_AUTHEN_BUSY                   2

extern	TypeOfQCOut 	 AP_QCOutA;
extern	TypeOfQCOut 	 AP_QCOutB;

void HV_Control(TypeOfQCOut* AP_QCOut);
uint8_t HV_Scan(TypeOfQCOut* AP_QCOut);
void FCP_Send_Deal(TypeOfQCOut* AP_QCOut);
void FCP_Read_Data(TypeOfQCOut* AP_QCOut);
extern uint8_t R_MainBranch,R_100msBranch,R_1sBranch;
extern void HV_Init(void);
extern void HV_Sleep(void);
 
//static inline void __set_PRIMASK(uint32_t priMask)
//{
//  register uint32_t __regPriMask         __ASM("primask");
//  __regPriMask = (priMask);
//}

#endif
