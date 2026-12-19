#ifndef __TIMER2_H__
#define __TIMER2_H__

#include "sys.h"
#include "key.h"

//水流量计

typedef struct
{
	uint8_t receive_flag;
	uint16_t pluse_1s;
	
	float instant;
	float acculat;
}GOLBAL_FLOW;

extern GOLBAL_FLOW  golbal_flow;

void Exit9_5_Config(void);
void Flow_Read(void);
void TIM2_Init(u16 arr,u16 psc);
void KEY_Scan(void);

//#define	TRIG_PORT      GPIOC		       
//#define	ECHO_PORT      GPIOC		
//#define	TRIG_PIN       GPIO_Pin_15   	//TRIG-发送引脚   PAOUT6    
//#define	ECHO_PIN       GPIO_Pin_14		//ECHO-接收引脚    PAIN7

//void TIM2_Init(u16 arr,u16 psc);
//void TIM2_IRQHandler(void);
//float Senor_Using(void);//超声波模块测距

//extern unsigned overcount;
#endif
