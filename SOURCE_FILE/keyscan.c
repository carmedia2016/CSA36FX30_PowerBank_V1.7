
#include "global_define.h"

volatile TypeOfKey Key = {(TypeOfKeyval)0};

void KeyScan(void){
	if(Key.DBCount)
		Key.DBCount--;
	
	if(Key.pdKey){//释放
		Key.B_LongPress = RESET;
		
		if(Key.Count > cShortTime){
			Key.CurValue = cKeyShort;			//短按成立
			
			if(Key.DBCount){
				Key.CurValue = cKeyDubble;
				Key.DBCount = 0;				//双击成立,立即执行按键处理
			}else{
				Key.DBCount = cDubbleTime;
			}			
		}
		Key.Count = 0;
	}else{//按下
		if(Key.B_LongPress)
			return;
		if(Key.Count++ > cLongTime){
			Key.Count = 0;
			Key.B_LongPress = SET;
			Key.CurValue = cKeyLong;
			Key.DBCount = 0;					//长按成立,立即执行按键处理
		}
	}
}

void KeyDeal(void){
	if(Key.DBCount)
		return;
	if(Key.CurValue == cKeyNull)
		return;
	
	switch((uint8_t)Key.CurValue){
		//----------------------------------------
		//短按处理
		case cKeyShort:
			R_DisCharge_SmallCurCnt=0;
			R_DisCharge_OutTime=0;
			Discharge.Discharge_MinCur=0;
		
			R_Charge_ShortCnt=0;
			R_Charge_ProCnt=0;	
		
			if(Input.USBIN)
			{
				GPIO_WriteBit(GPIOB, GPIO_PinSource2, Bit_SET);
				GPIO_WriteBit(PT_PSW_EN,PIN_PSW_EN,Bit_SET);	//PSW输出：0	
				break;
			}
		
			if(R_SysMode_Flag==C_DisChargeMode)	
				break;
			
			R_SysMode_OK = C_DisChargeMode;
			Key.ShortPress_Flag = 1;
			BSP_KeyShort_Deal(C_INDET1);
			break;
			
		//----------------------------------------
		//长按处理	
		case cKeyLong:
			if(Input.USBIN)
				break;
		
			if(R_SysMode_Flag!=C_DisChargeMode)
				break;
			
			R_SysMode_OK = C_NullMode;
			break;
			
		//----------------------------------------
		//双按处理	
		case cKeyDubble:
			break;
		default:
			break;
	}
	Key.CurValue = cKeyNull;
}
