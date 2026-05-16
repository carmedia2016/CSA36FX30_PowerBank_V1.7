#include "delay.h"
#include "sys.h"

__IO uint16_t SysTickIntCnt;
			   
//初始化延迟函数
//当使用OS的时候,此函数会初始化OS的时钟节拍
//SYSTICK的时钟固定为AHB时钟的1/8
//SYSCLK:系统时钟频率
void delay_init(u8 SYSCLK)
{

}								    


//延时nus
//nus:要延时的us数.	
//nus:0~204522252(最大值即2^32/fac_us@fac_us=21)	    								   
void delay_us(u32 nus,uint8_t scale)
{		
	uint32_t OldValue,CurVlaue;
	
	SysTickIntCnt = 0;
	OldValue = SYST->SYST_CVR;
	while(1)
	{
		CurVlaue = SYST->SYST_CVR;
		if((12000*SysTickIntCnt + OldValue - CurVlaue) > nus*scale)
			break;
	}									    								    
}  
//延时nms
//nms:要延时的ms数
//nms:0~65535
void delay_ms(u16 nms)
{	

}


//延时nms
//注意nms的范围
//SysTick->LOAD为24位寄存器,所以,最大延时为:
//nms<=0xffffff*8*1000/SYSCLK
//SYSCLK单位为Hz,nms单位为ms
//对168M条件下,nms<=798ms 
void delay_xms(u16 nms)
{	 		  	  
	  
} 


			 



































