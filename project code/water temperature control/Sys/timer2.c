#include "timer2.h"
#include "oled.h"
#include "esp8266.h"

GOLBAL_FLOW golbal_flow;

#define Flow_Model_4       1            //4分管定义为1；6分管定义为0
#define MODE_4_K               7.5f
#define MODE_4_PLUSE_CNT_1L		 450.0f
#define MODE_6_K               5.5f
#define MODE_6_PLUSE_CNT_1L    330.0f
#define	FLOW_FULL					     1000000

unsigned long g_waterFlowCnt = 0; //检测速度转化来的脉冲量
float g_waterFlow = 0;		  //瞬时流量
float g_totalFlow = 0;		  //累计流量
float g_alarmTotalFlow = 5;		  //流量报警值
u8 switchFlag = 0; //水泵开关标志

float water_acculat,water_instant;
//unsigned char buzzerCnt = 0;

// 修改于：STM32F103zet6；https://www.cnblogs.com/yangrourou/p/17245962.html

/********************
①使能定时器时钟。
RCC_APB1PeriphClockCmd();
② 初始化定时器，配置ARR,PSC。
TIM_TimeBaseInit();
③定时器中断配置，同时配置NVIC。
void TIM_ITConfig();
NVIC_Init();
④使能定时器。
TIM_Cmd();
⑤编写中断服务函数。
TIMx_IRQHandler();
*****************/

//用 PB8 的外部中断来获取低电平的脉冲
void Exit9_5_Config(void)
{	
	GPIO_InitTypeDef GPIO_InitStructure;
  EXTI_InitTypeDef EXTI_InitStructure;
  NVIC_InitTypeDef NVIC_InitStructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, ENABLE);
	
	//GPIO配置输出 未添加这个依然能计数	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING; // 或 GPIO_Mode_IPU/GPIO_Mode_IPD      
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;			// 显式配置（输入模式下无影响）
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	//EXTI配置 EXTI9_5 line
  GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource8);// 映射PB8到EXTI8
  EXTI_ClearITPendingBit(EXTI_Line8);
  EXTI_InitStructure.EXTI_Line = EXTI_Line8;
  EXTI_InitStructure.EXTI_LineCmd = ENABLE;
  EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
  EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;    // 下降沿触发中断
  EXTI_Init(&EXTI_InitStructure);
	
  //中断配置	
  NVIC_InitStructure.NVIC_IRQChannel = EXTI9_5_IRQn;
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x02; 
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x02;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
  NVIC_Init(&NVIC_InitStructure);  
}

void EXTI9_5_IRQHandler(void)
{
  if(EXTI_GetITStatus(EXTI_Line8) != RESET)
  {
    golbal_flow.pluse_1s++;           //下降沿采集脉冲数
  }
  EXTI_ClearITPendingBit(EXTI_Line8); //清除Line2的中断标志位
}

void Flow_Read(void)
{
	if(golbal_flow.receive_flag)
	{
		if(golbal_flow.pluse_1s > 0)
		{
      #ifdef Flow_Model_4
			/*计算公式：
				累计流量 = 对瞬时流量做积分
								 = (脉冲频率 / 300个脉冲)    //1L需要300个脉冲，脉冲频率HZ
			*/
			golbal_flow.acculat += golbal_flow.pluse_1s / MODE_4_PLUSE_CNT_1L;   //单位L
				
			/*计算公式：
						瞬时流量 = (脉冲频率 / 450个脉冲) * 60s 
										 = 脉冲频率 / 7.5(流量系K)
			若1 L/min,频率F = 7.5*Q（L/min），F = 450个；实测确实为1 L/min ==》1min应计450个脉冲
			*/
			golbal_flow.instant = golbal_flow.pluse_1s / MODE_4_K;  //单位（L/min）
      
      #else
      	/*计算公式：
				累计流量 = 对瞬时流量做积分
								 = (脉冲频率 / 330个脉冲)    //1L需要330个脉冲，脉冲频率HZ
			*/
			golbal_flow.acculat += golbal_flow.pluse_1s / MODE_6_PLUSE_CNT_1L;   //单位L
				
			/*计算公式：
						瞬时流量 = ((脉冲频率 + 3) / 330个脉冲) * 60s 
										 = (脉冲频率 + 3) / 5.5(流量系K)
			*/
			golbal_flow.instant = (golbal_flow.pluse_1s + 3) / MODE_6_K;  //单位（L/min）
      #endif
      
			if(golbal_flow.acculat >= FLOW_FULL){
				golbal_flow.acculat = 0;
			}
		}
		else{
			golbal_flow.instant  = 0;
		}
		water_instant = golbal_flow.instant;
		water_acculat = golbal_flow.acculat;
		OLED_ShowString(1,1,"Instant:");OLED_ShowString(3,1,"Acculat:");
		OLED_ShowNum(2,2,water_instant,2);
		OLED_ShowNum(4,2,water_acculat,2);
		printf("瞬时流量：%.2f（L/min） 累计流量：%.2f（L）\r\n",water_instant,water_acculat);		
		golbal_flow.receive_flag = 0;     			 //接收完成标志位清零
    golbal_flow.pluse_1s = 0;	
//		LED_Change();   //LED1灯 取反提示系统正常运行
	}
}

void KEY_Scan(void)//需要中断！不妨逐步试验。
{
	if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_15) == 0) // 设置键按下
	{
		delay_ms(20);
		// 清零
		if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_15) == 0)
		{
//      buzzerCnt = 0;
			g_waterFlow = 0;
			g_totalFlow = 0;
		}
		while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_15) == 0);
	}

	if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_14) == 0) // 加键按下
	{
		delay_ms(180);
		
		if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_14) == 0)
		{
			if (g_alarmTotalFlow < 99.9) // 设置值++
			{
				g_alarmTotalFlow = g_alarmTotalFlow + 0.1;
			}
		}
	}

	if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13) == 0) // 减键按下
	{
		delay_ms(180);
		
		if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13) == 0) // 减键按下
		{
			if (g_alarmTotalFlow > 0.1) // 设置值--
			{
				g_alarmTotalFlow = g_alarmTotalFlow - 0.1;
			}
		}
	}

	if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_12) == 0) // 切换
	{
		delay_ms(20);
		if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_12) == 0)
		{
//      buzzerCnt = 0;
			switchFlag = ~switchFlag; //启停水泵
		}
		while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_12) == 0);
	}
}

void TIM2_Init(u16 arr,u16 psc)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	NVIC_InitTypeDef NVIC_InitStruct;
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);

	//定时器 TIM2 初始化
	TIM_TimeBaseInitStruct.TIM_Period=arr;//设置自动重装载寄存器周期的值
	TIM_TimeBaseInitStruct.TIM_Prescaler=psc;//设置时钟频率除数的预分频值
	TIM_TimeBaseInitStruct.TIM_ClockDivision=0;//设置时钟分割
	TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up;//TIM 向上计数
	//TIM_RepetitionCounter,timer1,timer8
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStruct);//初始化 TIM2
	
	TIM_ITConfig(TIM2, TIM_IT_Update,ENABLE);//允许更新中断

	//中断优先级 NVIC 设置
	NVIC_InitStruct.NVIC_IRQChannel=TIM2_IRQn;//TIM2 中断
	NVIC_InitStruct.NVIC_IRQChannelCmd=ENABLE;//IRQ 通道被使能
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority=0;//先占优先级 0 级
	NVIC_InitStruct.NVIC_IRQChannelSubPriority=3;//从优先级 3 级
	NVIC_Init(&NVIC_InitStruct);//初始化 NVIC 寄存器
	TIM_Cmd(TIM2,ENABLE);//使能 TIM2
}

//定时器 2 中断服务程序
void TIM2_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM2,TIM_IT_Update)!=RESET)//检查指定的TIM中断发生与否:TIM 中断源 
	{
		TIM_ClearITPendingBit(TIM2,TIM_IT_Update);//清除TIMx更新中断标志 
		golbal_flow.receive_flag = 1;
//		TIM_Cmd(TIM2, DISABLE);
	}
}

