五路ds18b20
PA0

烟雾
dac1 通道一
PA1

timer3的times定义在adc，烟雾，但没有使用

光敏电阻
PA4 adc2

温湿度模块
PA5

esp826601s
usart2(usart3 PB10 PB11 不可用) PA2 PA3 + timer3


usart1,串口调试，PA9 PA10

pca9685相关IIC pb8 pb9

//mpu6050

//oled  PB11 PB12 PB13 PB14 PB15
oled	
scl：pb11
sda：pb10

beep PA8

默认复用功能表格：
TIM2的CH1234:PA_0 1 2 3；
TIM3的CH1234:PA_6 7 PB0 1；
TIM1的CH1234:PA_8 9 10 11;//PA_12 PB_12 13 14 15 TIM1
TIM4的CH1234:PB_6 7 8 9 
ADC12：PA012367 PB01

//---------------------------------------------------------------------//
	BEEP PB7 RCC_APB2Periph_GPIOB
	LED PC13 RCC_APB2Periph_GPIOC
	OLED	 RCC_APB2Periph_GPIOB
		scl：pb11
		sda：pb10
	DS18B20 PA0(PA7)	RCC_APB2Periph_GPIOA
	USART1 	RCC_APB2Periph_USART1 | RCC_APB2Periph_GPIOA
		TX:	PA9
		PX:	PA10
	YF-Sxx	TIM3 EXIT
		PC14
	RELAY PC15 RCC_APB2Periph_GPIOC
		KEY		 RCC_APB2Periph_GPIOB
		clear:	PB15
		add:	PB14
		sub:	PB13
		switch:	PB12
		
	