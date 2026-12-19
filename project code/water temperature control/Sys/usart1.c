#include "sys.h"
#include "usart1.h"
/*
1、串口时钟、GPIOA时钟使能
2、GPIO端口模式设置
3、串口参数初始化
4、使能串口
5、编写中断处理函数
*/
void My_USART1(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	USART_InitTypeDef USART1_InitStruct;
	NVIC_InitTypeDef NVIC_InitStruct;
	//1、串口时钟、GPIOA时钟使能
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1|RCC_APB2Periph_GPIOA,ENABLE);
	//2、GPIO端口模式设置
	GPIO_InitStruct.GPIO_Pin=USART1_GPIO_PIN_TX;//PA9
	GPIO_InitStruct.GPIO_Mode= GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStruct);

	GPIO_InitStruct.GPIO_Pin=USART1_GPIO_PIN_RX;//PA10
	GPIO_InitStruct.GPIO_Mode= GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIOA, &GPIO_InitStruct);
	//3、串口参数初始化
	USART1_InitStruct.USART_BaudRate=9600;//9600,115200
	USART1_InitStruct.USART_HardwareFlowControl=USART_HardwareFlowControl_None;
	USART1_InitStruct.USART_Mode=USART_Mode_Rx|USART_Mode_Tx;
	USART1_InitStruct.USART_Parity=USART_Parity_No;//无校验
	USART1_InitStruct.USART_StopBits=USART_StopBits_1;//停止位
	USART1_InitStruct.USART_WordLength=USART_WordLength_8b;
	
	USART_Init(USART1,&USART1_InitStruct);
	//4、开启中断并且初始化NVIC
	USART_ITConfig(USART1,USART_IT_RXNE, ENABLE);
	NVIC_InitStruct.NVIC_IRQChannel=USART1_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelCmd=ENABLE;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority=2;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority=2;
	NVIC_Init(&NVIC_InitStruct);
	//5、使能串口
	USART_Cmd(USART1,ENABLE);
	//6、编写中断处理函数
}

void USART_SendByte(USART_TypeDef* USARTx, uint16_t Data)
{
  /* Check the parameters */
  assert_param(IS_USART_ALL_PERIPH(USARTx));
  assert_param(IS_USART_DATA(Data)); 
    
  /* Transmit Data */
  USARTx->DR = (Data & (uint16_t)0x01FF);
	while(USART_GetFlagStatus(USART1,USART_FLAG_TXE)==RESET);
}

void USART_SendString(USART_TypeDef* USARTx,char *str)
{
	while(*str!='\0')
	{
		USART_SendByte(USARTx,*str++);
	}
	while(USART_GetFlagStatus(USARTx,USART_FLAG_TC)==RESET);
}

uint8_t USART_ReceiveByte(USART_TypeDef* USARTx)
{
	while(USART_GetFlagStatus(USARTx,USART_FLAG_RXNE)==RESET);
	return (uint8_t)USART_ReceiveData(USART1);
}

void USART1_IRQHandler(void)
{
	u16 temp;
//	while(USART_GetITStatus(USART1,USART_FLAG_RXNE)==RESET);
	if(USART_GetITStatus(USART1,USART_FLAG_RXNE)!=RESET)
	{
		temp=USART_ReceiveByte(USART1);
	}
	USART_SendByte(USART1,temp);
}

#pragma import(__use_no_semihosting)             
                 
struct __FILE 
{ 
	int handle; 

}; 

FILE __stdout;          
_sys_exit(int x) 
{ 
	x = x; 
} 

int fputc(int ch, FILE *f)
{
		
		USART_SendData(USART1, (uint8_t) ch);			
		while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);			
		return (ch);
}


int fgetc(FILE *f)
{		
		while (USART_GetFlagStatus(USART1, USART_FLAG_RXNE) == RESET);
		return (int)USART_ReceiveData(USART1);
}
