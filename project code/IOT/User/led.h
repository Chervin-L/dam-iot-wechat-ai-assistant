#ifndef __LED_H__
#define __LED_H__

#include "sys.h"

#define LED_GPIO_PIN GPIO_Pin_13
#define LED_GPIO_PORT GPIOC
#define LED_GPIO_CLK RCC_APB2Periph_GPIOC

void LED_GPIO_Config(void);
void LED_Change(void);
void alert_on(void);
void alert_off(void);

extern u8 flag;
#endif
