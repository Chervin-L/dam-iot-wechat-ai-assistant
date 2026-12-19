////单片机头文件
//#include "stm32f0xx.h"
//单片机头文件
#include "stm32f10x.h"

//网络设备
#include "esp8266.h"

//协议文件
#include "onenet.h"
#include "MqttKit.h"

//硬件驱动
#include "usart.h"
#include "led.h"
#include "relay.h"
//C库
#include <string.h>
#include <stdio.h>
#include <led.h>
#include "dht11.h"
#include "cJSON.h"

#define PROID		"DLyCtua5m2" //产品ID

#define AUTH_INFO	 "YOUR_ONENET_AUTH_INFO"//鉴权信息

#define DEVID		"esp8266-01siot"//设备ID

extern unsigned char esp8266_buf[256];
//extern uint8_t SendString[2];
//uint8_t Receive[5] = {10,11,12};
//extern  float x;
//extern float NTCTemp;

extern u8 tempValue;
extern u8 humidity;
extern float tem1,tem2,tem3,tem4,tem5,tem6,ppm,liang;
extern float water_acculat,water_instant;
extern char *gateswitch;
extern u8 gateswitch2;

//uint8_t Led_Status = 1;
//==========================================================
//	函数名称：	OneNet_DevLink
//
//	函数功能：	与onenet创建连接
//
//	入口参数：	无
//
//	返回参数：	1-成功	0-失败
//
//	说明：		与onenet平台建立连接
//==========================================================
_Bool OneNet_DevLink(void)
{
	
	MQTT_PACKET_STRUCTURE mqttPacket = {NULL, 0, 0, 0};					//协议包

	unsigned char *dataPtr;
	
	_Bool status = 1;
	
	UsartPrintf(USART_DEBUG,"OneNet_DevLink\r\nPROID: %s,	AUIF: %s,	DEVID:%s\r\n", PROID, AUTH_INFO, DEVID);
	
	if(MQTT_PacketConnect(PROID, AUTH_INFO, DEVID, 256, 1, MQTT_QOS_LEVEL0, NULL, NULL, 0, &mqttPacket) == 0)
	{
		ESP8266_SendData(mqttPacket._data, mqttPacket._len);			//上传平台
		dataPtr = ESP8266_GetIPD(250);									//等待平台响应
		if(dataPtr != NULL)
		{
			if(MQTT_UnPacketRecv(dataPtr) == MQTT_PKT_CONNACK)
			{
				switch(MQTT_UnPacketConnectAck(dataPtr))
				{
					case 0:UsartPrintf(USART_DEBUG,"Tips:	连接成功\r\n");status = 0;break;
					
					case 1:UsartPrintf(USART_DEBUG,"WARN:	连接失败：协议错误\r\n");break;
					case 2:UsartPrintf(USART_DEBUG,"WARN:	连接失败：非法的clientid\r\n");break;
					case 3:UsartPrintf(USART_DEBUG,"WARN:	连接失败：服务器失败\r\n");break;
					case 4:UsartPrintf(USART_DEBUG,"WARN:	连接失败：用户名或密码错误\r\n");break;
					case 5:UsartPrintf(USART_DEBUG,"WARN:	连接失败：非法链接(比如token非法)\r\n");break;
					
					default:UsartPrintf(USART_DEBUG,"ERR:	连接失败：未知错误\r\n");break;
				}
			}
		}
		
		MQTT_DeleteBuffer(&mqttPacket);								//删包
	}
	else
		UsartPrintf(USART_DEBUG,"WARN:	MQTT_PacketConnect Failed\r\n");
	
	return status;
	
}


unsigned char OneNet_FillBuf(char *buf)
{
	char text[512];
	memset(text, 0, sizeof(text));
	//数据格式：   {"id":"123","version":"1.0","params":{"humi":{"value":%d},"temp":{"value":%d}}}
	strcpy(buf, "{\"id\":\"123\",\"version\":\"1.0\",\"params\":{");   
//		MOM=MOM+1;
	memset(text, 0, sizeof(text));
	sprintf(text,"\"humidity\":{\"value\":%d},", humidity);
	strcat(buf, text);
	
	memset(text, 0, sizeof(text));
	sprintf(text,"\"tempValue\":{\"value\":%d},", tempValue);
	strcat(buf, text);
	
	memset(text, 0, sizeof(text));
	sprintf(text,"\"ppm\":{\"value\":%.2f},", ppm);
	strcat(buf, text);
	
	memset(text, 0, sizeof(text));
	sprintf(text,"\"liang\":{\"value\":%.2f},", liang);
	strcat(buf, text);
	
	memset(text, 0, sizeof(text));
	sprintf(text,"\"tem1\":{\"value\":%.2f},", tem1);
	strcat(buf, text);
	
	memset(text, 0, sizeof(text));
	sprintf(text,"\"tem2\":{\"value\":%.2f},", tem2);
	strcat(buf, text);
	
	memset(text, 0, sizeof(text));
	sprintf(text,"\"tem3\":{\"value\":%.2f},", tem3);
	strcat(buf, text);
	
	memset(text, 0, sizeof(text));
	sprintf(text,"\"tem4\":{\"value\":%.2f},", tem4);
	strcat(buf, text);
	
	memset(text, 0, sizeof(text));
	sprintf(text,"\"tem5\":{\"value\":%.2f},", tem5);
	strcat(buf, text);
	
	memset(text, 0, sizeof(text));
	sprintf(text,"\"tem6\":{\"value\":%.2f},", tem6);
	strcat(buf, text);
	
	memset(text, 0, sizeof(text));
	sprintf(text,"\"water_acculat\":{\"value\":%.2f},", water_acculat);
	strcat(buf, text);
	
	memset(text, 0, sizeof(text));
	sprintf(text,"\"water_instant\":{\"value\":%.2f},", water_instant);
	strcat(buf, text);
	
	memset(text, 0, sizeof(text));
	sprintf(text,"\"gateswitch\":{\"value\":%s},", gateswitch);
	strcat(buf, text);
//	memset(text, 0, sizeof(text));
//	sprintf(text,"\"gateswitch\":{\"value\":%d}", gateswitch2);//数值型
//	strcat(buf, text);
	
	memset(text, 0, sizeof(text));
	sprintf(text,"\"gateswitch2\":{\"value\":\"%s\"}", gateswitch2?"ON":"OFF");//string型
	strcat(buf, text);
	
	strcat(buf, "}}");
	return strlen(buf);
}

//==========================================================
//	函数名称：	OneNet_SendData
//
//	函数功能：	上传数据到平台
//
//	入口参数：	type：发送数据的格式
//
//	返回参数：	无
//
//	说明：		
//==========================================================
void OneNet_SendData(void)
{
	
	MQTT_PACKET_STRUCTURE mqttPacket = {NULL, 0, 0, 0};												//协议包
	
	char buf[256];
	
	short body_len = 0, i = 0;
	
//	printf("Tips:	OneNet_SendData-MQTT\r\n");
	
	memset(buf, 0, sizeof(buf));
	
	body_len = OneNet_FillBuf(buf);																	//获取当前需要发送的数据流的总长度
	
	if(body_len)
	{
		if(MQTT_PacketSaveData(DEVID, body_len, NULL, 5, &mqttPacket) == 0)							//封包
		{                                                                                                         
			for(; i < body_len; i++)
				mqttPacket._data[mqttPacket._len++] = buf[i];
			
			ESP8266_SendData(mqttPacket._data, mqttPacket._len);									//上传数据到平台
//			printf("Send %d Bytes\r\n", mqttPacket._len);
			
			MQTT_DeleteBuffer(&mqttPacket);															//删包
		}
		else
			UsartPrintf(USART_DEBUG,"WARN:	EDP_NewBuffer Failed\r\n");
	}

}


//==========================================================
//	函数名称：	OneNET_Publish
//
//	函数功能：	发布消息
//
//	入口参数：	topic：发布的主题
//				msg：消息内容
//
//	返回参数：	无
//
//	说明：		
//==========================================================
void OneNET_Publish(const char *topic, const char *msg)
{

	MQTT_PACKET_STRUCTURE mqtt_packet = {NULL, 0, 0, 0};						//协议包
	
	UsartPrintf(USART_DEBUG, "Publish Topic: %s, Msg: %s\r\n", topic, msg);
	
	if(MQTT_PacketPublish(MQTT_PUBLISH_ID, topic, msg, strlen(msg), MQTT_QOS_LEVEL0, 0, 1, &mqtt_packet) == 0)
	{
		ESP8266_SendData(mqtt_packet._data, mqtt_packet._len);					//向平台发送订阅请求
		
		MQTT_DeleteBuffer(&mqtt_packet);										//删包
	}

}


//==========================================================
//	函数名称：	OneNET_Subscribe
//
//	函数功能：	订阅
//
//	入口参数：	无
//
//	返回参数：	无
//
//	说明：		
//==========================================================
void OneNET_Subscribe(void)
{
	
	MQTT_PACKET_STRUCTURE mqtt_packet = {NULL, 0, 0, 0};						//协议包
	
	char topic_buf[56];
	const char *topic = topic_buf;
	
	snprintf(topic_buf, sizeof(topic_buf), "$sys/%s/%s/thing/property/set", PROID, DEVID);
	
	UsartPrintf(USART_DEBUG, "Subscribe Topic: %s\r\n", topic_buf);
	
	if(MQTT_PacketSubscribe(MQTT_SUBSCRIBE_ID, MQTT_QOS_LEVEL0, &topic, 1, &mqtt_packet) == 0)
	{
		ESP8266_SendData(mqtt_packet._data, mqtt_packet._len);					//向平台发送订阅请求
		
		MQTT_DeleteBuffer(&mqtt_packet);										//删包
	}

}


//==========================================================
//	函数名称：	OneNet_RevPro
//
//	函数功能：	平台返回数据检测
//
//	入口参数：	dataPtr：平台返回的数据
//
//	返回参数：	无
//
//	说明：		
//==========================================================
void OneNet_RevPro(unsigned char *cmd)
{
	
	char *req_payload = NULL;
	char *cmdid_topic = NULL;
	
	unsigned short topic_len = 0;
	unsigned short req_len = 0;
	unsigned char qos = 0;
	static unsigned short pkt_id = 0;
	
	unsigned char type = 0;
	
	short result = 0;
	cJSON *raw_json,*params_json,*gateswitch_json; //定义三个指针变量
	type = MQTT_UnPacketRecv(cmd);		//解包
	switch(type)
	{
		case MQTT_PKT_PUBLISH:																//接收的Publish消息
		
			result = MQTT_UnPacketPublish(cmd, &cmdid_topic, &topic_len, &req_payload, &req_len, &qos, &pkt_id);
			if(result == 0)
			{	
//				printf( "topic: %s, topic_len: %d, payload: %s, payload_len: %d\r\n",
//																	cmdid_topic, topic_len, req_payload, req_len);
				
				raw_json = cJSON_Parse(req_payload);
				params_json = cJSON_GetObjectItem(raw_json,"params"); 
				gateswitch_json = cJSON_GetObjectItem(params_json,"gateswitch");
				if(gateswitch_json != NULL)
				{
					UsartPrintf(USART_DEBUG,"data:%d\r\n",gateswitch_json->type);
					if(gateswitch_json->type == cJSON_String)	//string 4	/* cJSON Types: */
					{
						if(strcmp(gateswitch_json->valuestring,"RELAYON") == 0)
							RELAY_ON;
						if(strcmp(gateswitch_json->valuestring,"RELAYOFF") == 0)
							RELAY_OFF;
					}
				}
				cJSON_Delete(raw_json);
			}
		case MQTT_PKT_PUBACK:														//发送Publish消息，平台回复的Ack
		
			if(MQTT_UnPacketPublishAck(cmd) == 0)
				UsartPrintf(USART_DEBUG, "Tips:	MQTT Publish Send OK\r\n");
			
		break;
		
		case MQTT_PKT_SUBACK:																//发送Subscribe消息的Ack
		
			if(MQTT_UnPacketSubscribe(cmd) == 0)
				UsartPrintf(USART_DEBUG, "Tips:	MQTT Subscribe OK\r\n");
			else
				UsartPrintf(USART_DEBUG, "Tips:	MQTT Subscribe Err\r\n");
		
		break;
		
		default:
			result = -1;
		break;
	}
	
	ESP8266_Clear();									//清空缓存
	
	if(result == -1)
		return;
	
	if(type == MQTT_PKT_CMD || type == MQTT_PKT_PUBLISH)
	{
		MQTT_FreeBuffer(cmdid_topic);
		MQTT_FreeBuffer(req_payload);
	}

}
