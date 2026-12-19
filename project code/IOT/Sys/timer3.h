#ifndef __TIMER3_H__
#define __TIMER3_H__

#include "sys.h"

void TIM3_Init(u16 arr,u16 psc);
void TIM3_IRQHandler(void);

#endif
