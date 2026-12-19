#include "delay.h"
#include "hc-sr04.h"
uint32_t d;      //计算出的距离

//超声波初始化函数
void sr04_init(void)
{	
	GPIO_InitTypeDef GPIO_InitStructure;
		 	       
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);//时钟使能
    
	GPIO_InitStructure.GPIO_Pin = TRIG_PIN;		//PC15接TRIG
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;//推挽输出模式
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;	      //速度
	GPIO_Init(TRIG_PORT, &GPIO_InitStructure);	         //初始化GPIO 

	GPIO_InitStructure.GPIO_Pin = ECHO_PIN;				 //PC14接ECH0
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING; //浮空输入
	GPIO_Init(ECHO_PORT,&GPIO_InitStructure);		//初始化GPIO 

//	GPIO_ResetBits(GPIOC,GPIO_Pin_8);//PC8初始状态为低电平，看时序图	
}

/*获取距离
15--TRIG
14--ECHO*/
float Senor_Using(void)//单精度数据类型
{
  float length=0,sum=0;
	u16 tim;
	unsigned int i=0;
	/*测五次数据计算一次平均值*/
	while(i!=5)
	{
		GPIO_SetBits(TRIG_PORT,TRIG_PIN);//拉高信号，作为触发信号
		delay_us(20);//高电平信号超过10us
		GPIO_ResetBits(TRIG_PORT,TRIG_PIN);//低电平,等待回响信号
		while(!GPIO_ReadInputDataBit(ECHO_PORT,ECHO_PIN));	//等待高电平
		TIM_Cmd(TIM2,ENABLE);//回响信号到来，开启定时器计数
		i+=1;//每收到一次回响信号+1,收到5次就计算均值
		while(GPIO_ReadInputDataBit(ECHO_PORT,ECHO_PIN))//回响信号消失
		TIM_Cmd(TIM2,DISABLE);//关闭定时器
		tim=TIM_GetCounter(TIM2);//获取计TIM2数寄存器中的计数值
		length=(tim+overcount*1000)/58.0;//通过回响信号计算距离
		sum=length+sum;
    TIM2->CNT=0;//将TIM2计数寄存器的计数值清零
		overcount=0;//中断溢出次数清零
		delay_ms(100);
	}
	length=sum/5;//距离作为函数返回值
	return length;
}

/*//int32_t sr04_get_distance(void);
	uint32_t d;
	d=sr04_get_distance();
	printf("distance=%fcm\r\n",Senor_Using());
	uint32_t t;	
		
	//PC8高电平
	GPIO_SetBits(TRIG_PORT,TRIG_PIN);
	delay_us(20);	//持续10us以上
	GPIO_ResetBits(TRIG_PORT,TRIG_PIN);//PC8低电平
	
	while(!GPIO_ReadInputDataBit(ECHO_PORT,ECHO_PIN));	//等待高电平
	
	//等待PC9出现高电平
	t=0;
	while(ECHO_PIN==0)
	{	
		//超时处理
		t++;
		delay_us(1);
		
		//如果超时，就返回一个错误码
		if(t >= 10000)
			return -1;
	
	}

	//测量高电平的时间
	t=0;
	while(GPIO_ReadInputDataBit(ECHO_PORT,ECHO_PIN))
	{	
		t++;
		delay_us(9);	//9us == 3mm
		
		//如果超时，就返回一个错误码
		if(t >= 10000)
			return -2;
	}
		
	//由于测量的时间，就是超声波从发射到返回的时间	
	d = t*0.3;
	
	return d;
*/

