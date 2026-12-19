#ifndef  __HCSR04_H
#define  __HCSR04_H

#include "stm32f10x.h"
#include "timer2.h"
#include "sys.h"

//超声波模块引脚
#define	TRIG_PORT      GPIOC		       
#define	ECHO_PORT      GPIOC		
#define	TRIG_PIN       GPIO_Pin_15   	//TRIG-发送引脚   PAOUT6    
#define	ECHO_PIN       GPIO_Pin_14		//ECHO-接收引脚    PAIN7

void sr04_init(void);//超声波模块初始化
float Senor_Using(void);//超声波模块测距


#endif
