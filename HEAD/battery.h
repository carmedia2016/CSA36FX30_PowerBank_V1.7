#ifndef __BATTERY_H
#define __BATTERY_H


extern uint8_t R_LedData_DisP;

#if K_Battery_Num2
//============================================
//2串电池电压数据:
//============================================
#define C_Normal_VBat_Level1		0x0280		//3.10V*2	
#define C_Normal_VBat_Level2		0x02ab		//3.15V*2
#define C_Normal_VBat_Level3		0x02b4		//3.20V*2
#define C_Normal_VBat_Level4		0x02ba		//3.25V*2
#define C_Normal_VBat_Level5		0x02be		//3.30V*2

#define C_Normal_VBat_Level6		0x02c2		//3.35V*2
#define C_Normal_VBat_Level7		0x02c7		//3.40V*2
#define C_Normal_VBat_Level8		0x02cb		//3.45V*2
#define C_Normal_VBat_Level9		0x02ce		//3.50V*2
#define C_Normal_VBat_Level10		0x02d2		//3.55V*2

#define C_Normal_VBat_Level11		0x02d7		//3.60V*2
#define C_Normal_VBat_Level12		0x02dc		//3.65V*2
#define C_Normal_VBat_Level13		0x02e4		//3.70V*2
#define C_Normal_VBat_Level14		0x02ee		//3.75V*2
#define C_Normal_VBat_Level15		0x02f8		//3.80V*2

#define C_Normal_VBat_Level16		0x0302		//3.85V*2
#define C_Normal_VBat_Level17		0x030c		//3.90V*2
#define C_Normal_VBat_Level18		0x0316		//3.95V*2
#define C_Normal_VBat_Level19		0x0320		//4.0V*2
#define C_Normal_VBat_Level20		0x032d		//4.1V*2

#define C_Normal_VBat_Level21		0x033a		//4.2V*2
#endif

#if K_Battery_Num3
//============================================
//3串电池电压数据:
//============================================
#define C_Normal_VBat_Level1		0x0180		//3.10V*3	
#define C_Normal_VBat_Level2		0x0199		//3.15V*3
#define C_Normal_VBat_Level3		0x019f		//3.20V*3
#define C_Normal_VBat_Level4		0x01a3		//3.25V*3
#define C_Normal_VBat_Level5		0x01a5		//3.30V*3

#define C_Normal_VBat_Level6		0x01a7		//3.35V*3
#define C_Normal_VBat_Level7		0x01aa		//3.40V*3
#define C_Normal_VBat_Level8		0x01ad		//3.45V*3
#define C_Normal_VBat_Level9		0x01af		//3.50V*3
#define C_Normal_VBat_Level10		0x01b1		//3.55V*3

#define C_Normal_VBat_Level11		0x01b4		//3.60V*3
#define C_Normal_VBat_Level12		0x01b7		//3.65V*3
#define C_Normal_VBat_Level13		0x01bc		//3.7V*3
#define C_Normal_VBat_Level14		0x01c2		//3.75V*3
#define C_Normal_VBat_Level15		0x01c8		//3.80V*3

#define C_Normal_VBat_Level16		0x01cd		//3.85V*3
#define C_Normal_VBat_Level17		0x01d3		//3.90V*3
#define C_Normal_VBat_Level18		0x01da		//3.95V*3
#define C_Normal_VBat_Level19		0x01e0		//4.0V*3
#define C_Normal_VBat_Level20		0x01e7		//4.1V*3

#define C_Normal_VBat_Level21		0x01ef		//4.2V*3
#endif

#if K_Battery_Num4
//============================================
//4串电池电压数据:
//============================================
#define C_Normal_VBat_Level1		0x0200		//3.10V*4	
#define C_Normal_VBat_Level2		0x0222		//3.15V*4
#define C_Normal_VBat_Level3		0x0229		//3.20V*4
#define C_Normal_VBat_Level4		0x022e		//3.25V*4
#define C_Normal_VBat_Level5		0x0231		//3.30V*4

#define C_Normal_VBat_Level6		0x0235		//3.35V*4
#define C_Normal_VBat_Level7		0x0238		//3.40V*4
#define C_Normal_VBat_Level8		0x023c		//3.45V*4
#define C_Normal_VBat_Level9		0x023e		//3.50V*4
#define C_Normal_VBat_Level10		0x0241		//3.55V*4

#define C_Normal_VBat_Level11		0x0245		//3.60V*4
#define C_Normal_VBat_Level12		0x024a		//3.65V*4
#define C_Normal_VBat_Level13		0x0250		//3.70V*4
#define C_Normal_VBat_Level14		0x0258		//3.75V*4
#define C_Normal_VBat_Level15		0x0260		//3.80V*4

#define C_Normal_VBat_Level16		0x0267		//3.85V*4
#define C_Normal_VBat_Level17		0x026f		//3.90V*4
#define C_Normal_VBat_Level18		0x0278		//3.95V*4
#define C_Normal_VBat_Level19		0x0280		//4.0V*4
#define C_Normal_VBat_Level20		0x028a		//4.1V*4

#define C_Normal_VBat_Level21		0x0294		//4.2V*4
#endif

//===============================================
//函数声明
//===============================================
void BSP_VBat_Jud(void);
void BSP_CBat_LED(void);

#endif

