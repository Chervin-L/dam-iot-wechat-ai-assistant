#ifndef __Key_H__
#define __Key_H__

#include "stm32f10x.h"
#include "stm32f10x_gpio.h"
#include "stdio.h"

//°´¼ü

#define KEY_GPIO_PIN   GPIO_Pin_15
#define KEY_GPIO_PORT  GPIOB
#define KEY_GPIO_CLK  RCC_APB2Periph_GPIOB

void KEY_GPIO_Config(void);
//void ESP32(void);
#include "Delay.h"
void Key_Init(void);
uint16_t Key_Read(void);

//extern u8 door;
//extern u8 flag;
#endif
