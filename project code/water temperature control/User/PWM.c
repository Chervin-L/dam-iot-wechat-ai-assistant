#include "PWM.h"

void SG90_PWM_Init(u16 arr, u16 psc)
{
      GPIO_InitTypeDef GPIO_InitStructure;
      TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
      TIM_OCInitTypeDef TIM_OCInitStructure;
 
      // 使能定时器TIM3时钟，注意TIM3时钟为APB1，而非APB2
      RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
 
      // 使能PWM输出GPIO口时钟
      RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
      GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;       // 定时器TIM3的PWM输出通道3，TIM3_CH3
      GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP; // 复用推挽输出
      GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
      GPIO_Init(GPIOB, &GPIO_InitStructure); // 初始化GPIO
 
      TIM_TimeBaseStructure.TIM_Period = arr;//自动重装值
      TIM_TimeBaseStructure.TIM_Prescaler =psc; //时钟预分频数
      TIM_TimeBaseStructure.TIM_ClockDivision = 0;
      TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;//TIM向上计数模式
      TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure); //初始化TIM3
 
      //初始化TIM3_CH3的PWM模式
      TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
      TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
      TIM_OCInitStructure.TIM_Pulse = 0;
      TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
 
      TIM_OC3Init(TIM3, &TIM_OCInitStructure);
      TIM_OC3PreloadConfig(TIM3, TIM_OCPreload_Enable);//使能通道的预装载寄存器
      
      TIM_ARRPreloadConfig(TIM3, ENABLE); //使能重装寄存器
      TIM_Cmd(TIM3, ENABLE);//使能定时器TIM3，准备工作 
}

//void Pwm_Init(void) {
//    GPIO_InitTypeDef GPIO_InitStructure;
//    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
//    TIM_OCInitTypeDef TIM_OCInitStructure;

//    // 1. 使能时钟（TIM4属于APB1总线）
//    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);  // GPIOB时钟
//    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);   // TIM4时钟

//    // 2. 配置PB9为TIM4_CH4复用推挽输出
//    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
//    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;       // 复用推挽输出
//    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
//    GPIO_Init(GPIOB, &GPIO_InitStructure);

//    // 3. 配置TIM4时基（20ms周期）
//    TIM_TimeBaseInitStructure.TIM_Period = 20000 - 1;     // ARR = 19999 → 20ms
//    TIM_TimeBaseInitStructure.TIM_Prescaler = 72 - 1;     // 72MHz/72=1MHz → 1μs/计数
//    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
//    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
//    TIM_TimeBaseInit(TIM4, &TIM_TimeBaseInitStructure);

//    // 4. 配置PWM通道4
//    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
//    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
//    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;  // 高电平有效
//    TIM_OCInitStructure.TIM_Pulse = 0;                      // 初始1.5ms（90度）
//    TIM_OC4Init(TIM4, &TIM_OCInitStructure);                   // 通道4初始化

//    // 5. 启用预装载
//    TIM_OC4PreloadConfig(TIM4, TIM_OCPreload_Enable);          // 通道4预装载
//    TIM_ARRPreloadConfig(TIM4, ENABLE);                        // 自动重装载预装载

//    // 6. 启动定时器
//    TIM_Cmd(TIM4, ENABLE);
//}

//void Pwm_Init(void)
//{
//	GPIO_InitTypeDef GPIO_InitStructure;
//	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
//	TIM_OCInitTypeDef TIM_OCInitStructure;
//	
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB| RCC_APB2Periph_AFIO,ENABLE);
//	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);
//	
//	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
//	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 ;
//	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
//	GPIO_Init(GPIOB, &GPIO_InitStructure);
//	
//	TIM_InternalClockConfig(TIM3);
//	
// // 配置TIM3为20ms周期
//	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
//	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
//	TIM_TimeBaseInitStructure.TIM_Period = 2000-1;
//	TIM_TimeBaseInitStructure.TIM_Prescaler = 720-1;
//	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
//	TIM_TimeBaseInit(TIM3,&TIM_TimeBaseInitStructure);
//	
//    // 配置PWM通道2
//    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
//    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
//    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
//    TIM_OC2Init(TIM3, &TIM_OCInitStructure); // 通道2初始化
//    TIM_OC2PreloadConfig(TIM3, TIM_OCPreload_Enable);

//    TIM_Cmd(TIM3, ENABLE);
//}


//{
//	GPIO_InitTypeDef PWM_Initstructure;  //定义GPIO端口结构体
//	TIM_TimeBaseInitTypeDef TIM_Initstructure;	//定义TIM结构体
//	TIM_OCInitTypeDef OC_Initstructure;	//定义输出比较结构体
//	
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE); //打开端口时钟
//	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);	//打开定时器的时钟
//	
//	PWM_Initstructure.GPIO_Pin = GPIO_Pin_5;
//	PWM_Initstructure.GPIO_Mode = GPIO_Mode_AF_PP;
//	PWM_Initstructure.GPIO_Speed = GPIO_Speed_50MHz;
//	GPIO_Init(GPIOB, &PWM_Initstructure);
//	
//	TIM_Initstructure.TIM_ClockDivision = TIM_CKD_DIV1;   //不分频
//	TIM_Initstructure.TIM_CounterMode = TIM_CounterMode_Up;  //向上计数
//	TIM_Initstructure.TIM_Period = 20000-1;//200-1;
//	TIM_Initstructure.TIM_Prescaler = 72-1;//7200-1;
//	TIM_TimeBaseInit(TIM3, &TIM_Initstructure);
//	TIM_Cmd(TIM3, ENABLE);	//使能时钟
//	
//	OC_Initstructure.TIM_OCMode = TIM_OCMode_PWM1;	//采用PWM1模式,PWM1和PWM2的区别请继续往下看
//	OC_Initstructure.TIM_OutputState = TIM_OutputState_Enable;  //配置输出使能OR使能
//	OC_Initstructure.TIM_OCPolarity = TIM_OCPolarity_Low; //比较输出极性
//	TIM_OC2Init(TIM3, &OC_Initstructure);		//输出比较初始化
//	TIM_OC2PreloadConfig(TIM3, TIM_OCPreload_Enable);		//启用CCR2上的TIM3外围预加载寄存器。
//}

//// 新增外部中断配置函数
//void EXTI12_Config(void) {
//    GPIO_InitTypeDef GPIO_InitStruct;
//    EXTI_InitTypeDef EXTI_InitStruct;
//    NVIC_InitTypeDef NVIC_InitStruct;

//    // 开启GPIOB和AFIO时钟
//    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, ENABLE);

//    // 配置PB12为上拉输入
//    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_12;
//    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;  // 上拉输入
//    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
//    GPIO_Init(GPIOB, &GPIO_InitStruct);

//    // 映射PB12到EXTI12
//    GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource12);

//    // 配置EXTI12为下降沿触发
//    EXTI_InitStruct.EXTI_Line = EXTI_Line12;
//    EXTI_InitStruct.EXTI_Mode = EXTI_Mode_Interrupt;
//    EXTI_InitStruct.EXTI_Trigger = EXTI_Trigger_Falling;  // 下降沿触发
//    EXTI_InitStruct.EXTI_LineCmd = ENABLE;
//    EXTI_Init(&EXTI_InitStruct);

//    // 配置NVIC优先级
//    NVIC_InitStruct.NVIC_IRQChannel = EXTI15_10_IRQn;
//    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;
//    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;
//    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
//    NVIC_Init(&NVIC_InitStruct);
//}

