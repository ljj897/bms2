#include "EC800M.h"
#include "string.h"
#include "usart3.h"
#include "protocol.h"
#include "aly_hmac.h"
#include <stdlib.h>
#include <string.h>
#include "getparamform4G.h"
#include "usart3.h"
#include <string.h>
#include "delay.h"
#include <stdlib.h>
#include "rs485.h"
#include "Get_GNSS.h"
#include "protocol.h"
#include "W25Q64.h"
#include "addr.h"
#include "OTA.h"
#include "mqtt.h"
#include "BMS_OTA.h"
u8 connect_flag=0;
char *strx, *extstrx;
extern int device_flag;
extern int port_num;
extern u8 USART3_RX_BUF[USART3_REC_LEN];     //接收缓冲,最大USART_REC_LEN个字节.
extern u16 USART3_RX_STA;
char PubTopic[80];
char OTA_VERSION_PubTopic[80];
char OTA_PROCESS_PubTopic[80];
char OTA_GETINFO_PubTopic[80];
char OTA_Download_PubTopic[80];
char SubTopic[80];
char OTA_Upgrade_SubTopic[80];
char OTA_Get_SubTopic[80];
char OTA_Download_SubTopic[80];
extern void Uart3_SendStr(char *SendBuf);

void Uart1_SendStr(const char *SendBuf) // 串口1打印数据
{
	while (*SendBuf)
	{
		while ((USART1->SR & 0X40) == 0)
			; // 等待发送完成
		USART1->DR = (u8)*SendBuf;
		SendBuf++;
	}
}


void Clear_Buffer(void) // 清空缓存
{
  u16 i;
  Uart1_SendStr((char *)USART3_RX_BUF);
  for (i = 0; i < USART3_REC_LEN; i++)
    USART3_RX_BUF[i] = 0; // 缓存
  USART3_RX_STA = 0;
}
int ssl_count;
void EC800M_Init(void)
{        
 
	ssl_count=0;
   connect_flag=0;
  Uart1_SendStr("本次测试MQTT123\r\n");
  delay_ms(300);
  Uart3_SendStr("AT\r\n");
  delay_ms(300);
  strx = strstr((const char *)USART3_RX_BUF, (const char *)"OK"); // 返回OK
  Clear_Buffer();
  int try_count = 0;
  while (strx == NULL && try_count < 50)
  {
    Clear_Buffer();
    Uart3_SendStr("AT\r\n");
    delay_ms(300);
    strx = strstr((const char *)USART3_RX_BUF, (const char *)"OK"); // 返回OK
    try_count++;
  }
  if (try_count >= 50) {       
            GPIO_SetBits(GPIOB, GPIO_Pin_9); 
            delay_ms(500);
				    GPIO_ResetBits(GPIOB, GPIO_Pin_9);  
						Restart();}   // 重启，如果尝试超过20次

  Uart3_SendStr("ATE0&W\r\n"); // 关闭回显
  delay_ms(300);
  Uart3_SendStr("AT+CIMI\r\n"); // 获取卡号，类似是否存在卡的意思，比较重要。
  delay_ms(300);
  strx = strstr((const char *)USART3_RX_BUF, (const char *)"460"); // 返460，表明识别到卡了
  Clear_Buffer();
  try_count = 0;
  while (strx == NULL && try_count < 50)
  {
    Clear_Buffer();
    Uart3_SendStr("AT+CIMI\r\n"); // 获取卡号，类似是否存在卡的意思，比较重要。
    delay_ms(500);
    strx = strstr((const char *)USART3_RX_BUF, (const char *)"460"); // 返回OK,说明卡是存在的
    try_count++;
  }
  if (try_count >= 50){       
            GPIO_SetBits(GPIOB, GPIO_Pin_9); 
            delay_ms(500);
				    GPIO_ResetBits(GPIOB, GPIO_Pin_9);  
						Restart();}  // 重启，如果尝试超过20次
  
  ///////////////////////////////////
  Uart3_SendStr("AT+CREG?\r\n"); // 查看是否注册GSM网络
  delay_ms(500);
  strx = strstr((const char *)USART3_RX_BUF, (const char *)"+CREG: 0,1");    // 返回正常
  extstrx = strstr((const char *)USART3_RX_BUF, (const char *)"+CREG: 0,5"); // 返回正常，漫游
  try_count = 0;
  while ((strx == NULL && extstrx == NULL) && try_count < 50)
  {
    Clear_Buffer();
    Uart3_SendStr("AT+CREG?\r\n"); // 查看是否注册GSM网络
    delay_ms(500);
    strx = strstr((const char *)USART3_RX_BUF, (const char *)"+CREG: 0,1");    // 返回正常
    extstrx = strstr((const char *)USART3_RX_BUF, (const char *)"+CREG: 0,5"); // 返回正常，漫游
    try_count++;
  }
  if (try_count >= 50) {       
            GPIO_SetBits(GPIOB, GPIO_Pin_9); 
            delay_ms(500);
				    GPIO_ResetBits(GPIOB, GPIO_Pin_9);  
						Restart();}  // 重启，如果尝试超过20次
  Clear_Buffer();
  
  /////////////////////////////////////
  Uart3_SendStr("AT+CGREG?\r\n"); // 查看是否注册GPRS网络
  delay_ms(500);
  strx = strstr((const char *)USART3_RX_BUF, (const char *)"+CGREG: 0,1");    // 这里重要，只有注册成功，才可以进行GPRS数据传输。
  extstrx = strstr((const char *)USART3_RX_BUF, (const char *)"+CGREG: 0,5"); // 返回正常，漫游
  try_count = 0;
  while ((strx == NULL && extstrx == NULL) && try_count < 50)
  {
    Clear_Buffer();
    Uart3_SendStr("AT+CGREG?\r\n"); // 查看是否注册GPRS网络
    delay_ms(500);
    strx = strstr((const char *)USART3_RX_BUF, (const char *)"+CGREG: 0,1");    // 这里重要，只有注册成功，才可以进行GPRS数据传输。
    extstrx = strstr((const char *)USART3_RX_BUF, (const char *)"+CGREG: 0,5"); // 返回正常，漫游
    try_count++;
  }
  if (try_count >= 50) {       
            GPIO_SetBits(GPIOB, GPIO_Pin_9); 
            delay_ms(500);
				    GPIO_ResetBits(GPIOB, GPIO_Pin_9);  
						Restart();}   // 重启，如果尝试超过20次
  Clear_Buffer();
  
  Uart3_SendStr("AT+QMTDISC=0\r\n"); // 关闭MQTT连接
  delay_ms(500);
  Clear_Buffer();
  Uart3_SendStr("AT+QICSGP=1,1,\"CMNET\",\"\",\"\",0\r\n"); // 接入APN，无用户名和密码
  delay_ms(500);
  Clear_Buffer();
  Uart3_SendStr("AT+QIACT=1\r\n"); // 激活
  delay_ms(500);
  Clear_Buffer();
  Uart3_SendStr("AT+QIACT?\r\n"); // 获取当前卡的IP地址
  delay_ms(500);
  Clear_Buffer();

  Uart3_SendStr("AT+QGPS=1\r\n"); // 对GNSS开机
  delay_ms(300);
  Uart3_SendStr("AT+QGPS?\r\n"); // 对GNSS开机
  delay_ms(300);
  Clear_Buffer();
}
extern char IMEI[32];


mqtt_t mqtt_value; 
char instanceId[30]="iot-06z00iklyoyl2y2";//替换自己的实例ID(如果没有则不需要填写)
char ProductSecret[30]="9u7QMupcVMKqXYIY";//替换自己的 ProductSecret
char Region[15]="cn-shanghai";//地区,根据自己的修改
unsigned char tcp_mqtt_buff[512];
extern char deviceSecret;
char mqtt_client_id[200]="";//client_id (使用平台参数自动组合)
char mqtt_user_name[100] = "";//用户名 (使用平台参数自动组合)
char mqtt_password[200] = "";//密码 (使用平台参数自动组合)
char mqtt_keepalive = 60;//心跳包时间
int tcp_mqtt_len=0;
void Uart3_SendDATA(u8 *SendBuf, u16 len) ;

void MQTT_Init(void)
{	 connect_flag=0;
	ssl_count=1;
	port_num =1;
	printf("SSL1");
  port_num = 3;
  printf("AT+QSSLOPEN=1,0,0,\"%s\",1883,1\r\n", tcp_mqtt_addr); 
  delay_ms(500);
  Clear_Buffer();
	port_num =1;
	printf("SSL2");
	int  Random;//随机数	
	unsigned char *str;
	int len;
	
	/*组合MQTT的 CilentId **************************************************/
	memset(tcp_mqtt_buff,0,sizeof(tcp_mqtt_buff));
	Random = rand() % 100;//0-100随机数

		sprintf((char*)tcp_mqtt_buff,"|securemode=2,authType=register,signmethod=%s,random=%d,instanceId=%s|","hmacsha1",Random,instanceId);
	memset(mqtt_client_id,0,sizeof(mqtt_client_id));
	sprintf((char*)mqtt_client_id,"%s.%s%s",ProductKey,IMEI,tcp_mqtt_buff);
	/*组合MQTT的 CilentId **************************************************/
	
	/*组合MQTT的用户名 **************************************************/
	memset(mqtt_user_name,0,sizeof(mqtt_user_name));
	sprintf((char*)mqtt_user_name,"%s&%s",IMEI,ProductKey);
	
	/*组合计算MQTT的密码**************************************************/
	memset(tcp_mqtt_buff,0,sizeof(tcp_mqtt_buff));
  memset(mqtt_password,0,sizeof(mqtt_password));
	sprintf((char*)tcp_mqtt_buff,"deviceName%sproductKey%srandom%d",IMEI,ProductKey,Random); 
	aly_hmac_sha1((char*)tcp_mqtt_buff, strlen((char*)tcp_mqtt_buff), ProductSecret,strlen(ProductSecret), (unsigned char *)mqtt_password);
	port_num=1;
	printf("\r\n----------\r\n");
	printf("instanceId:%s\r\n",instanceId);
	printf("CilentId:%s\r\n",mqtt_client_id);
	printf("MQTTUserName:%s\r\n",mqtt_user_name);
	printf("MQTTPassWord:%s\r\n",mqtt_password);
	printf("----------\r\n");
		//打包MQTT连接协议
	len = mqtt_function_connect_msg(&mqtt_value, &str, mqtt_client_id, mqtt_user_name, mqtt_password, 60, 1, NULL, NULL, 0, 0);
	

		delay_ms(500);
				delay_ms(500);
						delay_ms(500);
								delay_ms(500);
		//组合发送数据命令
		tcp_mqtt_len = sprintf((char*)tcp_mqtt_buff, "AT+QSSLSEND=%d,%d\r\n", 0, len);
		Uart3_SendDATA((u8*)tcp_mqtt_buff, tcp_mqtt_len);//发送数据命令
		delay_ms(500);
		//发送MQTT协议数据
		Uart3_SendDATA((u8*)str, len);//发送数据给服务器
		
		port_num=1;
		printf("len:%d\r\n",tcp_mqtt_len);
		port_num=1;
		printf("len:%d\r\n",len);

//while(device_flag != 1) {
//  port_num=1;
//			printf("len:%d\r\n",tcp_mqtt_len);
//		port_num=1;
//		printf("len:%d\r\n",len);
//}

  
  int try_count = 0;
  while (device_flag != 1 && try_count < 50)
  {
    delay_ms(500);
    try_count++;
  }
  if (try_count >= 50) {       
            GPIO_SetBits(GPIOB, GPIO_Pin_9); 
            delay_ms(500);
				    GPIO_ResetBits(GPIOB, GPIO_Pin_9);  
						Restart();}  // 重启，如果尝试超过20次
  Clear_Buffer();
  
  
}

void mqtt_init_aly(void)
{	 generateTopics(ProductKey);
	connect_flag=0;
	char DeviceSecret[64];
	MyFLASH_ReadVersion(DEVICE_DATA, DeviceSecret, sizeof(DeviceSecret));
	ssl_count=0;

	 port_num = 3;	
  printf("AT+QMTCFG=\"keepalive\",0,180\r\n"); 
  delay_ms(500);
  Clear_Buffer();

  printf("AT+QMTCFG=\"aliauth\",0,\"%s\",\"%s\",\"%s\"\r\n", ProductKey, IMEI, DeviceSecret);
  delay_ms(300);

  printf("AT+QMTOPEN=0,\"%s\",1883\r\n", mqttHostUrl); // 通过TCP方式去连接MQTT阿里云服务器
  delay_ms(300);
  strx = strstr((const char *)USART3_RX_BUF, (const char *)"+QMTOPEN: 0,0"); // 看下返回状态
int try_count = 0;
  while (strx == NULL && try_count < 50)
  {  		
    Clear_Buffer();
    printf("AT+QMTCFG=\"aliauth\",0,\"%s\",\"%s\",\"%s\"\r\n", ProductKey, IMEI, DeviceSecret);
    delay_ms(300);
	  		
    printf("AT+QMTOPEN=0,\"%s\",1883\r\n", mqttHostUrl); // 通过TCP方式去连接MQTT阿里云服务器
    delay_ms(300);
    strx = strstr((const char *)USART3_RX_BUF, (const char *)"+QMTOPEN: 0,0"); // 确认返回值正确
    try_count++;
  }
  if (try_count >= 50) {       
            GPIO_SetBits(GPIOB, GPIO_Pin_9); 
            delay_ms(500);
				    GPIO_ResetBits(GPIOB, GPIO_Pin_9);  
						Restart();}   // 重启，如果尝试超过20次
  Clear_Buffer();
				sprintf((char*)mqtt_user_name,"%s&%s",IMEI,ProductKey);		
  printf("AT+QMTCONN=0,\"%s\"\r\n", mqtt_user_name); // 去登录MQTT服务器
  delay_ms(300);
  strx = strstr((const char *)USART3_RX_BUF, (const char *)"+QMTCONN: 0,0,0"); // 看下返回状态
  try_count = 0;
  while (strx == NULL && try_count < 50)
  {  
    Clear_Buffer();
    printf("AT+QMTCONN=0,\"%s\"\r\n", mqtt_user_name); // 去登录MQTT服务器
    delay_ms(300);
    strx = strstr((const char *)USART3_RX_BUF, (const char *)"+QMTCONN: 0,0,0"); // 看下返回状态
    try_count++;
  }
  if (try_count >= 50) {       
            GPIO_SetBits(GPIOB, GPIO_Pin_9); 
            delay_ms(500);
				    GPIO_ResetBits(GPIOB, GPIO_Pin_9);  
						Restart();}   // 重启，如果尝试超过20次
  Clear_Buffer();

  printf("AT+QMTSUB=0,1,\"%s\",0\r\n", SubTopic); // 订阅个主题
  delay_ms(500);
  Clear_Buffer();

  printf("AT+QMTSUB=0,1,\"%s\",0\r\n", OTA_Upgrade_SubTopic); // 订阅个主题
  delay_ms(500);
  Clear_Buffer();

  printf("AT+QMTSUB=0,1,\"%s\",0\r\n", OTA_Get_SubTopic); // 订阅个主题
  delay_ms(500);
  Clear_Buffer();

  printf("AT+QMTSUB=0,1,\"%s\",0\r\n", OTA_Download_SubTopic); // 订阅个主题
  delay_ms(500);
  Clear_Buffer();

  connect_flag = 1;}

  


// ???? Topic ???
void generateTopics(const char* PRO) {

    snprintf(PubTopic, sizeof(PubTopic), "/sys/%s/%s/thing/event/property/post", ProductKey, IMEI);
    snprintf(OTA_VERSION_PubTopic, sizeof(OTA_VERSION_PubTopic), "/ota/device/inform/%s/%s", ProductKey, IMEI);
    snprintf(OTA_PROCESS_PubTopic, sizeof(OTA_PROCESS_PubTopic), "/ota/device/progress/%s/%s", ProductKey, IMEI);
    snprintf(OTA_GETINFO_PubTopic, sizeof(OTA_GETINFO_PubTopic), "/sys/%s/%s/thing/ota/firmware/get", ProductKey, IMEI);
    snprintf(OTA_Download_PubTopic, sizeof(OTA_Download_PubTopic), "/sys/%s/%s/thing/file/download", ProductKey, IMEI);
    
    snprintf(SubTopic, sizeof(SubTopic), "/sys/%s/%s/thing/service/property/set", ProductKey, IMEI);
    snprintf(OTA_Upgrade_SubTopic, sizeof(OTA_Upgrade_SubTopic), "/ota/device/upgrade/%s/%s", ProductKey, IMEI);
    snprintf(OTA_Get_SubTopic, sizeof(OTA_Get_SubTopic), "/sys/%s/%s/thing/ota/firmware/get_reply", ProductKey, IMEI);
    snprintf(OTA_Download_SubTopic, sizeof(OTA_Download_SubTopic), "/sys/%s/%s/thing/file/download_reply", ProductKey, IMEI);

}
