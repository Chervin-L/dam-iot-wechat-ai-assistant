#include "sys.h"
#include "DS18B20.h"
//#include "bool.h"
#include "usart1.h"
#include "timer3.h"
#include "PWM.h"

u8 rom1[]={0x28,0x74,0xf6,0x96,0xf0,0x01,0x3c,0xdc};
u8 rom2[]={0x28,0xfd,0xde,0x96,0xf0,0x01,0x3c,0x66};
u8 rom3[]={0x28,0xb5,0xa0,0x95,0xf0,0x01,0x3c,0xf5};
//u8 rom4[]={0x28,0xba,0x4c,0xd0,0x5a,0x20,0x01,0x91};
//u8 rom5[]={0x28,0x96,0x36,0x02,0x00,0x00,0x00,0x02};
//u8 rom6[]={0x28,0x67,0x30,0x03,0x00,0x00,0x00,0x54};  

float tem1,tem2,tem3;
uint8_t Key_Down;

// 定义舵机控制参数
#define NEUTRAL_PULSE 1500  // 停止的脉冲宽度(us);中立值(初始值)90°-1500us
#define PULSE_INCREMENT 200 // 脉冲变化步长;100us--10度
// 全局变量，存储当前脉冲宽度
uint16_t current_pulse = NEUTRAL_PULSE;

// 修改舵机控制函数，使用脉冲宽度控制
void SG90_Set_Pulse(uint16_t pulse_width){
	uint16_t duty = pulse_width/10;
	// 确保脉冲宽度在有效范围内(500-2500us)
	if (pulse_width < 500) pulse_width = 500;
	if (pulse_width > 2500) pulse_width = 2500;
	
	// 计算占空比 (72MHz/(719+1)=100kHz, 每个计数10us)
	TIM_SetCompare3(TIM3, duty);
	current_pulse = pulse_width;
}

// 状态变量，用于防止重复触发
uint8_t high_temp_triggered = 0;
uint8_t low_temp_triggered = 0;

/*
1.360度舵机不能用角度控制，而是用时间控制，需要实验确定转动10度需要的时间。
假设舵机转速为V度/秒，那么转动10度需要的时间T=10/V秒。
例如，如果舵机转速是100度/秒，那么需要100ms。
将脉冲宽度转换为比较值：因为定时器每10us计数一次，所以比较值 = pulse_width / 10
2.根据度数计算时间。假设转速为V度/秒，则转动时间t=|degrees|/V*1000 ms
为了简单，我们以固定速度转动固定时间来实现转动一定角度，
比如转动10度用100ms（要实验调整）
3.初始化舵机角度为90度，这对应脉冲宽度1500us，即停止。所以初始化后舵机是停止的。
*/

//void SG90_Set_Angle(uint8_t angle)
//{
////    if (angle > 180)
////        angle = 180;
//    uint16_t duty = 10 * (angle + 45) / 9; 
//		// 角度转化为占空比，将角度映射到了500-2500us的脉冲宽度--180度舵机
//		// 对于360度舵机，可以直接设置脉冲宽度对应的比较值。
//    TIM_SetCompare3(TIM3, duty); // 设置占空比    
//}  

int main(void)
{
	u16 Temp=0;
//	float Angle = 90;
	
//	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	delay_init();
	SG90_PWM_Init(1999,719);  //初始化舵机
	LED_GPIO_Config();	

	//BEEP_Init();
	Key_Init();
	DS18B20_UserConfig();
	My_USART1();
//	SG90_Set_Angle(Angle);delay_ms(1000);
	LED_Change();
	
	while(1){
		DS18B20_Read_Temperature(rom1,&Temp);
		tem1=Temp/10.0;		
		printf("Temperature1 =%f\r\n",tem1);
		
		DS18B20_Read_Temperature(rom2,&Temp);
		tem2=Temp/10.0;
		printf("Temperature2 =%f\r\n",tem2);
		
		DS18B20_Read_Temperature(rom3,&Temp);
		tem3=Temp/10.0;		
		printf("Temperature3 =%f\r\n",tem3);

		LED_Change();
		
//		if (Angle > 170) Angle = 90;SG90_Set_Angle(Angle);delay_ms(1000); // 舵机角度保护
		// 检查至少两路温度高于28℃
		if((tem1 > 28 && tem2 > 28) || (tem1 > 28 && tem3 > 28) || 
			 (tem2 > 28 && tem3 > 28)){
				 if(!high_temp_triggered) {
					 // 正向转动
					SG90_Set_Pulse(NEUTRAL_PULSE + PULSE_INCREMENT);
					delay_ms(500); // 转动一段时间
					SG90_Set_Pulse(NEUTRAL_PULSE); // 停止
					high_temp_triggered = 1;
					low_temp_triggered = 0;
			}
		}
		// 检查三路温度均低于16℃
		else if (tem1 < 24 && tem2 < 24 && tem3 < 24){
			if(!low_temp_triggered) {
				// 反向转动
				SG90_Set_Pulse(NEUTRAL_PULSE - PULSE_INCREMENT);
				delay_ms(500); // 转动一段时间
				SG90_Set_Pulse(NEUTRAL_PULSE); // 停止
				low_temp_triggered = 1;
				high_temp_triggered = 0;
			}
		}
		// 温度在中间范围，重置触发状态
		else {
				high_temp_triggered = 0;
				low_temp_triggered = 0;
				// 确保舵机停止
				SG90_Set_Pulse(NEUTRAL_PULSE);
		}
		delay_ms(1000); // 等待1秒后再次检查温度
	}
}

//// 中断服务函数
//void EXTI15_10_IRQHandler(void) {
//    if (EXTI_GetITStatus(EXTI_Line12) != RESET) {
//        // 简单延时消抖（或通过定时器优化）
//        delay_ms(20);
//        if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_12) == 0) {  // 确认低电平
//            Angle += 20;
//            if (Angle > 180) Angle = 90;
//            Set_Servo_Angle(Angle);
//        }
//        EXTI_ClearITPendingBit(EXTI_Line12);  // 清除中断标志
//    }
//}


