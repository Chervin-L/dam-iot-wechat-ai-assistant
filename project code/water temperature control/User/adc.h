#ifndef __ADC_H
#define __ADC_H	
#include "sys.h"

////////////////////////////////////////////////////////////////////////////////// 
//ALIENTEK战舰STM32开发板
//ADC 代码	   
//正点原子@ALIENTEK
////////////////////////////////////////////////////////////////////////////////// 

void MQ2_Init(void);
u16  Get_Adc(u8 ch); 
u16 Get_Adc_Average(u8 ch,u8 times); 

float MQ2_GetPPM(void);
//void MQ2_cumlate(float RS);

extern u32 times;
#endif 
