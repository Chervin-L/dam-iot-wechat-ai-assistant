#include "key.h"

//void KEY_GPIO_Config(void)
//{
//	GPIO_InitTypeDef GPIO_InitStruct;
//	GPIO_InitTypeDef GPIO_InitStruct2;
//	GPIO_InitTypeDef GPIO_InitStruct3;
//	GPIO_InitTypeDef GPIO_InitStruct4;
//	
//	RCC_APB2PeriphClockCmd(KEY_GPIO_CLK,ENABLE);//GPIO_Pin_15
//	GPIO_InitStruct.GPIO_Pin=KEY_GPIO_PIN;
//	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_IPU;//上拉输入
//	GPIO_Init(KEY_GPIO_PORT, &GPIO_InitStruct);
//	
//	RCC_APB2PeriphClockCmd(KEY_GPIO_CLK,ENABLE);
//	GPIO_InitStruct2.GPIO_Pin=GPIO_Pin_14;
//	GPIO_InitStruct2.GPIO_Mode=GPIO_Mode_IPU;//上拉输入
//	GPIO_Init(GPIOB, &GPIO_InitStruct2);
//	
//	RCC_APB2PeriphClockCmd(KEY_GPIO_CLK,ENABLE);
//	GPIO_InitStruct3.GPIO_Pin=GPIO_Pin_13;
//	GPIO_InitStruct3.GPIO_Mode=GPIO_Mode_IPU;//上拉输入
//	GPIO_Init(GPIOB, &GPIO_InitStruct3);
//	
//	RCC_APB2PeriphClockCmd(KEY_GPIO_CLK,ENABLE);
//	GPIO_InitStruct4.GPIO_Pin=GPIO_Pin_12;
//	GPIO_InitStruct4.GPIO_Mode=GPIO_Mode_IPU;//上拉输入
//	GPIO_Init(GPIOB, &GPIO_InitStruct4);
//}

void Key_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IPU;//上拉输入模式
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_12;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStructure);
}
uint16_t Key_Read(void)
{
	uint8_t temp=0;
	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_12)==0)
	{
		delay_ms(20);
		while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_12)==0);
		delay_ms(20);
		temp=1;
	}
	return temp;
}

//void KEY_CLEAR(void);	//按键设置 GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_15)
//void KEY_ADD(void);	//按键加 GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_14)
//void KEY_SUB(void);	//按键减 GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13)
//void KEY_SWITCH(void); //按键模式 GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_12)
