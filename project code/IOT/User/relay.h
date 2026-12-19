#ifndef __RELAY_H__
#define __RELAY_H__

#include "stm32f10x.h"
#include "stm32f10x_gpio.h"
#include "stdio.h"

//继电器模块	高电平触发

#define RELAY_ON 	GPIO_ResetBits(GPIOB,GPIO_Pin_9)
#define RELAY_OFF GPIO_SetBits(GPIOB,GPIO_Pin_9)//PNP be控制bc

//#define RELAY_OFF 	GPIO_ResetBits(GPIOB,GPIO_Pin_9)
//#define RELAY_ON GPIO_SetBits(GPIOB,GPIO_Pin_9)//PNP be控制bc

#define   ON   1
#define   OFF  0

void RELAY_Config(void);

#endif
