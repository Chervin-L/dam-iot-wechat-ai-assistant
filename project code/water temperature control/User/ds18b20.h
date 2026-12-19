#ifndef __DS18B20_H
#define __DS18B20_H

#include "sys.h"
#include "delay.h"
#include "stdio.h"

//PA0 引脚定义
#define DS18B20 GPIO_Pin_0
#define DS18B20_PROT GPIOA

#define DS18B20_Low GPIO_ResetBits(DS18B20_PROT,DS18B20)
#define DS18B20_High GPIO_SetBits(DS18B20_PROT,DS18B20)

unsigned char DS18B20_UserConfig(void);
u8 DS18B20_Start_Signal(void);
void DS18B20_Read_Temperature(u8 *rom,u16 *data);
void DS18B20_Read_Rom(void);



#endif

