#include "relay.h"

extern u8 switchFlag;//直接用PB12控制，何必多一个标志位

//GPIO输入	PB9
void RELAY_Config(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
 	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOC, &GPIO_InitStructure);
	
	RELAY_OFF;
}


//void RELAY_Switch(void)
//{
//	if(switchFlag == 1){
//		RELAY_ON;
//	}
//	else{
//		RELAY_OFF;
//	}
//}

