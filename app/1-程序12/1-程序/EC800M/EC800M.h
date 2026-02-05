#ifndef __M5311_H
#define __M5311_H	
#include "usart.h"
#include <stm32f10x.h>
#include "delay.h"


void Clear_Buffer(void);//清空缓存	
void EC800M_Init(void);
void generateTopics(const char* PRO);
void EC800M_RECData(void);
void Clear_Buffer(void);
void  MQTT_Init(void);
u8 Mqttaliyun_Savedata_int(u8 *t_payload, char *attr, u16 value);
u8 Mqttaliyun_Savedata_float(u8 *t_payload, char *attr, float value);
u8 Mqttaliyun_Savedata_string(u8 *t_payload, char *attr, char *value);
void mqtt_init_aly(void);
void CParsejson(void *data);
void Mqttaliyun_SaveREADdata(void);
#define tcp_mqtt_addr "k23im0bmZoC.iot-as-mqtt.cn-shanghai.aliyuncs.com"
#define mqttHostUrl "iot-06z00iklyoyl2y2.mqtt.iothub.aliyuncs.com"
////阿里云的三元素,在设备里面都可以查询到//////////////////////
// 定义 ProductKey 和 DeviceName
//#define ProductKey "k23im0bmZoC"
//#define DeviceName "text1"
//#define DeviceSecret "4ee86bfe8f1bdbf18bee9c3666974a04"
//#define clientid "clientExample_text1"

//-----------------------------------------------------------------//
////////-------------------------------------------------------------------------------------//
#define ProductKey     "k23im0bmZoC"             //产品KEY

extern char PubTopic[80];
extern char OTA_VERSION_PubTopic[80];
extern char OTA_PROCESS_PubTopic[80];
extern char OTA_GETINFO_PubTopic[80];
extern char OTA_Download_PubTopic[80];
extern char SubTopic[80];
extern char OTA_Upgrade_SubTopic[80];
extern char OTA_Get_SubTopic[80];
extern char OTA_Download_SubTopic[80];


////-------------------------------------------------------------------------------------//

#endif




