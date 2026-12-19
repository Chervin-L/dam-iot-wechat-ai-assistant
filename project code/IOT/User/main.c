#include "sys.h"
#include "oled.h"
#include "DS18B20.h"
#include "timer2.h"
#include "relay.h"
#include "adc.h"
#include "adc2.h"
#include "dht11.h"
#include "bool.h"
#include "usart.h"
#include "esp8266.h"
#include "onenet.h"

u8 rom1[]={0x28,0x74,0xf6,0x96,0xf0,0x01,0x3c,0xdc};
u8 rom2[]={0x28,0xfd,0xde,0x96,0xf0,0x01,0x3c,0x66};
u8 rom3[]={0x28,0xb5,0xa0,0x95,0xf0,0x01,0x3c,0xf5};
u8 rom4[]={0x28,0xba,0x4c,0xd0,0x5a,0x20,0x01,0x91};
u8 rom5[]={0x28,0x96,0x36,0x02,0x00,0x00,0x00,0x02};
u8 rom6[]={0x28,0x67,0x30,0x03,0x00,0x00,0x00,0x54};  

//extern u8 flag;

u8 tempValue=0;
u8 humidity=0;
float tem1,tem2,tem3,tem4,tem5,tem6,ppm,distance,liang;
float Angle = 90;
extern float water_acculat,water_instant;
char *gateswitch;
u8 gateswitch2 = 1;

void Set_Servo_Angle(uint16_t angle) {
    uint16_t pulse = (angle * 2000 / 180) + 500; // 转换角度到脉冲宽度
    TIM_SetCompare4(TIM4, pulse);
}


int main(void)
{
	u16 Tem=0;
	u8 i=0;	//switch用
	unsigned char *dataPtr;

//	unsigned short timeCount = 0;	//发送间隔变量

	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	delay_init();
	LED_GPIO_Config();

	Usart1_Init(115200);	//串口1，打印信息用
	Usart2_Init(115200);	//串口2，驱动ESP8266用
	TIM2_Init(9999,7199);	//计时1S
	LED_Change();
	//BEEP_Init();

	DS18B20_UserConfig();
	//TIM2_Init(999,71);//1ms,(5999,71)0.5s,cnt=1000.(9999,7199)1s
	DHT11_Init();
	MQ2_Init();
	LSENS_Init();
	KEY_GPIO_Config();
	OLED_Init();
	RELAY_Config();
	Exit9_5_Config();			//外部中断检测脉冲个数
	LED_Change();delay_ms(500);
	OLED_ShowString(1, 1, "Start working");
	OLED_ShowString(2, 1, "WELCOME CHERVIN");
	OLED_ShowString(3, 1, "Hardware init OK");
	
	ESP8266_Init();
	OneNet_DevLink();
//	while(OneNet_DevLink())			//接入OneNET
//	delay_ms(500);
	OneNET_Subscribe();  //ONeNET订阅
	OLED_ShowString(4, 1, "ESP8266_Init OK");
	LED_Change();delay_ms(1000);OLED_Clear();
	
	while(1){
			switch(i){
				case 0:
					DHT11_Read_Data(&tempValue,&humidity);
					ppm=MQ2_GetPPM();
					liang=LSENS_GetLight();
					
					OLED_ShowString(1,1,"Temp:   Humi:");OLED_ShowString(3,1,"smoke:   light:");
					OLED_ShowNum(2,2,tempValue,2);OLED_ShowNum(2,12,humidity,2);
					OLED_ShowNum(4,2,ppm,1);OLED_ShowNum(4,12,liang,2);
					
					delay_ms(1000);
					UsartPrintf(USART_DEBUG,"Temperature= %d ℃\r\n",tempValue);	//℃
					UsartPrintf(USART_DEBUG,"Humidity= %d RH\r\n",humidity);	//%RH
					UsartPrintf(USART_DEBUG,"Smoke= %.2f mg/m^3\r\n",ppm);
					UsartPrintf(USART_DEBUG,"Light= %.2f lx\r\n",liang);
					delay_ms(1000);OLED_Clear();LED_Change();i++;break;
				case 1:
					OLED_ShowString(1,1,"Temp1:   Temp2:");
					DS18B20_Read_Temperature(rom1,&Tem);tem1=Tem/10.0;
					OLED_ShowNum(2,2,tem1,2);
					DS18B20_Read_Temperature(rom2,&Tem);tem2=Tem/10.0;
					OLED_ShowNum(2,12,tem2,2);					
					
					OLED_ShowString(3,1,"Temp3:   Temp4:");
					DS18B20_Read_Temperature(rom3,&Tem);tem3=Tem/10.0;
					OLED_ShowNum(4,2,tem3,2);
					DS18B20_Read_Temperature(rom4,&Tem);tem4=Tem/10.0;
					OLED_ShowNum(4,12,tem4,2);
					LED_Change();
				
					delay_ms(1000);
					UsartPrintf(USART_DEBUG,"Temp1= %.2f ℃\r\n",tem1);
					UsartPrintf(USART_DEBUG,"Temp2= %.2f ℃\r\n",tem2);
					UsartPrintf(USART_DEBUG,"Temp3= %.2f ℃\r\n",tem3);
					UsartPrintf(USART_DEBUG,"Temp4= %.2f ℃\r\n",tem4);
					delay_ms(1000);OLED_Clear();LED_Change();i++;break;
				case 2:
					DS18B20_Read_Temperature(rom5,&Tem);tem5=Tem/10.0;
					DS18B20_Read_Temperature(rom6,&Tem);tem6=Tem/10.0;
					
					OLED_ShowString(1,1,"Water1:");OLED_ShowString(3,1,"Water2:");
					OLED_ShowNum(2,2,tem5,2);OLED_ShowNum(4,2,tem6,2);
					
					delay_ms(1000);
					UsartPrintf(USART_DEBUG,"Temp5= %.2f ℃\r\n",tem5);
					UsartPrintf(USART_DEBUG,"Temp6= %.2f ℃\r\n",tem6);
					delay_ms(1000);OLED_Clear();i++;break;
				case 3:
					Flow_Read();
					OLED_ShowString(1,1,"Instant:");OLED_ShowString(3,1,"Acculat:");
					OLED_ShowNum(2,2,water_instant,2);OLED_ShowNum(4,2,water_acculat,2);
					UsartPrintf(USART_DEBUG,"瞬时流量：%.2f（L/min） 累计流量：%.2f（L）\r\n",water_instant,water_acculat);		
					delay_ms(1000);OLED_Clear();i++;break;
				case 4:
					gateswitch2 = GPIO_ReadOutputDataBit(GPIOB,GPIO_Pin_6);
					
					OLED_ShowString(1,1,"Gate_State");
					if(PCout(13)==1){	//pc13小灯关闭
						gateswitch = "true";
						OLED_ShowString(2,6,"1");
						UsartPrintf(USART_DEBUG,"     Gate_Switch: 1\r\n");
						delay_ms(1000);ESP8266_Clear();
					}
					else{
						gateswitch = "false";
						OLED_ShowString(2,6,"2");
						UsartPrintf(USART_DEBUG,"     Gate_Switch: 2\r\n");
						delay_ms(1000);
					}
						OLED_ShowString(3,1,"Gate_Switch_New:");		
						delay_ms(1000);OLED_Clear();i=0;break;
		}
		OneNet_SendData();	//发送数据
		ESP8266_Clear();
		dataPtr = ESP8266_GetIPD(0);
		if(dataPtr != NULL)
		{
			OneNet_RevPro(dataPtr);
		}LED_Change();
	}		
}


//						distance=Senor_Using();
//						OLED_ShowString(3,1,"Distance:");
//						OLED_ShowNum(4,5,distance,2);
//						UsartPrintf(USART_DEBUG,"Distance= %d cm\r\n",distance);
//						
//						//ESP8266_Clear();
//					delay_ms(10);OLED_Clear();i=0;break;

//					LED_Change();
//				  Angle += 10;
//          if (Angle > 180) Angle = 90;
//          Set_Servo_Angle(Angle);
//					delay_ms(1000);OLED_Clear();

// 中断服务函数
void EXTI15_10_IRQHandler(void) {
    if (EXTI_GetITStatus(EXTI_Line12) != RESET) {
        // 简单延时消抖（或通过定时器优化）
        delay_ms(20);
        if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_12) == 0) {  // 确认低电平
            Angle += 20;
            if (Angle > 180) Angle = 90;
            Set_Servo_Angle(Angle);
        }
        EXTI_ClearITPendingBit(EXTI_Line12);  // 清除中断标志
    }
}

