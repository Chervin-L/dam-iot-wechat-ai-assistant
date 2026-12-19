#ifndef __RELAY_H__
#define __RELAY_H__

#include "stm32f10x.h"
#include "stm32f10x_gpio.h"
#include "stdio.h"

//¼ÌµçÆ÷Ä£¿é

#define RELAY_ON 	GPIO_ResetBits(GPIOC,GPIO_Pin_15)
#define RELAY_OFF GPIO_SetBits(GPIOC,GPIO_Pin_15)//PNP be¿ØÖÆbc

void RELAY_Config(void);
void RELAY_Change(void);

#endif
