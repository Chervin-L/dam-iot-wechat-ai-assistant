#include "key.h"
u8 flag=0;
u8 door=0;
//u8 j=0;

void KEY_GPIO_Config(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitTypeDef GPIO_InitStruct2;
	GPIO_InitTypeDef GPIO_InitStruct3;
	GPIO_InitTypeDef GPIO_InitStruct4;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_15;
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_IPU;//上拉输入
	GPIO_Init(GPIOB, &GPIO_InitStruct);
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_InitStruct2.GPIO_Pin=GPIO_Pin_14;
	GPIO_InitStruct2.GPIO_Mode=GPIO_Mode_IPU;//上拉输入
	GPIO_Init(GPIOB, &GPIO_InitStruct2);
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_InitStruct3.GPIO_Pin=GPIO_Pin_13;
	GPIO_InitStruct3.GPIO_Mode=GPIO_Mode_IPU;//上拉输入
	GPIO_Init(GPIOB, &GPIO_InitStruct3);
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_InitStruct4.GPIO_Pin=GPIO_Pin_12;
	GPIO_InitStruct4.GPIO_Mode=GPIO_Mode_IPU;//上拉输入
	GPIO_Init(GPIOB, &GPIO_InitStruct4);
}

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

//void KEY_Scan(void)
//{
//	//j++;
//	if(PBin(15)==0)
//	{
//		delay_ms(5);
//		if(PBin(15)==0)
//		{
//			flag=1;
//		}
//	}while(!PBin(15));
//}

//void ESP32(void)
//{
//	if(PBin(14)==1)
//		delay_ms(5);
//		if(PBin(14)==1)
//		{
//			door=1;
//		}while(PBin(14));
//}
