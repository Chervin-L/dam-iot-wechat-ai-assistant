#include "led.h"
extern u8 flag;

void LED_GPIO_Config(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitTypeDef GPIO_InitStructure;
	
	RCC_APB2PeriphClockCmd(LED_GPIO_CLK,ENABLE);
	GPIO_InitStruct.GPIO_Pin=LED_GPIO_PIN;
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(LED_GPIO_PORT, &GPIO_InitStruct);
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE); //打开端口时钟
	GPIO_InitStructure.GPIO_Pin=LED_GPIO_PIN;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
}

void LED_Change(void)
{

	if(flag==1)
	{
		PCout(13) = ~PCout(13);
	}
}

// PA0
void alert_on(void)
{
	GPIO_SetBits(GPIOB,GPIO_Pin_5);	
}

void alert_off(void)
{
	GPIO_ResetBits(GPIOB,GPIO_Pin_5);			
}
