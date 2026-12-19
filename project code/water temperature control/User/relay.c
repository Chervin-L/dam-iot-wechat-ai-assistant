#include "relay.h"

extern u8 switchFlag;//直接用PB12控制，何必多一个标志位

//PC15
void RELAY_Config(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC,ENABLE);
	
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_15;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_Init(GPIOC, &GPIO_InitStruct);
	
	RELAY_OFF;
}

void RELAY_Change(void)
{
	if(switchFlag == 1){
		RELAY_ON;
	}
	else{
		RELAY_OFF;
	}
}


