#ifndef PD_Send_XXXX
#define PD_Send_XXXX
#include "stdint.h"
#include "csa36fx30_upd.h"
#include "csa36fx30_typec.h"
#include "csa36fx30_upd.h"
#include "csa36fx30_fsmc.h"
#include "csa36fx30_wwdg.h"
#include "csa36fx30_wdg.h"
#include "type_c.h"

//#define	PDx										PDB	
#define	PD_Provide_Only								0	

//============================================
#define	C_REV_1_0									0	
#define	C_REV_2_0									1	
#define	C_REV_3_0									2	

#define	C_Fix										0	
#define	C_APDO										0xC0

#define C_tHARDRST_NO_SRCCAP						400


typedef enum
{
	C_Free_Step				=   0x00,
	C_Source_Cap_5V_Step	=	0x01,		
	C_Disclidentity_Step	=	0x02,	
	C_Source_Cap_Step		=	0x03,		
	C_Read_Dr_Swap_Step		=	0x04,
	C_Send_Dr_Swap_Step		=	0x05,
	C_Read_Source_Cap_Step 	=	0x06,
	C_Read_Pr_Swap_Step		=	0x07,
	C_Send_Pr_Swap_Step		=	0x08,
	C_QC4_0_PPS_Step		=	0x09,
	C_PD3_0_PPS_Step		=	0x0A,
	C_Send_SoftRet_Step		=	0x0B,
	C_Send_Sink_Cap_Step	=	0x0C,
	C_Read_VCONN_Swap_Step	=	0x0D,
	C_SendGooDCRC_Step		=	0x0E,
	C_Not_Supported_DlySend_Step = 0x0F,
	C_Read_SoftRST_Step		=	0x10
}
PD_Step_TypeDef;


typedef enum
{
	C_Free_Send								=   0x00,
	C_Send_GotoMin							=	0x01,	
	C_Send_Accept							=	0x02,	
	C_Send_Reject							=	0x03,	
	C_Send_Ping								=	0x04,
	C_Send_PSReady							=	0x05,
	C_Send_GetSourecap						=	0x06,
	C_Send_GetSnkcap						=	0x07,
	C_Send_Dr_Swap				 			=	0x08,
	C_Send_Pr_Swap							=	0x09,
	C_Send_Vconn_Swap						=	0x0a,
	C_Send_Wait								=	0x0b,
	C_Send_Soft_Reset						=	0x0c,
	C_Send_Not_Supported					=	0x0d,
	C_Send_Get_Source_Cap_Extended			=	0x0e,		
	C_Send_Get_Status						=	0x0f,	
	C_Send_FR_Swap							=	0x10,	
	C_Send_Get_PPS_Status					=	0x11,
	C_Send_Get_Country_Codes				=	0x12,
													
	C_Send_Source_Cap						=	0x13,
	C_Send_Request							=	0x14,
	C_Send_Bist								=	0x15,
	C_Send_Sink_Cap							=	0x16,
	C_Send_Battery_Status					=	0x17,
	C_Send_Alert							=	0x18,
	C_Send_Get_Country_Info					=	0x19,
	C_Send_Vendor							=	0x1a,
	
	C_Send_Source_Capabilities_Extended		=	0x1b,	
	C_Send_Status							=	0x1c,	
	C_Send_Get_Battery_Cap					=	0x1d,	
	C_Send_Get_Battery_Status				=	0x1e,
	C_Send_Battery_Capabilities				=	0x1f,
	C_Send_Get_Manufacturer_Info			=	0x20,
	C_Send_Manufacturer_Info				=	0x21,
	C_Send_Security_Request					=	0x22,
	C_Send_Security_Response				=	0x23,
	C_Send_Firmware_Update_Request			=	0x24,
	C_Send_Firmware_Update_Response			=	0x25,
	C_Send_PPS_Status						=	0x26,
	C_Send_Country_Info						=	0x27,
	C_Send_Country_Codes					=	0x28,
	                                        
	C_Send_QC4_0_VDM						=	0x29,
	C_Send_Source_Cap_5V					=	0x2a,	
	C_Send_Disclidentity					=	0x2b,
	C_Read_Soft_Reset						=	0x2C
}
PD_Send_TypeDef;
	



//=================================================
//PD发送时间控制常数
#define	C_Send_Source_Cap_Time						120		
#define	C_Send_PSReady_Time							200//150		
#define	C_Send_Disclidentity_Time					1	
#define	C_Source_PR_Send_PSReady_Time				500	
#define	C_Send_Vcon_Time							20
#define C_Not_Supported_DlySend_Time				45
//=================================================
//QC4.0+常数
#define	ACK											0xA0
#define	NACK										0x50

//=================================================
//包头常数
#define	C_Sop										0x01
#define	C_Sop_1										0x02
#define	C_Sop_2										0x03
#define	C_Hard_Reset								0x04
#define	C_Cable_Reset								0x05
#define	C_Sop_1_Debug								0x06
#define	C_Sop_2_Debug								0x07

//=================================================
//PD控制命令查表常数
#define	C_GoodCRC									0x01
#define	C_GotoMin									0x02
#define	C_Accept									0x03
#define	C_Reject									0x04
#define	C_Ping										0x05
#define	C_Ps_RDY									0x06
#define	C_GetSourecap								0x07
#define	C_GetSnkcap									0x08
#define	C_DR_Swap    								0x09
#define	C_PR_Swap									0x0a
#define	C_Vconn_Swap								0x0b
#define	C_Wait										0x0c
#define	C_Soft_Reset								0x0d
#define	C_CtrlReserv0E								0x0E
#define	C_CtrlReserv0F								0x0F
#define	C_Not_Supported								0x10
#define	C_Get_Source_Cap_Extended					0x11
#define	C_Get_Status								0x12
#define	C_FR_Swap									0x13
#define	C_Get_PPS_Status							0x14
#define	C_Get_Country_Codes							0x15
#define C_CtrlReserv16								0x16
#define C_CtrlReserv17								0x17
#define C_CtrlReserv18								0x18
#define C_CtrlReserv19								0x19
#define C_CtrlReserv1A								0x1A
#define C_CtrlReserv1B								0x1B
#define C_CtrlReserv1C								0x1C
#define C_CtrlReserv1D								0x1D
#define C_CtrlReserv1E								0x1E
#define C_CtrlReserv1F								0x1F
									
#define	C_Source_Cap								0x01
#define	C_Request									0x02
#define	C_Bist										0x03
#define	C_Sink_Cap									0x04
#define	C_Battery_Status							0x05
#define	C_Alert										0x06
#define	C_Get_Country_Info							0x07
#define C_DataReserv08								0x08
#define C_DataReserv09								0x09
#define C_DataReserv0A								0x0A
#define C_DataReserv0B								0x0B
#define C_DataReserv0C								0x0C
#define C_DataReserv0D								0x0D
#define C_DataReserv0E								0x0E
#define	C_Vendor									0x0F
#define C_DataReserv10								0x10
#define C_DataReserv11								0x11
#define C_DataReserv12								0x12
#define C_DataReserv13								0x13
#define C_DataReserv14								0x14
#define C_DataReserv15								0x15
#define C_DataReserv16								0x16
#define C_DataReserv17								0x17
#define C_DataReserv18								0x18
#define C_DataReserv19								0x19
#define C_DataReserv1A								0x1A
#define C_DataReserv1B								0x1B
#define C_DataReserv1C								0x1C
#define C_DataReserv1D								0x1D
#define C_DataReserv1E								0x1E
#define C_DataReserv1F								0x1F

#define	C_Source_Capabilities_Extended				0x01
#define	C_Status									0x02
#define	C_Get_Battery_Cap							0x03
#define	C_Get_Battery_Status						0x04
#define	C_Battery_Capabilities						0x05
#define	C_Get_Manufacturer_Info						0x06
#define	C_Manufacturer_Info							0x07
#define	C_Security_Request							0x08
#define	C_Security_Response							0x09
#define	C_Firmware_Update_Request					0x0A
#define	C_Firmware_Update_Response					0x0B
#define	C_PPS_Status								0x0C
#define	C_Country_Info								0x0D
#define	C_Country_Codes								0x0E
#define C_ExtReserv0F								0x0F
#define C_ExtReserv10								0x10
#define C_ExtReserv11								0x11
#define C_ExtReserv12								0x12
#define C_ExtReserv13								0x13
#define C_ExtReserv14								0x14
#define C_ExtReserv15								0x15
#define C_ExtReserv16								0x16
#define C_ExtReserv17								0x17
#define C_ExtReserv18								0x18
#define C_ExtReserv19								0x19
#define C_ExtReserv1A								0x1A
#define C_ExtReserv1B								0x1B
#define C_ExtReserv1C								0x1C
#define C_ExtReserv1D								0x1D
#define C_ExtReserv1E								0x1E
#define C_ExtReserv1F								0x1F

//Addition By Norman
typedef enum{
	C_WAITTING_FREE,
	C_WAITTING_ACCEPT,
	C_WAITTING_PSRDY
}TypeOfWaittingTesterStep;

typedef struct{
	volatile uint8_t t_vdm_send_waitting;
	volatile uint16_t svid;
	volatile uint32_t command;
}vdm_info_buffer_t;

typedef struct{
	volatile uint8_t b_send_pr_swap_en;
	volatile uint8_t b_send_pr_swap_source;
	volatile uint8_t b_send_pr_swap_sink;
	volatile uint8_t b_send_pr_swap_sink_output5v;
}send_pr_swap_t;

typedef struct{
	//---------------PD配置参数-----------------
	UPD_TypeDef* 		Initial;							//接口选择				PDA 					PDB
	volatile uint8_t	B_Jude_MessageID;					//MessageID判断配置		1:判断MessageID   		0:不判断MessageID
	volatile uint8_t	B_Accept_PRSwap;					//电源角色交换配置		1:接受电源角色交换 		0:不接受电源角色交换
	volatile uint8_t	B_Accept_DRSwap;					//数据角色交换配置		1:接受数据角色交换 		0:不接受数据角色交换
	volatile uint8_t   	B_Active_Send_PRSwap;				//电源角色交换配置		1:主动电源角色交换 		0:不主动电源角色交换
	volatile uint8_t   	B_Active_Send_DRSwap;				//数据角色交换配置		1:主动数据角色交换 		0:不主动数据角色交换
	volatile uint8_t   	Upper_Source_Cap_Count;				//PDO的数量配置				
	volatile uint32_t  	Upper_Source_Cap[7];				//PDO的数据配置	
	volatile uint8_t   	Upper_Sink_Cap_Count;				//RDO的数量配置
	volatile uint32_t  	Upper_Sink_Cap[7];					//RDO的数据配置
	volatile uint32_t  	Upper_Best_Sink_Cap;				//最佳RDO数据配置	
	volatile uint8_t   	Upper_PPS_PDO_Place;				//PPS的PDO位置配置	
	volatile uint8_t   	Upper_Source_Cap_Extended[24];		//EPDO的数据配置
	volatile uint8_t   	Upper_Status_Message[5];			//状态信息的数据配置
	volatile uint8_t 	b_switch_status_respone;
	volatile uint8_t   	Upper_Battery_Cap_Message[9];		//电池能力信息的数据配置
	volatile uint32_t 	vendor_define_message[7];
	volatile uint8_t 	b_switch_vendor_respone;
	volatile uint8_t	b_switch_PPS_status_respone;
	//---------------PD配置参数-----------------

	
	
	//---------------PD输出参数-----------------
	volatile	uint8_t   	B_Emaker_5A;					//Emaker 线材信息		1:线材支持5A电流			0:线材不支持5A电流
	volatile	uint8_t   	B_PPS_APDO;						//PPS 状态信息			1:PPS状态				0:不是PPS状态
			
	volatile	uint8_t	  	B_Sink_Read_Hard;				//Sink硬件复位信息		1:Sink硬件复位			0:不是Sink硬件复位
	volatile	uint8_t	  	B_Source_Read_Hard;				//Source硬件复位信息		1:Source硬件复位			0:不是Source硬件复位
	
	send_pr_swap_t send_pr_swap;
	
	volatile	uint8_t	  	B_PR_Swap_En;					//电源角色交换			1:电源角色交换			0:不是电源角色交换
	volatile	uint8_t	  	B_Source_Read_PR_Swap;			//Source电源角色交换		1:Source电源角色交换		0:不是Source电源角色交换
	volatile	uint8_t	  	B_Sink_Read_PR_Swap;			//Sink电源角色交换		1:Sink电源角色交换		0:不是Sink电源角色交换
			
	volatile	uint8_t   	R_Request_Num;					//对方选择的PDO档位
	volatile	uint8_t   	R_Source_Cap_Choose_Num;		//作为Sink时候选择对方的PDO档位
	volatile	uint16_t  	R_Source_Cap_Cur_Capacity;		//对方PDO的电流能力
	volatile	uint16_t  	R_PPS_Request_Volt;				//对方Request_PPS电压  20mv/单位
	volatile	uint8_t   	R_PPS_Request_Cur;				//对方Request_PPS电流  50mA/单位
	volatile 	uint8_t   	R_Source_Cap_PPS_Num;			//对方PDO的PPS PDO 的位置
	volatile 	uint32_t   	R_Other_Source_Cap[7];			//对方PDO详细信息
	volatile uint8_t r_other_source_cap_count;
	volatile 	uint32_t   	R_Emaker_Message[5];			//EMAKER 详细信息
	//---------------PD输出参数-----------------	
	
	
	
	//---------------PD中间变量，忽略------------
    volatile	uint8_t		B_Pd_Rxif;
    volatile	uint8_t		B_SrcTransition_En;
    volatile	uint8_t		B_SenderResponse_Judge_En;
    volatile	uint8_t		B_Wait_Retry_Seng_En;
    volatile	uint8_t		B_HardReset_En;
    volatile	uint8_t		B_Spec_Rev_3_0;
    volatile	uint8_t		B_Spec_Rev_Done;
    volatile	uint8_t		B_Emaker_Spec_Rev_2_0_Done;
    volatile	uint8_t		B_Emaker_Spec_Rev_Done;
    volatile	uint8_t		B_Read_PRswap_En;
    volatile	uint8_t		B_Sink_Read_PRswap_Nb;
    volatile	uint8_t		B_Vconn_Source;
	volatile	uint8_t		B_DiscoverID_En;
	
	volatile 	PD_Step_TypeDef	R_Strategic_layer_Step;
	volatile 	PD_Step_TypeDef	R_Strategic_layer_Step_BK;
	volatile 	PD_Send_TypeDef	R_Strategic_layer_Send;
	
	volatile 	uint16_t	R_Send_Delay_Time; 
	volatile 	uint8_t   	R_PD_Wait_Retry_Send_Time;
	volatile 	uint16_t  	R_tSenderResponse;
	volatile 	uint8_t   	R_PD_SrcTransition_Time;
	
	volatile 	uint8_t    	R_Sink_Request;
	volatile uint8_t request_pdo[4];
	volatile uint8_t b_request_en;
	
	volatile 	uint8_t   	R_nCapsCount;
	volatile 	uint8_t   	R_nRetryCount;
	volatile 	uint8_t   	R_nDisclidentityCount;
	
	volatile 	uint16_t  	R_tHardReset;
	volatile 	uint8_t		R_tPRswap;
	volatile 	uint16_t   	R_tPPSRequest; 
	volatile 	uint8_t   	SendBuf[28];
	volatile uint8_t Array[28];
	
	
	//Addition by Norman.HU
	volatile 	uint8_t 	ReSendTimes;
	volatile 	uint8_t 	Flg_GotSourceCap;
	volatile 	uint8_t 	Flg_GetSinkCap;
	volatile 	uint8_t 	Flg_Sink_PR_Swap_CutOFF;
	struct{//对方作Source在620ms内没有发SourceCap过来
		volatile uint16_t Count;	//计数
		volatile uint16_t VBusAD_Const3V;		//3V作VBus断开与出席的中间值，常数
		volatile uint16_t VBusAD_Copy;			//VBus滑动平均值的副本
	}HardRST_NoSrcCap;
	volatile vdm_info_buffer_t vdm_info_buffer;	
	
	volatile 	uint8_t 	R_num;
	//作Sink时,应对Tester发SourceCap,然后用GetSinkCap替代ACCEPT和PS_RDY的情况
	volatile uint8_t WaittingTesterStep;						
	
	volatile uint8_t TypeCx;
	volatile uint16_t Mi_Version;
	
	PD_InitTypeDef PD_InitStructure;
	PDTXHD_InitTypeDef PDTXHD_InitStructure;
	PD_FIFOCtrIInitTypedef PDFIFOCtrl_InitStructure;
	PDTXEXHD_InitTypeDef PDTXEXHD_InitStructure;
	//---------------PD中间变量，忽略------------
	
}TypeOf_PD;

//=================================================
//PD 收发函数
void  	F_PDInit(TypeOf_PD* AP_PD);
void 	F_PD_IT_TMOUTIE(TypeOf_PD* AP_PD);
void 	F_PD_IT_TXIE(TypeOf_PD* AP_PD,TypeOf_TypeC* AP_TypeC);
void 	F_PD_Receive_Deal(TypeOf_PD* AP_PD,TypeOf_TypeC* AP_TypeC);
void 	F_PD_IT_SysTick(TypeOf_PD* AP_PD,TypeOf_TypeC* AP_TypeC);
void 	F_Strategy_Reset(TypeOf_PD* AP_PD);
void 	F_Strategy_Reset2(TypeOf_PD* AP_PD);
void 	F_PD_Send(TypeOf_PD* AP_PD);
void	F_Send_Emaker_Source_Cap(TypeOf_PD* AP_PD,TypeOf_TypeC* AP_TypeC);
void	F_Send_All_Source_Cap(TypeOf_PD* AP_PD);


void 	F_Hard_Reset(TypeOf_PD* AP_PD);
void 	F_Auto_Retry(TypeOf_PD* AP_PD);
void 	F_PD_Read(TypeOf_PD* AP_PD,TypeOf_TypeC* AP_TypeC);

void vendor_define_callback(TypeOf_PD * h_pd,Rx_Head_t * h_rx_head,uint8_t * rcv_array);
#endif





