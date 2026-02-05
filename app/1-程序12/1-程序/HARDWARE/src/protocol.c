#include "protocol.h"
#include "rs485.h"
#include <stdio.h>
#include "delay.h"
#include <stdio.h>
#include <string.h>
#include "EC800M.h"
#include "usart3.h"
#include "addr.h"
#include "MyFLASH.h"
#define DEBUG

extern int port_num;
extern char ICCID[32];
extern char IMEI[32];
extern char GPS[64];
extern char Time[20];
extern int alarm;
extern uint8_t data_mode;
/************************************************************************************************************/

float totalVoltage;//总电压
float current ;//电流
float remainingCapacity;//剩余容量
float nominalCapacity;//标称容量
int cycleCount;//循环次数
int year;//生产日期
int day; //
int month;//
int rsoc;//剩余容量百分比
int cellCount;//电池串数
int ntcCount;//NTC个数
int MOSChargestatus;//MOS放电状态
int MOSDischargestatus;//MOS充电状态
int currentLimitingMOSstatus;//限流 MOS 状态
int heatedMOSstate;//加热 MOS 状态
int fanMOSstatus;//风扇 MOS 状态
int cellOvervoltage;        // bit0: 单体过压保护
int cellUndervoltage;       // bit1: 单体欠压保护
int groupOvervoltage;       // bit2: 整组过压保护
int groupUndervoltage;      // bit3: 整组欠压保护
int chargeOvertemp;         // bit4: 充电过温保护
int chargeLowtemp;          // bit5: 充电低温保护
int dischargeOvertemp;      // bit6: 放电过温保护
int dischargeLowtemp;       // bit7: 放电低温保护
int chargeOvercurrent;      // bit8: 充电过流保护
int dischargeOvercurrent;   // bit9: 放电过流保护
int shortCircuit;           // bit10: 短路保护
int icError;                // bit11: 前端检测IC错误
int mosLock;                // bit12: 软件锁定MOS
int dischargeMOSfault;			// bit13: 放电 MOS 故障
int chargingMOSfault;			  // bit14: 充电 MOS 故障
int heatingFailure; 				// bit15: 加热故障
int clockFault; 						// bit16: 时钟故障
int strongStartTiming;//强启计时
float externalVoltage;//外部电压
int heatingFunctionStatus;//加热功能状态
int strongStartEnergyState;//强启功能状态
int capacityReservationStatus;//容量预留功能状态
int batteryFeedStatus;//电池馈电状态
int heatingResult;
float NTC1Temperature;
float NTC2Temperature;
float NTC3Temperature;
float NTC4Temperature;
float NTC5Temperature;
float NTC6Temperature;
float NTC7Temperature;
float NTC8Temperature;
float NTC9Temperature;
float SoftwareVersion;//软件版本
char Data[30];
char NTC[100];
int workMode;

void parseBasicInfoStatus(const char *data)
{
    // 总电压，单位10mV
			totalVoltage = (data[0] << 8) | data[1];
		totalVoltage=totalVoltage*10/1000.00;
    // 电流，单位10mA
int raw = (data[2] << 8) | data[3];  // 组合成16位无符号整数

// 如果最高位为1，表示负数，进行补码处理
if (raw & 0x8000) {  
    raw -= 65536;  // 将无符号值转换为负数
}
current = (float)raw / 10.00;  // 转换为 float 类型并计算电流值
    // 剩余容量，单位10mAh
     remainingCapacity = (data[4] << 8) | data[5];
		remainingCapacity = remainingCapacity/10.00;
    // 标称容量，单位10mAh
     nominalCapacity = (data[6] << 8) | data[7];
		nominalCapacity = nominalCapacity/10.00;
    // 循环次数
     cycleCount = (data[8] << 8) | data[9];
    // 生产日期
    int productionDate = (data[10] << 8) | data[11];
		day = productionDate & 0x1F; // 0x1F = 0001 1111
    month = (productionDate >> 5) & 0x0F; // 0x0F = 0000 1111
    year = 2000 + (productionDate >> 9); // 取出年份部分
    sprintf(Data,"%04d-%02d-%02d",year,month,day);

		// 均衡状态，低位串
    int balanceStatusLow = (data[12] << 8) | data[13];
    // 均衡状态，高位串
    int balanceStatusHigh = (data[14] << 8) | data[15];
    // 保护状态
    int protectionStatus = (data[16] << 16) | (data[17] << 8) | data[18];
    cellOvervoltage        = (protectionStatus >> 0)  & 0x01; // bit0: 单体过压保护
    cellUndervoltage       = (protectionStatus >> 1)  & 0x01; // bit1: 单体欠压保护
    groupOvervoltage       = (protectionStatus >> 2)  & 0x01; // bit2: 整组过压保护
    groupUndervoltage      = (protectionStatus >> 3)  & 0x01; // bit3: 整组欠压保护
    chargeOvertemp         = (protectionStatus >> 4)  & 0x01; // bit4: 充电过温保护
    chargeLowtemp          = (protectionStatus >> 5)  & 0x01; // bit5: 充电低温保护
    dischargeOvertemp      = (protectionStatus >> 6)  & 0x01; // bit6: 放电过温保护
    dischargeLowtemp       = (protectionStatus >> 7)  & 0x01; // bit7: 放电低温保护
    chargeOvercurrent      = (protectionStatus >> 8)  & 0x01; // bit8: 充电过流保护
    dischargeOvercurrent   = (protectionStatus >> 9)  & 0x01; // bit9: 放电过流保护
    shortCircuit           = (protectionStatus >> 10) & 0x01; // bit10: 短路保护
    icError                = (protectionStatus >> 11) & 0x01; // bit11: 前端检测IC错误
    mosLock						     = (protectionStatus >> 12) & 0x01; // bit12: MOS过温保护
		dischargeMOSfault      = (protectionStatus >> 13) & 0x01; // bit13: 放电 MOS 故障
		chargingMOSfault			 = (protectionStatus >> 14) & 0x01; // bit14: 充电 MOS 故障
		heatingFailure         = (protectionStatus >> 15) & 0x01; // bit15: 加热故障
		clockFault             = (protectionStatus >> 16) & 0x01; // bit16: 时钟故障
		
		// 软件版本
    int softwareVersion = data[19];
		// 提取高4位（主版本号）
    uint8_t major_version = softwareVersion >> 4;
    // 提取低4位（次版本号）
    uint8_t minor_version = softwareVersion & 0xF;
		// 将主版本号和次版本号组合为浮点数
    SoftwareVersion = major_version + (minor_version / 10.0f);
    
		// RSOC，剩余容量百分比
     rsoc = data[20];
    // FET控制状态
    int fetStatus = data[21];
     MOSChargestatus    = (fetStatus >> 0) & 0x01;   // 提取 MOS放电状态
     MOSDischargestatus = (fetStatus >> 1) & 0x01; // 提取 MOS充电状态
		 currentLimitingMOSstatus = (fetStatus >> 2) & 0x01; // 提取 限流 MOS 状态
		 heatedMOSstate = (fetStatus >> 3) & 0x01; // 提取 加热 MOS 状态
		 fanMOSstatus = (fetStatus >> 4) & 0x01; // 提取 风扇 MOS 状态

		// 电池串数
     cellCount = data[22];
    // NTC个数
     ntcCount = data[23];

    port_num = 1;
    // 解析每个NTC温度
		float temp[32]={0};
    for (int i = 0; i < ntcCount; i++)
    {
        int ntcTemp = (data[24 + 2 * i] << 8) | data[25 + 2 * i]; // 读取2个字节的NTC温度
        temp[i] = (ntcTemp - 2731) / 10.0;                     // 转换为实际温度

    }

 snprintf(NTC, sizeof(NTC), "%d,%.1f,%.1f,%.1f,%.1f,%.1f,%.1f,%.1f,%.1f,%.1f",
             ntcCount,temp[0], temp[1], temp[2], temp[3], temp[4], temp[5], temp[6], temp[7], temp[8]);
//port_num=1;
//printf("温度%s",NTC);
    //外部电压
		externalVoltage = (data[24+2*ntcCount] << 8) | data[24+2*ntcCount+1];
		externalVoltage=externalVoltage*10/1000.00;
    // 强启记时
     strongStartTiming = (data[24+2*ntcCount+2] << 8) | data[24+2*ntcCount+3];
		strongStartTiming = strongStartTiming;
		//其他功能状态
			int otherStatus = data[24+2*ntcCount+4];
     strongStartEnergyState    = (otherStatus >> 0) & 0x01;   // 强启功能状态
     heatingFunctionStatus = (otherStatus >> 1) & 0x01; // 加热功能状态
workMode = (otherStatus >> 2) & 0x07;  // 0:正常 1:slow 2:容量预留 3:关机 4:
}

int readBasicInfoStatus(void)
{
    uint8_t address = 0x5A;
    uint8_t cmd = CMD_READ_BASIC_INFO_STATUS;
    uint8_t data[1] = {0}; // 握手没有数据
    int max_retries = 3;  // 最大重试次数
    int retries = 0;
    int ret = -1;

    while (retries < max_retries)
    {retries++;
        // 发送请求
        Send_Frame(address, cmd, data, 0);

        // 延时等待响应
        delay_ms(1500);

        // 接收响应
        uint8_t response_cmd;
        uint8_t response_status;
        uint8_t response_data[256];
        uint8_t response_len;
        ret = Receive_Frame(&response_cmd, &response_status, response_data, &response_len);
        
        port_num = 1;
        printf("ret=%d\r\n", ret);

        // 如果接收成功，解析响应并退出循环
        if (ret == 0)
        {
#ifdef DEBUG
            // 打印调试信息
            // printf("Received response: cmd=%d, len=%d\r\n", response_cmd, response_len);
            // printf("raw data:");
            // for (uint8_t i = 0; i < response_len; i++)
            // {
            //     printf("%02X ", response_data[i]);
            // }
            // printf("\r\n");
#endif
            parseBasicInfoStatus((const char *)&response_data);
            break;  // 成功接收数据，跳出重试循环
        }

    }

    return ret;
}

/************************************************************************************************************/
float cellVoltage[32]={0};
float cellVoltage1;
float cellVoltage2;
float cellVoltage3;
float cellVoltage4;
float cellVoltage5;
float cellVoltage6;
float cellVoltage7;
float cellVoltage8;
static void parseCellVoltages(const char *data, int dataLength)
{
    int cellCount = dataLength / 2;  // 每个电池电压占2字节，计算出电池串数
    port_num = 1;
    for (int i = 0; i < cellCount; i++) {
         cellVoltage[i] = (data[2*i] << 8) | data[2*i+1];  // 每个电池电压占用2字节，高位在前
      
    }
		cellVoltage1=cellVoltage[0]/1000.000;
		cellVoltage2=cellVoltage[1]/1000.000;
		cellVoltage3=cellVoltage[2]/1000.000;
		cellVoltage4=cellVoltage[3]/1000.000;
		cellVoltage5=cellVoltage[4]/1000.000;
		cellVoltage6=cellVoltage[5]/1000.000;
		cellVoltage7=cellVoltage[6]/1000.000;
		cellVoltage8=cellVoltage[7]/1000.000;
}

int readCellVoltages(void)
{
    uint8_t address = 0x5A;
    uint8_t cmd = CMD_READ_CELL_VOLTAGE;
    uint8_t data[1] = {0}; // 数据段为空
    int max_retries = 3;  // 最大重试次数
    int retries = 0;
    int ret = -1;

    while (retries < max_retries)
    {retries++;
        // 发送请求
        Send_Frame(address, cmd, data, 0);

        // 延时等待响应
        delay_ms(1500);

        // 接收响应
        uint8_t response_cmd;
        uint8_t response_status;
        uint8_t response_data[256];
        uint8_t response_len;
        ret = Receive_Frame(&response_cmd, &response_status, response_data, &response_len);
        
        port_num = 1;
        printf("ret=%d\r\n", ret);

        // 如果接收成功，解析响应并退出循环
        if (ret == 0)
        {
#ifdef DEBUG
            // 打印调试信息
            // printf("Received response: cmd=%d, len=%d\r\n", response_cmd, response_len);
            // printf("raw data:");
            // for (uint8_t i = 0; i < response_len; i++)
            // {
            //     printf("%02X ", response_data[i]);
            // }
            // printf("\r\n");
#endif
            parseCellVoltages((const char *)&response_data, response_len);
            break;  // 成功接收数据，跳出重试循环
        }
        
    }

    return ret;
}

/************************************************************************************************************/
char BMShardwareVersion[30];
char BMSsoftwareVersion[100];
void printHardwareVersion(const char *data,int nameLength)
{

    for (int i = 0; i < nameLength; i++) {
        BMShardwareVersion[i] = data[i];
    }
    BMShardwareVersion[nameLength] = '\0';
}

int getHardwareVersion(void)
{
    uint8_t address = 0x5A;
    uint8_t cmd = CMD_GET_HW_VERSION;
    uint8_t data[1] = {0}; // 数据段为空
    int max_retries = 3;  // 最大重试次数
    int retries = 0;
    int ret = -1;

    while (retries < max_retries)
    {retries++;
        // 发送请求
        Send_Frame(address, cmd, data, 0);

        // 延时等待响应
        delay_ms(1500);

        // 接收响应
        uint8_t response_cmd;
        uint8_t response_status;
        uint8_t response_data[256];
        uint8_t response_len;
        ret = Receive_Frame(&response_cmd, &response_status, response_data, &response_len);
        
        port_num = 1;
        printf("ret=%d\r\n", ret);

        // 如果接收成功，解析响应并退出循环
        if (ret == 0)
        {
#ifdef DEBUG
            // 打印调试信息
            // printf("Received response: cmd=%d, len=%d\r\n", response_cmd, response_len);
            // printf("raw data:");
            // for (uint8_t i = 0; i < response_len; i++)
            // {
            //     printf("%02X ", response_data[i]);
            // }
            // printf("\r\n");
#endif
            printHardwareVersion((const char *)&response_data, response_len);
            break;  // 成功接收数据，跳出重试循环
        }
        
    }

    return ret;
}


/************************************************************************************************************/
void printSoftwareVersion(const unsigned char *data, int nameLength) {
    int versionIndex = 0; // 版本号字符串的当前索引


    for (int i = 1; i < nameLength; i++) {
        int value = data[i]; // 直接获取每个字节的值

        // 将十进制数格式化为字符串并添加到版本号中
        if (i > 1) {
            BMSsoftwareVersion[versionIndex++] = '.'; // 添加点分隔符
        }
        versionIndex += sprintf(&BMSsoftwareVersion[versionIndex], "%d", value);
    }
    BMSsoftwareVersion[versionIndex] = '\0'; // 添加字符串结束符
}

int getSoftwareVersion(void)
{
    uint8_t address = 0x5A;
    uint8_t cmd = CMD_GET_SW_VERSION;
    uint8_t data[1] = {0}; // 数据段为空
    int max_retries = 3;  // 最大重试次数
    int retries = 0;
    int ret = -1;

    while (retries < max_retries)
    {retries++;
        // 发送请求
        Send_Frame(address, cmd, data, 0);

        // 延时等待响应
        delay_ms(1500);

        // 接收响应
        uint8_t response_cmd;
        uint8_t response_status;
        uint8_t response_data[100];
        uint8_t response_len;
        ret = Receive_Frame(&response_cmd, &response_status, response_data, &response_len);
        
        port_num = 1;
        printf("ret=%d\r\n", ret);

        // 如果接收成功，解析响应并退出循环
        if (ret == 0)
        {
#ifdef DEBUG
            // 打印调试信息
            // printf("Received response: cmd=%d, len=%d\r\n", response_cmd, response_len);
            // printf("raw data:");
            // for (uint8_t i = 0; i < response_len; i++)
            // {
            //     printf("%02X ", response_data[i]);
            // }
            // printf("\r\n");
#endif
            printSoftwareVersion((const unsigned char *)&response_data, response_len);
            break;  // 成功接收数据，跳出重试循环
        }
      
    }

    return ret;
}


/************************************************************************************************************/
void command(void);
void Uart3_SendDATA(u8 *SendBuf, u16 len);



int OTAresult=3;
int mode_data=0;
extern int mode_value;
void send_to_Aliyun11(void)
{

    char send_data[512];
    sprintf(send_data,
            "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{"
            "\"t\":%d,"
						"\"T\":\"%s\","
            "\"IMEI\":\"%s\","
            "\"OTAresult\":%d,"
            "},\"method\":\"thing.event.property.post\"}", 
          11,Time,IMEI,OTAresult);

    port_num = 3;
    char datastr[10];
    sprintf(datastr, "%d", strlen(send_data));
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", PubTopic, datastr); // 发布消息
    delay_ms(100);
     Uart3_SendDATA((u8 *)send_data, strlen(send_data));// 发送完整的数据包
delay_ms(500);


}
char *ostrx ;
extern u8 USART3_RX_BUF[USART3_REC_LEN];     //接收缓冲,最大USART_REC_LEN个字节.
extern u16 USART3_RX_STA;
extern int connect_flag;
void send_to_Aliyun1(void)
{
    char send_data[4000];
    
    // Construct a large JSON object
    sprintf(send_data,
            "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{"
            "\"t\":%d,"
            "\"T\":\"%s\","
            "\"GPS\":\"%s\","
            "\"alarm\":%d,"
            "\"ICCID\":\"%s\","
            "\"IMEI\":\"%s\","
            "\"totalVoltage\":%0.3f,"
            "\"current\":%0.3f,"
            "\"remainingCapacity\":%0.3f,"
            "\"nominalCapacity\":%0.3f,"
            "\"cycleCount\":%d,"
            "\"year\":\"%s\","
            "\"cellVoltage1\":%0.3f,"
            "\"cellVoltage2\":%0.3f,"
            "\"cellVoltage3\":%0.3f,"
            "\"cellVoltage4\":%0.3f,"
            "\"cellVoltage5\":%0.3f,"
            "\"cellVoltage6\":%0.3f,"          
            "\"MOSDischargestatus\":%d,"
            "\"cellOvervoltage\":%d,"
            "\"cellUndervoltage\":%d,"
            "\"NTC\":\"%s\","         
            "\"heatingFunctionStatus\":%d,"
            "\"strongStartTiming\":%d,"
            "\"externalVoltage\":%0.3f,"
            "\"currentLimitingMOSstatus\":%d,"
            "\"heatedMOSstate\":%d,"
            "\"fanMOSstatus\":%d,"       
            "\"clockFault\":%d,"
            "\"strongStartEnergyState\":%d,"
            "\"capacityReservationStatus\":%d,"
            "\"batteryFeedStatus\":%d,"
            "\"BMShardwareVersion\":\"%s\","       
            "\"SoftwareVersion\":%0.3f,"
            "\"MOSChargestatus\":%d,"
            "\"groupOvervoltage\":%d,"
            "\"groupUndervoltage\":%d,"
            "\"chargeOvertemp\":%d,"
            "\"chargeLowtemp\":%d,"
            "\"dischargeOvertemp\":%d,"     
            "\"dischargeLowtemp\":%d,"
            "\"chargeOvercurrent\":%d,"
            "\"dischargeOvercurrent\":%d,"
            "\"shortCircuit\":%d,"
            "\"icError\":%d,"
            "\"mosLock\":%d,"
            "\"dischargeMOSfault\":%d,"       
            "\"cellVoltage7\":%0.3f,"
            "\"cellVoltage8\":%0.3f,"
            "\"BMSsoftwareVersion\":\"%s\","
            "\"chargingMOSfault\":%d,"
            "\"heatingFailure\":%d,"
            "\"rsoc\":%d,"
            "\"cellCount\":%d,"          
            "\"OTAresult\":%d,"
            "\"mode\":%d"
            "},\"method\":\"thing.event.property.post\"}", 
            1, Time, GPS,0,ICCID,IMEI,totalVoltage, current, remainingCapacity, nominalCapacity, cycleCount, Data,
            cellVoltage1, cellVoltage2, cellVoltage3, cellVoltage4, cellVoltage5, cellVoltage6,
            MOSDischargestatus, cellOvervoltage, cellUndervoltage, NTC,
            heatingFunctionStatus, strongStartTiming, externalVoltage, currentLimitingMOSstatus, heatedMOSstate, fanMOSstatus,
            clockFault, strongStartEnergyState, capacityReservationStatus, batteryFeedStatus, BMShardwareVersion,
            1.9, MOSChargestatus, groupOvervoltage, groupUndervoltage, chargeOvertemp, chargeLowtemp, dischargeOvertemp,
            dischargeLowtemp, chargeOvercurrent, dischargeOvercurrent, shortCircuit, icError, mosLock, dischargeMOSfault,
            cellVoltage7, cellVoltage8, BMSsoftwareVersion, chargingMOSfault, heatingFailure, rsoc, cellCount,
            OTAresult, mode_value
            );
//port_num=1;
//printf("长度%d",strlen(send_data));
 port_num = 3;
    char datastr[10];
    int data_length = strlen(send_data);
    connect_flag=0;
    // 计算整个数据包的大小
    sprintf(datastr, "%d", data_length);  // 数据包的大小
    Clear_Buffer();
    // 告诉4G模块整个数据包的大小
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", PubTopic, datastr);  // 发布消息，传递数据包总大小
    delay_ms(500);  // 延时，确保模块有时间处理
    ostrx = strstr((const char *)USART3_RX_BUF, (const char *)">"); // 确认返回值正确
int try_count = 0;
  while (ostrx == NULL && try_count < 50)
  {
port_num=1;
printf("try_count=%d\r\n",try_count);
    try_count++;
  }
  if (try_count >= 50) { 
            GPIO_SetBits(GPIOB, GPIO_Pin_9); 
            delay_ms(500);
				    GPIO_ResetBits(GPIOB, GPIO_Pin_9);    
Restart();
}   
    connect_flag=1;
    int chunk_size = 150; // 每个块的大小改为150字节
    int chunks = (data_length + chunk_size - 1) / chunk_size;  // 计算总共需要多少块

    for (int i = 0; i < chunks; i++) {
        int offset = i * chunk_size;  // 当前块的起始位置
        int current_chunk_size = (i == chunks - 1) ? (data_length - offset) : chunk_size;  // 最后一块的大小可能会小于块大小

        // 发送当前块数据
        Uart3_SendDATA((u8 *)(&send_data[offset]), current_chunk_size);
        delay_ms(500); 
    

}
ostrx = strstr((const char *)USART3_RX_BUF, (const char *)"+QMTPUBEX: 0,0,0"); // 确认返回值正确
 try_count = 0;
  while (ostrx == NULL && try_count < 30)
  {

    try_count++;
  }
  if (try_count >= 50) { 
      
            GPIO_SetBits(GPIOB, GPIO_Pin_9); 
            delay_ms(500);
				    GPIO_ResetBits(GPIOB, GPIO_Pin_9);  
						Restart();
            while(1){}
}   // 重启，如果尝试超过20次
}
void send_to_Aliyun2(void)
{
    char send_data[512];
    
    // Construct a large JSON object
    sprintf(send_data,
            "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{"
            "\"t\":%d,"
            "\"T\":\"%s\","
            "\"GPS\":\"%s\","
            "\"alarm\":%d,"
            "\"ICCID\":\"%s\","
            "\"IMEI\":\"%s\","
            "\"mode\":%d"
            "},\"method\":\"thing.event.property.post\"}", 
            2, Time, GPS,0,ICCID,IMEI,mode_value
            );
//port_num=1;
//printf("长度%d",strlen(send_data));
 port_num = 3;
    char datastr[10];
    int data_length = strlen(send_data);
    
    // 计算整个数据包的大小
    sprintf(datastr, "%d", data_length);  // 数据包的大小

    // 告诉4G模块整个数据包的大小
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", PubTopic, datastr);  // 发布消息，传递数据包总大小
    delay_ms(100);  // 延时，确保模块有时间处理

    // 分块发送数据
    int chunk_size = 150; // 每个块的大小改为150字节
    int chunks = (data_length + chunk_size - 1) / chunk_size;  // 计算总共需要多少块

    for (int i = 0; i < chunks; i++) {
        int offset = i * chunk_size;  // 当前块的起始位置
        int current_chunk_size = (i == chunks - 1) ? (data_length - offset) : chunk_size;  // 最后一块的大小可能会小于块大小

        // 发送当前块数据
        Uart3_SendDATA((u8 *)(&send_data[offset]), current_chunk_size);
        delay_ms(500); 
    

}}
void send_to_Aliyun13(void)
{

    char send_data[512];

    sprintf(send_data,
            "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{"
            "\"t\":%d,"
						"\"T\":\"%s\","
            "\"IMEI\":\"%s\","
            "\"restartreply\":%d"    
            "},\"method\":\"thing.event.property.post\"}", 
            17,Time,IMEI,1);


    port_num = 3;
    char datastr[10];
    sprintf(datastr, "%d", strlen(send_data));
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", PubTopic, datastr); // 发布消息
    delay_ms(100);
     Uart3_SendDATA((u8 *)send_data, strlen(send_data));// 发送完整的数据包
delay_ms(500);

}
void send_to_Aliyun14(void)
{

    char send_data[512];

    sprintf(send_data,
            "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{"
            "\"t\":%d,"
						"\"T\":\"%s\","
            "\"IMEI\":\"%s\","
            "\"OTAreply\":%d"    
            "},\"method\":\"thing.event.property.post\"}", 
            18,Time,IMEI,1);


    port_num = 3;
    char datastr[10];
    sprintf(datastr, "%d", strlen(send_data));
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", PubTopic, datastr); // 发布消息
    delay_ms(100);
     Uart3_SendDATA((u8 *)send_data, strlen(send_data));// 发送完整的数据包
delay_ms(500);

}

//////////////////////////////////////////////////////////////////////////////////////////////////////////
void parsePreheat(const unsigned char *data, int nameLength,int status);
void parsePreheat(const unsigned char *data, int nameLength,int status) {
		char  HeatingFaultCode[512];
		char  heatingResult[512];
//port_num=1;
//printf("状态%d",status);
if (status == 0) {
   sprintf(heatingResult,
            "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{"
            "\"t\":%d,"
						"\"T\":\"%s\","
            "\"IMEI\":\"%s\","
						"\"heatingResult\":\"%s\","
            "},\"method\":\"thing.event.property.post\"}", 
            12,Time,IMEI,"1,0,0,0,0,0,0,0,0");

//port_num=1;
//printf("加热数据%s",heatingResult);
    port_num = 3;
    char datastr[10];
    sprintf(datastr, "%d", strlen(heatingResult));
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", PubTopic, datastr); // 发布消息
    delay_ms(100);
     Uart3_SendDATA((u8 *)heatingResult, strlen(heatingResult));// 发送完整的数据包
delay_ms(500);
    } else {

int proStatus = data[0];
    int pre1        = (proStatus >> 0)  & 0x01; // bit0: 
    int pre2        = (proStatus >> 1)  & 0x01; // bit1: 
    int pre3        = (proStatus >> 2)  & 0x01; // bit2: 
    int pre4        = (proStatus >> 3)  & 0x01; // bit3: 
    int pre5        = (proStatus >> 4)  & 0x01; // bit4: 
    int pre6        = (proStatus >> 5)  & 0x01; // bit5: 
    int pre7        = (proStatus >> 6)  & 0x01; // bit6: 
    int pre8        = (proStatus >> 7)  & 0x01; // bit7: 
        sprintf(HeatingFaultCode,
            "%d,%d,%d,%d,%d,%d,%d,%d,%d" , 
          0,pre1,pre2,pre3,pre4,pre5,pre6,pre7,pre8);
        sprintf(heatingResult,
            "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{"
            "\"t\":%d,"
						"\"T\":\"%s\","
            "\"IMEI\":\"%s\","
						"\"heatingResult\":\"%s\","
            "},\"method\":\"thing.event.property.post\"}", 
            12,Time,IMEI,HeatingFaultCode);
//port_num=1;
//printf("加热数据%s",heatingResult);
    port_num = 3;
    char datastr[10];
    sprintf(datastr, "%d", strlen(heatingResult));
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", PubTopic, datastr); // 发布消息
    delay_ms(100);
     Uart3_SendDATA((u8 *)heatingResult, strlen(heatingResult));// 发送完整的数据包
delay_ms(500);
    }
}
int on_Preheat(void)
{
    uint8_t address = 0x5A;
    uint8_t cmd = CMD_HEATING_CONTROL;
    uint8_t data[3] = {0x01, 0x00, 0x00}; // 握手没有数据
    int max_retries = 3;  // 最大重试次数
    int retries = 0;
    int ret = -1;

    while (retries < max_retries)
    {retries++;
        // 发送请求
        Send_Frame(address, cmd, data, 0x03);

        // 延时等待响应
        delay_ms(1000);
        delay_ms(1000);  // 延迟两次，每次1000ms

        // 接收响应
        uint8_t response_cmd;
        uint8_t response_status;
        uint8_t response_data[256];
        uint8_t response_len;
        ret = Receive_Frame(&response_cmd, &response_status, response_data, &response_len);
        
        port_num = 1;
        printf("ret=%d\r\n", ret);

        // 如果接收成功，解析响应并退出循环
        if (ret == 0)
        {
#ifdef DEBUG
            // 打印调试信息
            // printf("Received response: cmd=%d, len=%d\r\n", response_cmd, response_len);
            // printf("raw data:");
            // for (uint8_t i = 0; i < response_len; i++)
            // {
            //     printf("%02X ", response_data[i]);
            // }
            // printf("\r\n");
#endif
            parsePreheat((const unsigned char *)&response_data, response_len, response_status);
            break;  // 成功接收数据，跳出重试循环
        }
        
    }

    return ret;
}


void parseoff_Preheat(const unsigned char *data, int nameLength,int status);
void parseoff_Preheat(const unsigned char *data, int nameLength,int status) {
//port_num=1;
//printf("状态%d",status);
   char send_data[512];
if (status == 0) {
    sprintf(send_data,
            "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{"
            "\"t\":%d,"
						"\"T\":\"%s\","
            "\"IMEI\":\"%s\","
            "\"offreply\":%d"    
            "},\"method\":\"thing.event.property.post\"}", 
            16,Time,IMEI,1);


    port_num = 3;
    char datastr[10];
    sprintf(datastr, "%d", strlen(send_data));
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", PubTopic, datastr); // 发布消息
    delay_ms(100);
     Uart3_SendDATA((u8 *)send_data, strlen(send_data));// 发送完整的数据包
delay_ms(500);
    } else {
sprintf(send_data,
            "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{"
            "\"t\":%d,"
						"\"T\":\"%s\","
            "\"IMEI\":\"%s\","
            "\"offreply\":%d"    
            "},\"method\":\"thing.event.property.post\"}", 
            16,Time,IMEI,0);


    port_num = 3;
    char datastr[10];
    sprintf(datastr, "%d", strlen(send_data));
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", PubTopic, datastr); // 发布消息
    delay_ms(100);
     Uart3_SendDATA((u8 *)send_data, strlen(send_data));// 发送完整的数据包
delay_ms(500);
    }
}
int off_Preheat(void)
{
    uint8_t address = 0x5A;
    uint8_t cmd = CMD_HEATING_CONTROL;
    uint8_t data[3] = {0x00, 0x00, 0x00}; // 握手没有数据
    int max_retries = 3;  // 最大重试次数
    int retries = 0;
    int ret = -1;

    while (retries < max_retries)
    {retries++;
        // 发送请求
        Send_Frame(address, cmd, data, 0x03);

        // 延时等待响应
        delay_ms(1000);
        delay_ms(1000);  // 延迟两次，每次1000ms

        // 接收响应
        uint8_t response_cmd;
        uint8_t response_status;
        uint8_t response_data[256];
        uint8_t response_len;
        ret = Receive_Frame(&response_cmd, &response_status, response_data, &response_len);
        
        port_num = 1;
        printf("ret=%d\r\n", ret);

        // 如果接收成功，解析响应并退出循环
        if (ret == 0)
        {
#ifdef DEBUG
            // 打印调试信息
            // printf("Received response: cmd=%d, len=%d\r\n", response_cmd, response_len);
            // printf("raw data:");
            // for (uint8_t i = 0; i < response_len; i++)
            // {
            //     printf("%02X ", response_data[i]);
            // }
            // printf("\r\n");
#endif
            parseoff_Preheat((const unsigned char *)&response_data, response_len, response_status);
            break;  // 成功接收数据，跳出重试循环
        }
        
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////////////////////
int prePreheat(int time)
{
    uint8_t address = 0x5A;
    uint8_t cmd = CMD_HEATING_CONTROL;
    uint8_t data[3] = {0x01, (uint8_t)(time >> 8), (uint8_t)(time & 0xFF)};  // 发送时间数据
    int max_retries = 3;  // 最大重试次数
    int retries = 0;
    int ret = -1;

    while (retries < max_retries)
    {retries++;
        // 发送请求
        Send_Frame(address, cmd, data, 0x03);

        // 延时等待响应
        delay_ms(1000);
        delay_ms(1000);  // 延迟两次，每次1000ms

        // 接收响应
        uint8_t response_cmd;
        uint8_t response_status;
        uint8_t response_data[256];
        uint8_t response_len;
        ret = Receive_Frame(&response_cmd, &response_status, response_data, &response_len);
        
        port_num = 1;
        printf("ret=%d\r\n", ret);

        // 如果接收成功，解析响应并退出循环
        if (ret == 0)
        {
#ifdef DEBUG
            // 打印调试信息
            // printf("Received response: cmd=%d, len=%d\r\n", response_cmd, response_len);
            // printf("raw data:");
            // for (uint8_t i = 0; i < response_len; i++)
            // {
            //     printf("%02X ", response_data[i]);
            // }
            // printf("\r\n");
#endif
            parsePreheat((const unsigned char *)&response_data, response_len, response_status);
            break;  // 成功接收数据，跳出重试循环
        }
        
    }

    return ret;
}


//////////////////////////////////////////////////////////////////////////////////////////////
void parseRestart(const unsigned char *data, int nameLength,int status);
void parseRestart(const unsigned char *data, int nameLength,int status) {
//port_num=1;
//printf("状态%d",status);
   char send_data[512];
if (status == 0) {
    sprintf(send_data,
            "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{"
            "\"t\":%d,"
						"\"T\":\"%s\","
            "\"IMEI\":\"%s\","
            "\"restartreply\":%d"    
            "},\"method\":\"thing.event.property.post\"}", 
            17,Time,IMEI,1);


    port_num = 3;
    char datastr[10];
    sprintf(datastr, "%d", strlen(send_data));
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", PubTopic, datastr); // 发布消息
    delay_ms(100);
     Uart3_SendDATA((u8 *)send_data, strlen(send_data));// 发送完整的数据包
delay_ms(500);
	NVIC_SystemReset();	
    } else {
sprintf(send_data,
            "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{"
            "\"t\":%d,"
						"\"T\":\"%s\","
            "\"IMEI\":\"%s\","
            "\"restartreply\":%d"    
            "},\"method\":\"thing.event.property.post\"}", 
            17,Time,IMEI,0);


    port_num = 3;
    char datastr[10];
    sprintf(datastr, "%d", strlen(send_data));
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", PubTopic, datastr); // 发布消息
    delay_ms(100);
     Uart3_SendDATA((u8 *)send_data, strlen(send_data));// 发送完整的数据包
delay_ms(500);
	NVIC_SystemReset();	
    }
}
int Restart(void)
{
//							if(mode_value==3){
//	MyFLASH_ErasePage(CLOSE_PARAMS);
//MyFLASH_ProgramWord(CLOSE_PARAMS, 0x34);	
//	}	 
//							if(mode_value==2){
//	MyFLASH_ErasePage(CLOSE_PARAMS);
//MyFLASH_ProgramWord(CLOSE_PARAMS, 0x12);	
//	}	
  Power();  
    uint8_t address = 0x5A;
    uint8_t cmd = 0x09;
    uint8_t data[2] = {0x00, 0x01}; // 握手没有数据
    int max_retries = 3;  // 最大重试次数
    int retries = 0;
    int ret = -1;

    while (retries < max_retries)
    {retries++;
        // 发送请求
        Send_Frame(address, cmd, data, 0x02);

        // 延时等待响应
        delay_ms(1000);
        delay_ms(1000);  // 延迟两次，每次1000ms

        // 接收响应
        uint8_t response_cmd;
        uint8_t response_status;
        uint8_t response_data[256];
        uint8_t response_len;
        ret = Receive_Frame(&response_cmd, &response_status, response_data, &response_len);
        
        port_num = 1;
        printf("ret=%d\r\n", ret);

        // 如果接收成功，解析响应并退出循环
        if (ret == 0)
        {
#ifdef DEBUG
            // 打印调试信息
            // printf("Received response: cmd=%d, len=%d\r\n", response_cmd, response_len);
            // printf("raw data:");
            // for (uint8_t i = 0; i < response_len; i++)
            // {
            //     printf("%02X ", response_data[i]);
            // }
            // printf("\r\n");
#endif
            parseRestart((const unsigned char *)&response_data, response_len, response_status);
            break;  // 成功接收数据，跳出重试循环
        }
       
    }
delay_ms(500);
	NVIC_SystemReset();	
    return ret;
}



//////////////////////////////////////////////////////////////////////////////////////
void parseCoerce(const unsigned char *data, int nameLength,int status);
void parseCoerce(const unsigned char *data, int nameLength,int status) {
		char  CoerceFaultCode[520];
		char  CoerceResult[520];
//port_num=1;
//printf("状态%d",status);
if (status == 0) {
       sprintf(CoerceFaultCode,
            "%d,%d,%d,%d,%d" , 
          1,0,0,0,0);
   sprintf(CoerceResult,
            "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{"
            "\"t\":%d,"
						"\"T\":\"%s\","
            "\"IMEI\":\"%s\","
						"\"coerceResult\":\"%s\","
            "},\"method\":\"thing.event.property.post\"}", 
            13,Time,IMEI,CoerceFaultCode);
//port_num=1;
//printf("强启数据%s",CoerceResult);
    port_num = 3;
    char datastr[10];
    sprintf(datastr, "%d", strlen(CoerceResult));
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", PubTopic, datastr); // 发布消息
    delay_ms(100);
     Uart3_SendDATA((u8 *)CoerceResult, strlen(CoerceResult));// 发送完整的数据包
delay_ms(500);
    } else {
int proStatus = data[0];
    int pre1        = (proStatus >> 0)  & 0x01; // bit0: 
    int pre2        = (proStatus >> 1)  & 0x01; // bit1: 
    int pre3        = (proStatus >> 2)  & 0x01; // bit2: 
    int pre4        = (proStatus >> 3)  & 0x01; // bit3:     
sprintf(CoerceFaultCode,
            "%d,%d,%d,%d,%d" , 
          0,pre1,pre2,pre3,pre4);
   sprintf(CoerceResult,
            "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{"
            "\"t\":%d,"
						"\"T\":\"%s\","
            "\"IMEI\":\"%s\","
						"\"coerceResult\":\"%s\","
            "},\"method\":\"thing.event.property.post\"}", 
            13,Time,IMEI,CoerceFaultCode);
//port_num=1;
//printf("强启数据%s",CoerceResult);
    port_num = 3;
    char datastr[10];
    sprintf(datastr, "%d", strlen(CoerceResult));
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", PubTopic, datastr); // 发布消息
    delay_ms(100);
     Uart3_SendDATA((u8 *)CoerceResult, strlen(CoerceResult));// 发送完整的数据包
delay_ms(500);
    }
}
int Coerce(void)
{
    uint8_t address = 0x5A;
    uint8_t cmd = CMD_FORCE_BOOT_CONTROL;
    uint8_t data[2] = {0x00, 0x01}; // 握手没有数据
    int max_retries = 3;  // 最大重试次数
    int retries = 0;
    int ret = -1;

    while (retries < max_retries)
    {retries++;
        // 发送请求
        Send_Frame(address, cmd, data, 0x02);

        // 延时等待响应
        delay_ms(1000);
        delay_ms(1000);  // 延迟两次，每次1000ms

        // 接收响应
        uint8_t response_cmd;
        uint8_t response_status;
        uint8_t response_data[256];
        uint8_t response_len;
        ret = Receive_Frame(&response_cmd, &response_status, response_data, &response_len);
        
        port_num = 1;
        printf("ret=%d\r\n", ret);

        // 如果接收成功，解析响应并退出循环
        if (ret == 0)
        {
#ifdef DEBUG
            // 打印调试信息
            // printf("Received response: cmd=%d, len=%d\r\n", response_cmd, response_len);
            // printf("raw data:");
            // for (uint8_t i = 0; i < response_len; i++)
            // {
            //     printf("%02X ", response_data[i]);
            // }
            // printf("\r\n");
#endif
            parseCoerce((const unsigned char *)&response_data, response_len, response_status);
            break;  // 成功接收数据，跳出重试循环
        }
        
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////
void parseShutdown(const unsigned char *data, int nameLength,int status);
void parseShutdown(const unsigned char *data, int nameLength,int status) {
//port_num=1;
//printf("状态%d",status);
char  ShutdownResult[520];
if (status == 0) {
   sprintf(ShutdownResult,
            "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{"
            "\"t\":%d,"
						"\"T\":\"%s\","
            "\"IMEI\":\"%s\","
						"\"onoffResult\":%d,"
            "},\"method\":\"thing.event.property.post\"}", 
            14,Time,IMEI,1);
//port_num=1;
//printf("关机数据%s",ShutdownResult);
    port_num = 3;
    char datastr[10];
    sprintf(datastr, "%d", strlen(ShutdownResult));
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", PubTopic, datastr); // 发布消息
    delay_ms(100);
     Uart3_SendDATA((u8 *)ShutdownResult, strlen(ShutdownResult));// 发送完整的数据包
delay_ms(500);
    } else {
sprintf(ShutdownResult,
            "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{"
            "\"t\":%d,"
						"\"T\":\"%s\","
            "\"IMEI\":\"%s\","
						"\"onoffResult\":%d,"
            "},\"method\":\"thing.event.property.post\"}", 
            14,Time,IMEI,0);
//port_num=1;
//printf("关机数据%s",ShutdownResult);
    port_num = 3;
    char datastr[10];
    sprintf(datastr, "%d", strlen(ShutdownResult));
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", PubTopic, datastr); // 发布消息
    delay_ms(100);
     Uart3_SendDATA((u8 *)ShutdownResult, strlen(ShutdownResult));// 发送完整的数据包
delay_ms(500);
    }
}
int Shutdown(void)
{
    uint8_t address = 0x5A;
    uint8_t cmd = 0x0A;
    uint8_t data[2] = {0x00, 0x00}; // 握手没有数据
    int max_retries = 3;  // 最大重试次数
    int retries = 0;
    int ret = -1;

    while (retries < max_retries)
    {retries++;
        // 发送请求
        Send_Frame(address, cmd, data, 0x02);

        // 延时等待响应
        delay_ms(1000);
        delay_ms(1000);  // 延迟两次，每次1000ms

        // 接收响应
        uint8_t response_cmd;
        uint8_t response_status;
        uint8_t response_data[256];
        uint8_t response_len;
        ret = Receive_Frame(&response_cmd, &response_status, response_data, &response_len);
        
        port_num = 1;
        printf("ret=%d\r\n", ret);

        // 如果接收成功，解析响应并退出循环
        if (ret == 0)
        {
#ifdef DEBUG
            // 打印调试信息
            // printf("Received response: cmd=%d, len=%d\r\n", response_cmd, response_len);
            // printf("raw data:");
            // for (uint8_t i = 0; i < response_len; i++)
            // {
            //     printf("%02X ", response_data[i]);
            // }
            // printf("\r\n");
#endif
            parseShutdown((const unsigned char *)&response_data, response_len, response_status);
            break;  // 成功接收数据，跳出重试循环
        }
       
    }

    return ret;
}


/////////////////////////////////////////////////////////////////////////////////////////////////////
void parseLOCK(const unsigned char *data, int nameLength,int status);
void parseLOCK(const unsigned char *data, int nameLength,int status) {
//port_num=1;
//printf("状态%d",status);
char  LOCKResult[520];
if (status == 0) {
   sprintf(LOCKResult,
            "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{"
            "\"t\":%d,"
						"\"T\":\"%s\","
            "\"IMEI\":\"%s\","
						"\"LOCKResult\":%d,"
            "},\"method\":\"thing.event.property.post\"}", 
            32,Time,IMEI,1);
//port_num=1;
//printf("关机数据%s",ShutdownResult);
    port_num = 3;
    char datastr[10];
    sprintf(datastr, "%d", strlen(LOCKResult));
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", PubTopic, datastr); // 发布消息
    delay_ms(100);
     Uart3_SendDATA((u8 *)LOCKResult, strlen(LOCKResult));// 发送完整的数据包
delay_ms(500);
    } else {
sprintf(LOCKResult,
            "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{"
            "\"t\":%d,"
						"\"T\":\"%s\","
            "\"IMEI\":\"%s\","
						"\"LOCKResult\":%d,"
            "},\"method\":\"thing.event.property.post\"}", 
            32,Time,IMEI,0);
//port_num=1;
//printf("关机数据%s",ShutdownResult);
    port_num = 3;
    char datastr[10];
    sprintf(datastr, "%d", strlen(LOCKResult));
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", PubTopic, datastr); // 发布消息
    delay_ms(100);
     Uart3_SendDATA((u8 *)LOCKResult, strlen(LOCKResult));// 发送完整的数据包
delay_ms(500);
    }
}
int LOCK1(void)
{
    uint8_t address = 0x5A;
    uint8_t cmd = 0x0A;
    uint8_t data[2] = {0x00, 0x02}; // 握手没有数据
    int max_retries = 3;  // 最大重试次数
    int retries = 0;
    int ret = -1;

    while (retries < max_retries)
    {retries++;
        // 发送请求
        Send_Frame(address, cmd, data, 0x02);

        // 延时等待响应
        delay_ms(1000);
        delay_ms(1000);  // 延迟两次，每次1000ms

        // 接收响应
        uint8_t response_cmd;
        uint8_t response_status;
        uint8_t response_data[256];
        uint8_t response_len;
        ret = Receive_Frame(&response_cmd, &response_status, response_data, &response_len);
        
        port_num = 1;
        printf("ret=%d\r\n", ret);

        // 如果接收成功，解析响应并退出循环
        if (ret == 0)
        {
#ifdef DEBUG
            // 打印调试信息
            // printf("Received response: cmd=%d, len=%d\r\n", response_cmd, response_len);
            // printf("raw data:");
            // for (uint8_t i = 0; i < response_len; i++)
            // {
            //     printf("%02X ", response_data[i]);
            // }
            // printf("\r\n");
#endif
            parseLOCK((const unsigned char *)&response_data, response_len, response_status);
            break;  // 成功接收数据，跳出重试循环
        }
       
    }

    return ret;
}
/////////////////////////////////////////////////////////////////////////////////////////////////////
//void parseUNLOCK2();
//void parseUNLOCK2() {
//port_num=1;
//printf("状态%d",1);
//char  UNLOCKResult[520];

//   sprintf(UNLOCKResult,
//            "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{"
//            "\"t\":%d,"
//						"\"T\":\"%s\","
//            "\"IMEI\":\"%s\","
//						"\"UNLOCKResult\":%d,"
//            "},\"method\":\"thing.event.property.post\"}", 
//            33,Time,IMEI,1);
////port_num=1;
////printf("关机数据%s",ShutdownResult);
//    port_num = 3;
//    char datastr[10];
//    sprintf(datastr, "%d", strlen(UNLOCKResult));
//    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", PubTopic, datastr); // 发布消息
//    delay_ms(100);
//     Uart3_SendDATA((u8 *)UNLOCKResult, strlen(UNLOCKResult));// 发送完整的数据包
//delay_ms(500);
//  
//}
void parseUNLOCK(const unsigned char *data, int nameLength,int status);
void parseUNLOCK(const unsigned char *data, int nameLength,int status) {
//port_num=1;
//printf("状态%d",status);
char  UNLOCKResult[520];
if (status == 0) {
   sprintf(UNLOCKResult,
            "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{"
            "\"t\":%d,"
						"\"T\":\"%s\","
            "\"IMEI\":\"%s\","
						"\"UNLOCKResult\":%d,"
            "},\"method\":\"thing.event.property.post\"}", 
            33,Time,IMEI,1);

    port_num = 3;
    char datastr[10];
    sprintf(datastr, "%d", strlen(UNLOCKResult));
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", PubTopic, datastr); // 发布消息
    delay_ms(100);
     Uart3_SendDATA((u8 *)UNLOCKResult, strlen(UNLOCKResult));// 发送完整的数据包
delay_ms(500);
    } else {
sprintf(UNLOCKResult,
            "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{"
            "\"t\":%d,"
						"\"T\":\"%s\","
            "\"IMEI\":\"%s\","
						"\"UNLOCKResult\":%d,"
            "},\"method\":\"thing.event.property.post\"}", 
            33,Time,IMEI,0);

    port_num = 3;
    char datastr[10];
    sprintf(datastr, "%d", strlen(UNLOCKResult));
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", PubTopic, datastr); // 发布消息
    delay_ms(100);
     Uart3_SendDATA((u8 *)UNLOCKResult, strlen(UNLOCKResult));// 发送完整的数据包
delay_ms(500);
    }
}
int UNLOCK1(void)
{
    uint8_t address = 0x5A;
    uint8_t cmd = 0x0A;
    uint8_t data[2] = {0x00, 0x03}; // 握手没有数据
    int max_retries = 3;  // 最大重试次数
    int retries = 0;
    int ret = -1;

    while (retries < max_retries)
    {retries++;
        // 发送请求
        Send_Frame(address, cmd, data, 0x02);

        // 延时等待响应
        delay_ms(1000);
        delay_ms(1000);  // 延迟两次，每次1000ms

        // 接收响应
        uint8_t response_cmd;
        uint8_t response_status;
        uint8_t response_data[256];
        uint8_t response_len;
        ret = Receive_Frame(&response_cmd, &response_status, response_data, &response_len);
        
        port_num = 1;
        printf("ret=%d\r\n", ret);

        // 如果接收成功，解析响应并退出循环
        if (ret == 0)
        {
#ifdef DEBUG
            // 打印调试信息
            // printf("Received response: cmd=%d, len=%d\r\n", response_cmd, response_len);
            // printf("raw data:");
            // for (uint8_t i = 0; i < response_len; i++)
            // {
            //     printf("%02X ", response_data[i]);
            // }
            // printf("\r\n");
#endif
            parseUNLOCK((const unsigned char *)&response_data, response_len, response_status);
            break;  // 成功接收数据，跳出重试循环
        }
       
    }

    return ret;
}
/////////////////////////////////////////////////////////////////////////////////////////////////////
void parsePower(void);
void parsePower(void) {
		char  PowerResult[520];


   sprintf(PowerResult,
            "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{"
            "\"t\":%d,"
						"\"T\":\"%s\","
            "\"IMEI\":\"%s\","
						"\"openResult\":%d,"
            "},\"method\":\"thing.event.property.post\"}", 
            19,Time,IMEI,1);

    port_num = 3;
    char datastr[10];
    sprintf(datastr, "%d", strlen(PowerResult));
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", PubTopic, datastr); // 发布消息
    delay_ms(100);
     Uart3_SendDATA((u8 *)PowerResult, strlen(PowerResult));// 发送完整的数据包
delay_ms(500);

}
void GPIO_Init_PB9(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // 1. 使能 GPIOB 时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    // 2. 配置 PB9 为推挽输出
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;  // 配置 PB9
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;        // 设置速度
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;         // 推挽输出模式
    GPIO_Init(GPIOB, &GPIO_InitStructure);                    // 初始化 PB9

    // 3. 设置 PB9 为高电平

    GPIO_ResetBits(GPIOB, GPIO_Pin_9);  // 设置 PB9 为低电平
}

int Power(void)
{    
    delay_ms(500);

    GPIO_SetBits(GPIOB, GPIO_Pin_9);    // 将 PB9 设置为高电平

    delay_ms(500);  // 延时500ms


    GPIO_ResetBits(GPIOB, GPIO_Pin_9);  // 设置 PB9 为低电平
    return 0;
}
/////////////////////////////////////////////////////////////////////////////////////////////////////

void send_to_Aliyun20(void)
{

    char send_data[512];

    sprintf(send_data,
            "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{"
            "\"t\":%d,"
						"\"T\":\"%s\","
            "\"IMEI\":\"%s\","
            "\"refreshreply\":%d"    
            "},\"method\":\"thing.event.property.post\"}", 
            20,Time,IMEI,1);


    port_num = 3;
    char datastr[10];
    sprintf(datastr, "%d", strlen(send_data));
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", PubTopic, datastr); // 发布消息
    delay_ms(100);
     Uart3_SendDATA((u8 *)send_data, strlen(send_data));// 发送完整的数据包
delay_ms(500);

}
int OTAresultNOW=0;
void send_to_Aliyun22(void)
{

    char send_data[512];
    sprintf(send_data,
            "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{"
            "\"t\":%d,"
						"\"T\":\"%s\","
            "\"IMEI\":\"%s\","
            "\"OTAresultNOW\":%d,"
            "},\"method\":\"thing.event.property.post\"}", 
          21,Time,IMEI,OTAresultNOW);

    port_num = 3;
    char datastr[10];
    sprintf(datastr, "%d", strlen(send_data));
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", PubTopic, datastr); // 发布消息
    delay_ms(100);
     Uart3_SendDATA((u8 *)send_data, strlen(send_data));// 发送完整的数据包
delay_ms(500);


}
//void parsePower(const unsigned char *data, int nameLength,int status);
//void parsePower(const unsigned char *data, int nameLength,int status) {
//		char  PowerResult[520];
////port_num=1;
////printf("状态%d",status);
//if (status == 0) {
//   sprintf(PowerResult,
//            "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{"
//            "\"t\":%d,"
//						"\"T\":\"%s\","
//            "\"IMEI\":\"%s\","
//						"\"openResult\":%d,"
//            "},\"method\":\"thing.event.property.post\"}", 
//            19,Time,IMEI,1);
////port_num=1;
////printf("开机数据%s",PowerResult);
//    port_num = 3;
//    char datastr[10];
//    sprintf(datastr, "%d", strlen(PowerResult));
//    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", PubTopic, datastr); // 发布消息
//    delay_ms(100);
//     Uart3_SendDATA((u8 *)PowerResult, strlen(PowerResult));// 发送完整的数据包
//delay_ms(500);
//    } else {
//sprintf(PowerResult,
//            "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{"
//            "\"t\":%d,"
//						"\"T\":\"%s\","
//            "\"IMEI\":\"%s\","
//						"\"openResult\":%d,"
//            "},\"method\":\"thing.event.property.post\"}", 
//            19,Time,IMEI,0);
////port_num=1;
////printf("开机数据%s",PowerResult);
//    port_num = 3;
//    char datastr[10];
//    sprintf(datastr, "%d", strlen(PowerResult));
//    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", PubTopic, datastr); // 发布消息
//    delay_ms(100);
//     Uart3_SendDATA((u8 *)PowerResult, strlen(PowerResult));// 发送完整的数据包
//delay_ms(500);
//    }
//}
int Power2(void)
{   
//port_num=1;
//printf("开机1");
GPIO_SetBits(GPIOB, GPIO_Pin_9);    // 将 PB9 设置为高电平
    delay_ms(500);  // 延时500ms
    GPIO_ResetBits(GPIOB, GPIO_Pin_9);  // 设置 PB9 为低电平
//port_num=1;
//printf("开机2");
 parsePower();
//port_num=1;
//printf("开机3");
    uint8_t address = 0x5A;
    uint8_t cmd = 0x0A;
    uint8_t data[2] = {0x00,0X01}; // 握手没有数据
    Send_Frame(address, cmd, data, 0x02);

    delay_ms(1000);
 delay_ms(1000);
    // 接收响应
    uint8_t response_cmd;
    uint8_t response_status;
    uint8_t response_data[256];
    uint8_t response_len;
    int ret = Receive_Frame(&response_cmd, &response_status, response_data, &response_len);
    port_num = 1;
    printf("ret=%d\r\n", ret);
    if (ret == 0)
    {

#ifdef DEBUG
//        printf("Received response: cmd=%d, len=%d\r\n", response_cmd, response_len);
//        printf("raw data:");
//        for (uint8_t i = 0; i < response_len; i++)
//        {
//            printf("%02X ", response_data[i]);
//        }
//        printf("\r\n");
#endif
        parsePower();
    }

    return ret;
}
void send_to_Aliyun23(void)
{

    char send_data[512];

    sprintf(send_data,
            "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{"
            "\"t\":%d,"
						"\"T\":\"%s\","
            "\"IMEI\":\"%s\","
            "\"TXOTAreply\":%d"    
            "},\"method\":\"thing.event.property.post\"}", 
            22,Time,IMEI,1);


    port_num = 3;
    char datastr[10];
    sprintf(datastr, "%d", strlen(send_data));
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", PubTopic, datastr); // 发布消息
    delay_ms(100);
     Uart3_SendDATA((u8 *)send_data, strlen(send_data));// 发送完整的数据包
delay_ms(500);

}
int TXOTAresult=4;
void send_to_Aliyun24(void)
{

    char send_data[512];

    sprintf(send_data,
            "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{"
            "\"t\":%d,"
						"\"T\":\"%s\","
            "\"IMEI\":\"%s\","
            "\"TXOTAresult\":%d"    
            "},\"method\":\"thing.event.property.post\"}", 
            22,Time,IMEI,TXOTAresult);


    port_num = 3;
    char datastr[10];
    sprintf(datastr, "%d", strlen(send_data));
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", PubTopic, datastr); // 发布消息
    delay_ms(100);
     Uart3_SendDATA((u8 *)send_data, strlen(send_data));// 发送完整的数据包
delay_ms(500);

}
int sleep(void)
{
    uint8_t address = 0x5A;
    uint8_t cmd = 0x0A;
    uint8_t data[2] = {0x00, 0x02}; // 握手没有数据
    int max_retries = 3;  // 最大重试次数
    int retries = 0;
    int ret = -1;

    while (retries < max_retries)
    {retries++;
        // 发送请求
        Send_Frame(address, cmd, data, 0x02);

        // 延时等待响应
        delay_ms(1000);
        delay_ms(1000);  // 延迟两次，每次1000ms

        // 接收响应
        uint8_t response_cmd;
        uint8_t response_status;
        uint8_t response_data[256];
        uint8_t response_len;
        ret = Receive_Frame(&response_cmd, &response_status, response_data, &response_len);
        
        port_num = 1;
        printf("ret=%d\r\n", ret);

        // 如果接收成功，解析响应并退出循环
        if (ret == 0)
        {
#ifdef DEBUG
            // 打印调试信息
            // printf("Received response: cmd=%d, len=%d\r\n", response_cmd, response_len);
            // printf("raw data:");
            // for (uint8_t i = 0; i < response_len; i++)
            // {
            //     printf("%02X ", response_data[i]);
            // }
            // printf("\r\n");
#endif
//            parseShutdown((const unsigned char *)&response_data, response_len, response_status);
            break;  // 成功接收数据，跳出重试循环
        }
       
    }

    return ret;
}