#ifndef __TIMER3_H
#define __TIMER3_H
#include "sys.h"
#include "stm32f10x_tim.h"

// 计算舵机角度对应的脉冲宽度
u16 Servo_Angle_To_Pulse(u8 angle);
// 控制舵机转动到指定角度
void Servo_Control(u8 angle);
void TIM3_PWM_Init(u16 arr, u16 psc);

#endif
