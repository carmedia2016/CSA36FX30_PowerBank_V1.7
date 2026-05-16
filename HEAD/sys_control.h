#ifndef __SYS_CONTROL_H
#define __SYS_CONTROL_H


//===============================================
//IO口定义
//===============================================
//-----------------------------------------------
//5V放电MOS开关控制:PB12
#define PT_PSW_EN			GPIOB
#define IO_PSW_EN			GPIO_Pin_12
#define PIN_PSW_EN			GPIO_PinSource12

//===============================================
//系统模式相关变量
//===============================================
extern uint8_t  R_SysMode_OK;
extern uint8_t  R_SysMode_BK;
extern uint8_t  R_SysMode_BK2;
extern uint8_t  R_SysMode_Flag;
extern uint8_t R_Charge_SmallCurCnt;


//===============================================
//常数定义
//===============================================
//-----------------------------------------------
//系统模式
#define C_NullMode			1
#define C_ChargeMode		2
#define C_DisChargeMode		3
#define C_FirstOnMode		4

//===============================================
//宏定义
//===============================================
//-----------------------------------------------
//系统模式
#define M_NullMode			1
#define M_ChargeMode		2
#define M_DisChargeMode		3
#define M_FirstOnMode		4



//===============================================
//函数声明
//===============================================
void BSP_SysMode_Control(void);
void BSP_SysMode_End(void);

//===============================================

#endif



