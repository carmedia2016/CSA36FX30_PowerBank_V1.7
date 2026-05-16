#ifndef TypeC_XXXX
#define TypeC_XXXX
#include "stdint.h"
#include "csa36fx30_typec.h"
#include "csa36fx30_upd.h"
#include "csa36fx30_pwr.h"

typedef enum
{
	TypeC_UFP,
	TypeC_DFP,
	TypeC_DRP,
	TypeC_TryDRP                             
}
TypeC_Role_TypeDef;

typedef enum
{
	C_TypeC_Cur_3A,
	C_TypeC_Cur_1_5A,
	C_TypeC_Cur_0_9A                           
}
TypeC_CurMode_TypeDef;

typedef enum
{
	PD_CC1,
	PD_CC2                       
}
TypeC_PD_Pin_TypeDef;

typedef enum
{
	C_Unattached_SNK,
	C_Unattached_SRC,
	C_AttachWait_SNK,
	C_AttachWait_SRC,
	C_Try_SRC,
	C_TryWait_SNK,
	C_Attached_SNK,
	C_Attached_SRC                       
}
TypeC_Mode_TypeDef;


typedef struct{
	//--------TYPEC接口设置参数----------
	volatile uint8_t   TypeCx;							//接口选择，             TypeCA   							TypeCB
	volatile uint8_t   B_Support_HW;					//华为5A线配置，			置1代表支持检测华为5A线，				置0代表不支持检测华为5A线
	volatile uint8_t   B_VBUS_Greater_Than_2V;			//VBUS电压配置，			置1代表VBUS有电压，					置0代表VBUS没电压
	volatile uint8_t   B_TypeC_Power_On;				//第一次上电配置，		置1代表第一次上电，TYPEC 不会try 		置0代表不是第一次上电
	volatile uint8_t   B_Low_Bat;						//电池电压配置			置1代表电池电压低于3.3V				置0代表电池电压高于3.5V
	volatile uint8_t   B_Break_Off_Step;				//CC接口断开连接配置		置1代表与对方断开CC连接，			    外部置1，库内部自动清0
	volatile uint8_t   TypeC_Rp_Mode;					//上拉电流源配置
	volatile TypeC_Role_TypeDef   TypeC_Role_Mode;		//接口角色配置
	//--------TYPEC接口设置参数----------

	
	//--------TYPEC接口输出参数----------
	volatile uint8_t   				 TypeC_Emarker_In;	//线是否有 EMAKER 芯片,	1:代表有，0：代表没有
	volatile TypeC_Mode_TypeDef   	 R_TypeC_Mode; 		//TYPEC 接口的连接状态
	volatile TypeC_CurMode_TypeDef   R_TypeC_Cur_Mode;	//作为 SINK 时，对方适配器的电流能力
	volatile TypeC_PD_Pin_TypeDef    PD_CC_PINSEL; 		//PD选择的通信脚
	//--------TYPEC接口输出参数----------
	
	
	//--------TYPEC中间变量，忽略--------
	volatile uint8_t   B_Break_NotDetect;
	volatile uint16_t   R_Break_NotDetect_Time;		
	volatile uint8_t   R_NoDetect;		
	volatile uint16_t  R_tDRP;
	volatile uint8_t   R_tPowerOn;
	volatile uint8_t   R_Try_Cnt;	
	volatile uint8_t   Auto_Status;
	volatile uint8_t   Auto_Status_BK;
	volatile uint8_t   R_TypeC_Detect_Time;
	volatile uint16_t   R_TypeC_NoDetect_Time;
	volatile uint16_t  R_TypeC_TryDetect_Time;
	volatile uint8_t   R_TypeC_Awaken;
	TypeC_InitTypeDef TypeC_InitStruct;	 
	//--------TYPEC中间变量，忽略--------
	
	volatile uint16_t t_autodectect_flag_nofresh;
}TypeOf_TypeC;



void F_TypeCInit(TypeOf_TypeC* AP_TypeC);
void F_TypeC_Detect(TypeOf_TypeC* AP_TypeC);
void F_TypeC_Sleep_Deal(TypeOf_TypeC* AP_TypeC);
void F_TypeC_Time(TypeOf_TypeC* AP_TypeC);


#endif




