#ifndef __USART3_H
#define __USART3_H


#include <stdarg.h>
#include <stdio.h>	 	 
#include <string.h>	 
#include "sys.h"
#include "usart1.h"
#include "delay.h"
#include "sys.h"
#include "timer3.h"

#define USART2_MAX_RECV_LEN 1024
#define USART2_MAX_SEND_LEN 1024

extern vu16 USART2_RX_STA;         		//接收状态标记
extern u8 USART2_RX_BUF[USART2_MAX_RECV_LEN]; 		//接收缓冲,最大USART3_MAX_RECV_LEN个字节.
extern u8 USART2_TX_BUF[USART2_MAX_SEND_LEN]; 		//发送缓冲,最大USART3_MAX_SEND_LEN字节

void uart2_init(u32 bound);
void u2_printf(char* fmt,...);
void Uart2_SendStr(u8* SendBuf,u8 len);
//void send_data(u8 hongwai,u8 hujiao);
#endif
