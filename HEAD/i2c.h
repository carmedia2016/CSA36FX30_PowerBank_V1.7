#ifndef __I2C_H
#define __I2C_H


//===============================================
//³£Êý¶¨Òå
//===============================================
//-----------------------------------------------
//SC8812AÍ¨ÐÅµØÖ·
#define C_I2C_WriteAddR		0xe8
#define C_I2C_ReadAddR		0xe9

//===============================================
//IO¿Ú¶¨Òå
//===============================================
//-----------------------------------------------
//I2C SDA¿ØÖÆ:PB10
#define PT_I2C_SDA			GPIOB
#define IO_I2C_SDA			GPIO_Pin_10
#define PIN_I2C_SDA			GPIO_PinSource10

//-----------------------------------------------
//I2C SDA¿ØÖÆ:PA0
#define PT_I2C_SCL			GPIOA
#define IO_I2C_SCL			GPIO_Pin_0
#define PIN_I2C_SCL			GPIO_PinSource0

//-----------------------------------------------
//SC8812A¼Ä´æÆ÷
#if K_Battery_Num2	
	#define C_CHIPSEA_Bat					0x09		//CS8812A_0X00¼Ä´æÆ÷
#endif	
#if K_Battery_Num3	
	#define C_CHIPSEA_Bat					0x11		//CS8812A_0X00¼Ä´æÆ÷
#endif	
#if K_Battery_Num4	
	#define C_CHIPSEA_Bat					0x19		//CS8812A_0X00¼Ä´æÆ÷
#endif	

#define C_CHIPSEA_Vout5VH_I			0x34		//CS8812A_0X01¼Ä´æÆ÷
#define C_CHIPSEA_Vout9VH_I			0x5c	    //CS8812A_0X01¼Ä´æÆ÷
#define C_CHIPSEA_Vout12VH_I		0x79		//CS8812A_0X01¼Ä´æÆ÷
#define C_CHIPSEA_Vout15VH_I		0x96		//CS8812A_0X01¼Ä´æÆ÷
#define C_CHIPSEA_Vout20VH_I		0xc8		//CS8812A_0X01¼Ä´æÆ÷

#define C_CHIPSEA_Vout9VH_IBK		0x53		//CS8812A_0X01¼Ä´æÆ÷
#define C_CHIPSEA_Vout12VH_IBK		0x71		//CS8812A_0X01¼Ä´æÆ÷
#define C_CHIPSEA_Vout15VH_IBK		0x8e		//CS8812A_0X01¼Ä´æÆ÷
#define C_CHIPSEA_Vout20VH_IBK		0xc0		//CS8812A_0X01¼Ä´æÆ÷

#define C_CHIPSEA_Vout5VH_E			0x3f		//CS8812A_0X03¼Ä´æÆ÷

#define C_CHIPSEA_ChargeCur_Init	0x2d		//CS8812A_0X05¼Ä´æÆ÷		
#define C_CHIPSEA_Charge_SmallCur	0x3f		//CS8812A_0X06¼Ä´æÆ÷    

#if K_Battery_Num2	
	#define C_CHIPSEA_RATIO				0x26		//CS8812A_0X08¼Ä´æÆ÷
#endif	
#if K_Battery_Num3	
	#define C_CHIPSEA_RATIO				0x24		//CS8812A_0X08¼Ä´æÆ÷
#endif	
#if K_Battery_Num4	
	#define C_CHIPSEA_RATIO				0x24		//CS8812A_0X08¼Ä´æÆ÷
#endif	

#define C_CHIPSEA_Buck_Vinreg5V		44			//CS8812A_0X07¼Ä´æÆ÷
#define C_CHIPSEA_Buck_Vinreg9V		82			//CS8812A_0X07¼Ä´æÆ÷
#define C_CHIPSEA_Buck_Vinreg12V	110			//CS8812A_0X07¼Ä´æÆ÷
#define C_CHIPSEA_Buck_Vinreg15V	130			//CS8812A_0X07¼Ä´æÆ÷
#define C_CHIPSEA_Buck_Vinreg20V	180			//CS8812A_0X07¼Ä´æÆ÷
#define C_CHIPSEA_Buck_Vinreg22V	220			//CS8812A_0X07¼Ä´æÆ÷



//===============================================
//º¯ÊýÉùÃ÷
//===============================================
//-----------------------------------------------
//I2C³õÊ¼»¯
void BSP_I2C_Init(void);

//-----------------------------------------------
//I2CÇý¶¯
void BSP_I2C_WriteReg(uint8_t add,uint8_t data);
uint8_t BSP_I2C_ReadReg(uint8_t ReadAdd);
//-----------------------------------------------
//SC8812A²ÎÊý¶ÁÈ¡
uint16_t BSP_I2C_VbatCheck(void);
uint16_t BSP_I2C_VbusCheck(void);
uint16_t BSP_I2C_IbusCheck(void);
uint16_t BSP_I2C_IbatCheck(void);
//-----------------------------------------------

//-----------------------------------------------
//SC8812AÏµÍ³ÉèÖÃ
void BSP_SC8812A_Init(void);
void BSP_I2C_Buck_En(void);
void BSP_SC8812A_Sleep(void);
void BSP_I2C_OTG_OFF(void);	
void BSP_I2C_OTG_ON(void);
void BSP_I2C_MICRO_ON(void);
void BSP_I2C_MICRO_OFF(void);
void BSP_I2C_ChargeCur_Control(uint8_t R_ChargeCur_Data);
void BSP_I2C_Buck_Vinreg(void);
void BSP_I2C_Buck_Close(void);
void BSP_I2C_USB_AllOFF(void);
void BSP_I2C_USB_ON(void);
void BSP_I2C_USB_AllON(void);
void BSP_I2C_USB_En(void);
void BSP_I2C_OutVol_Control(uint8_t OutVol,uint8_t CHIPSEA_Vout5VH_I,uint8_t CHIPSEA_Vout9VH_I,uint8_t CHIPSEA_Vout12VH_I,uint8_t CHIPSEA_Vout15VH_I,uint8_t CHIPSEA_Vout20VH_I,uint8_t CHIPSEA_Vout5VH_E);
void BSP_I2C_Boost_Close(void);
void BSP_I2C_InitCur(void);
void BSP_I2C_QC1IN_Control(uint8_t QC1IN_Data);
void BSP_I2C_Boost_En(void);

//-----------------------------------------------
//SC8812A×´Ì¬¶ÁÈ¡
uint8_t BSP_I2C_IntCheck(uint8_t FirstOnFlag);

#endif

