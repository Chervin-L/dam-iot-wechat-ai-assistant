#include "DS18B20.h"

unsigned char DS18B20_UserConfig(void){

	GPIO_InitTypeDef GPIO_InitStructure;//定义结构体
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);//配置PA0时钟
	GPIO_InitStructure.GPIO_Pin = DS18B20;//PA0
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;//端口输出速率
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;//推挽输出模式
	GPIO_Init(DS18B20_PROT,&GPIO_InitStructure);//初始串口
	return DS18B20_Start_Signal();
}
//输入输出模式选择函数 
void Output_Input_Mode(u8 cmd){
	
	GPIO_InitTypeDef GPIO_InitStructure;//定义结构体
	
	if(cmd){//1：输出模式
	
	GPIO_InitStructure.GPIO_Pin = DS18B20;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;//端口输出速率
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;//推挽输出模式
	}
	else{//0:输入模式
		
	GPIO_InitStructure.GPIO_Pin = DS18B20;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;//上拉模式
	}
	GPIO_Init(DS18B20_PROT,&GPIO_InitStructure);//初始串口
}
//启动信号 判断是否成功
u8 DS18B20_Start_Signal(void){

	u8 data;
	
	//写
	Output_Input_Mode(1);
	DS18B20_Low;
	delay_us(480);
	DS18B20_High;
	delay_us(30);
	
	//读引脚状态 1：DS18B20失败 0：DS18B20成功
	Output_Input_Mode(0);
	data = GPIO_ReadInputDataBit(DS18B20_PROT,DS18B20);//读取输入状态：60~240us
	delay_us(200);// 480+30+240=750  960-750=210  取200us即可
	
	return data;
}
//向DS18B20写数据
//写：输出模式 1
void DS18B20_Write_Byte(u8 data)
{
	u8 i;
	for(i=0;i<8;i++)
	{	
		Output_Input_Mode(1);
		DS18B20_Low;
		delay_us(2);
		
		(data&0x01) ? DS18B20_High : DS18B20_Low;//DS18B20 低位先出，故&0x01
		delay_us(45);
		DS18B20_High;//拉高总线

		data>>=1;//数据右移八次 即完成写8bit数据
	}
}
//读DS18B20数据
//读：输入模式 0
u8 DS18B20_Read_Byte(void){

	u8 data = 0;
	u8 i;
	for(i=0;i<8;i++)
	{	
		data >>= 1;
		Output_Input_Mode(1);
		DS18B20_Low;
		delay_us(2);
		DS18B20_High;//拉高总线
		
		Output_Input_Mode(0);
		if(GPIO_ReadInputDataBit(DS18B20_PROT,DS18B20) == SET){
			
			data |= 0x80;//从高位开始
		}
			delay_us(45);
	}
	return data;
}
//读取ROM
void DS18B20_Read_Rom(void){

	u8 rom[8];
	u8 i;
	DS18B20_Start_Signal();//启动信号
	DS18B20_Write_Byte(0x33);//读ROM
	
	for(i=0;i<8;i++)
	{
		rom[i] = DS18B20_Read_Byte();//读取一个字节
		printf("%#.2x,",rom[i]);//%#x:打印的十六进制结果前面加上0X
	}
	printf("\r\n");
}
//匹配ROM
void DS18B20_Match_Rom(u8 *rom)
{
	u8 i;
	DS18B20_Start_Signal();//启动信号
	DS18B20_Write_Byte(0x55); //匹配ROM
	
	for(i=0;i<8;i++)
	{	
		DS18B20_Write_Byte(*rom++);//写字节
	}
}
void DS18B20_Read_Temperature(u8 *rom,u16 *data){
	
	u8 LSB = 0,MSB = 0; 
	u16 Temp = 0;
	//温度转换
	DS18B20_Match_Rom(rom);//匹配ROM
	DS18B20_Write_Byte(0X44);//温度变换
	delay_ms(750);
	//12位精度 750ms  数码管本身有延时，故这个延时可以去掉
	DS18B20_Match_Rom(rom);
	DS18B20_Write_Byte(0XBE);//读暂存存储器
	
	LSB =  DS18B20_Read_Byte();
	MSB =  DS18B20_Read_Byte();
	
	Temp = (MSB<<8) | LSB;//数据合并为16位
	
	if((Temp&0XF800) == 0XF800){ //负温度；s=1	正温度： s=0
	
		*data =(((~Temp+0X01)* -0.0625)+0.5)*10.0;
	}
	else{
		
		*data =((Temp*0.0625)+0.5)*10.0;
	}
}
