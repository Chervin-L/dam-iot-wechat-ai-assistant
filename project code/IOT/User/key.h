#ifndef __Key_H__
#define __Key_H__

#include "sys.h"


void KEY_GPIO_Config(void);//4¸ö
//void KEY_Scan(void);
//void ESP32(void);

void Key_Init(void);
uint16_t Key_Read(void);

extern u8 door;
extern u8 flag;
#endif
