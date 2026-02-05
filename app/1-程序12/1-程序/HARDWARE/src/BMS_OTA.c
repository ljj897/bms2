#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include "rs485.h"
#include "delay.h"
#include "BMS_OTA.h"
#include "MyFLASH.h"
#include "addr.h"
#include "OTA.h"
#include "protocol.h"
#include "W25Q64.h"
extern int port_num;
extern int OTAresult;
extern int OTAresultNOW;
#define DEBUG


// 定义所需的命令代码
#define CMD_GET_VERSION 0x20
#define CMD_CHECK_STATE 0x21
#define CMD_UPDATE_START 0x22
#define CMD_UPDATE_DATA 0x23
#define CMD_CHECK_CRC 0x24
#define CMD_RESET_DATA 0x25
#define CMD_WRITE_TO_FLASH 0x26
#define CMD_UPDATE_END 0x27

#define OTA_SUCCESS 0x00
#define OTA_ERROR 0x80

// 定义BMS设备地址
#define BMS_ADDRESS 0x5A

// 超时重试次数和等待时间
#define OTA_RETRY_LIMIT 3
#define OTA_WAIT_INTERVAL 1500 // 2秒



// 发送并检查接收状态
int Send_Command(uint8_t cmd, uint8_t *data, uint8_t data_len,uint16_t delaytime) {
    uint8_t address = 0x5A;
    Send_Frame(address, cmd, data, data_len);

#ifdef DEBUG
        printf("Send data: cmd=%d len=%d\r\n", cmd, data_len);
        printf("raw data:");
        for (uint8_t i = 0; i < data_len; i++) {
            printf("%02X ", data[i]);
        }
        printf("\r\n");
#endif

		int seconed_s = delaytime/1000;
		int seconed_ms=(delaytime%1000)+10;

printf("%ds %dms \r\n",seconed_s,seconed_ms);

    // 延时等待响应  至少等待2S
		for(int m=0;m<seconed_s;m++)
		{
			delay_ms(1000);
		}
		delay_ms(seconed_ms);

//delay_ms(1000);
//delay_ms(1000);

    // 接收响应
    uint8_t response_cmd;
    uint8_t response_status;
    uint8_t response_data[256];
    uint8_t response_len;
    int ret = Receive_Frame(&response_cmd, &response_status, response_data, &response_len);

    // 打印接收结果
    printf("ret=%d\r\n", ret);
    if (ret == 0) {
#ifdef DEBUG
        printf("Received response: cmd=%d, status=%d, len=%d\r\n", response_cmd, response_status, response_len);
        printf("raw data:");
        for (uint8_t i = 0; i < response_len; i++) {
            printf("%02X ", response_data[i]);
        }
        printf("\r\n");
#endif
    }

    return ret;
}


// 发送并检查接收状态
int Send_Command_Without_Recv(uint8_t cmd, uint8_t *data, uint8_t data_len,uint16_t delaytime) {
    uint8_t address = 0x5A;
    Send_Frame(address, cmd, data, data_len);

    int seconed_s = delaytime/1000;
		int seconed_ms=(delaytime%1000)+10;

    // 延时等待响应  至少等待2S
		for(int m=0;m<seconed_s;m++)
		{
			delay_ms(1000);
		}
		delay_ms(seconed_ms);


//delay_ms(1000);
//delay_ms(1000);
		
#ifdef DEBUG
        
        printf("raw data:");
        for (uint8_t i = 0; i < data_len; i++) {
            printf("%02X ", data[i]);
        }
        printf("\r\n");
#endif

    return 0;
}

int check_bms_ota_status()
{
  char ota_status[2]={0x00,0x00};

//	MyFLASH_ErasePage(USER_DATA); //测试

	for (uint8_t j = 0; j < 2; j++)
	{
		ota_status[j] = MyFLASH_ReadByte(USER_DATA + j);
	}

	if (ota_status[0] == (char)0x12&&ota_status[1] == (char)0x34)
	{
		
		MyFLASH_ErasePage(USER_DATA); // 整页擦除
		return 0;
		
	}
	printf("status[0]=0x%x,status[1]=0x%x\r\n",ota_status[0],ota_status[1]);
	return -1;
}

int save_bms_ota_status()
{
		char dataArray[]={0x12,0x34};
		MyFLASH_ErasePage(USER_DATA); // 整页擦除

		MyFLASH_ProgramHalfWord(USER_DATA , dataArray[0] | dataArray[1] << 8);

		return 0;
		
}

int clear_bms_ota_status()
{
		MyFLASH_ErasePage(USER_DATA); // 整页擦除
		return 0;
		
}

    
    uint32_t streamId;
    uint32_t downloadbyte_cnt;
    

int save_bin_params(uint32_t bin_addr,uint32_t size)
{
		MyFLASH_ErasePage(BIN_PARAMS); // 整页擦除

		MyFLASH_ProgramWord(BIN_PARAMS , bin_addr);

		MyFLASH_ProgramWord(BIN_PARAMS+4, size);

		return 0;
		
}

int read_bin_params(uint32_t *bin_addr,uint32_t *size)
{

		*bin_addr=MyFLASH_ReadWord(BIN_PARAMS );

		*size=MyFLASH_ReadWord(BIN_PARAMS+4);

		return 0;
}
extern int re;
// 1. 获取当前版本号
int OTA_Get_Version(uint8_t *data,int len)
{
    uint8_t retries = 0;
		save_bms_ota_status();
    while (retries < OTA_RETRY_LIMIT)
    {			
        if (Send_Command(CMD_GET_VERSION, data, len,1500) == 0)
        {
						
            return 0; // 成功获取版本信息
        }
        retries++;
        delay_ms(OTA_WAIT_INTERVAL); // 等待响应
    }
			MyFLASH_ErasePage(USER_DATA);
re=0;
    return -1; // 获取版本失败
}


// 2. 检查升级状态
int OTA_Check_State()
{
		uint8_t data[1]={0};
    uint8_t retries = 0;
    while (retries < OTA_RETRY_LIMIT)
    {
        if (Send_Command(CMD_CHECK_STATE, data, 1,1500) == 0)
        {
            return 0; // MCU 准备就绪
        }
        retries++;
        delay_ms(OTA_WAIT_INTERVAL);
    }
    return -1; // 未就绪
}

// 3. 开始升级（擦除Flash）
int OTA_Start_Update()
{
uint8_t data[1]={0};
    uint8_t retries = 0;
    while (retries < OTA_RETRY_LIMIT)
    {
        if (Send_Command(CMD_UPDATE_START, data, 0,1500) == 0)
        {
            return 0; // 成功启动升级
        }
        retries++;
        delay_ms(OTA_WAIT_INTERVAL);
    }
    return -1; // 启动失败
}

// 4. 传输升级数据
int OTA_Send_Data(uint8_t *data, uint8_t data_len, uint16_t packet_id)
{
    uint8_t frame_data[130]; // 128 bytes + 2 byte PID
    frame_data[0] = (packet_id >> 8) & 0xFF;
    frame_data[1] = packet_id & 0xFF;

    // 填充数据并补0xFF至128字节
    for (int i = 0; i < data_len; i++)
    {
        frame_data[i + 2] = data[i];
    }
    for (int i = data_len + 2; i < 130; i++)
    {
        frame_data[i] = 0xFF;
    }

    uint8_t retries = 0;
    while (retries < OTA_RETRY_LIMIT)
    {
        if (Send_Command(CMD_UPDATE_DATA, frame_data, 130,200) == 0) //Send_Command_Without_Recv
        {
            return 0; // 数据包发送成功
        }
        retries++;
        delay_ms(OTA_WAIT_INTERVAL);
    }
    return -1; // 数据包发送失败
}

// 5. 校验CRC
int OTA_Check_CRC(uint16_t expected_crc)
{
uint8_t data[1]={0};
    uint8_t retries = 0;
    while (retries < OTA_RETRY_LIMIT)
    {
        if (Send_Command_Without_Recv(CMD_CHECK_CRC, data, 0,500) == 0)
        {
            // 比较返回的CRC值
            uint8_t cmd, status, data[2], data_len;
            if (Receive_Frame(&cmd, &status, data, &data_len) == 0 && status == OTA_SUCCESS)
            {
                uint16_t received_crc = (data[0] << 8) | data[1];
								printf("expected_crc:0x%x  BMS crc:0x%x\r\n",expected_crc,received_crc);

                return (received_crc == expected_crc) ? 0 : -1;
            }
        }
        retries++;
        delay_ms(OTA_WAIT_INTERVAL);
    }
    return -1;
}

// 6. 重置数据包
int OTA_Reset_Data()
{
		uint8_t data[1]={0};
    uint8_t retries = 0;
    while (retries < OTA_RETRY_LIMIT)
    {
        if (Send_Command(CMD_RESET_DATA, data, 0,1500) == 0)
        {
            return 0; // 成功重置
        }
        retries++;
        delay_ms(OTA_WAIT_INTERVAL);
    }
    return -1; // 重置失败
}

// 7. 写入Flash
int OTA_Write_To_Flash()
{
uint8_t data[1]={0};
    uint8_t retries = 0;
    while (retries < OTA_RETRY_LIMIT)
    {
        if (Send_Command(CMD_WRITE_TO_FLASH, data, 0,500) == 0)
        {
            return 0; // 写入成功
        }
        retries++;
        delay_ms(OTA_WAIT_INTERVAL);
    }
    return -1; // 写入失败
}

// 8. 完成升级
int OTA_End_Update()
{
		uint8_t data[1]={0};
    uint8_t retries = 0;
		clear_bms_ota_status();//清除升级标志位

    while (retries < OTA_RETRY_LIMIT)
    {
        if (Send_Command(CMD_UPDATE_END, data, 0,1500) == 0)
        {
						
            return 0; // 升级完成
        }
        retries++;
        delay_ms(OTA_WAIT_INTERVAL);
    }
    return -1; // 升级失败
}

//CRC-16/CCITT-FALSE
uint16_t Calculate_CRC(const uint8_t *data, uint32_t length, uint16_t crc) {
    for (uint32_t i = 0; i < length; i++) {
        crc ^= (uint16_t)(data[i] << 8);
        for (uint8_t j = 0; j < 8; j++) {
            crc = (crc & 0x8000) ? (crc << 1) ^ 0x1021 : (crc << 1);
        }
    }
    return crc;
}


// 发送初始数据包（PID0）以告知BMS总数据长度和块数
int OTA_Send_Initial_Packet(uint16_t packet_id,uint16_t total_packets, uint32_t total_data_len) {
    uint8_t frame_data[8];

    frame_data[0] = (packet_id >> 8) & 0xFF;  // PACK_H
    frame_data[1] = packet_id & 0xFF;          // PACK_L

    // 设置PID0
    frame_data[2] = (total_packets >> 8) & 0xFF;  // PACK_H
    frame_data[3] = total_packets & 0xFF;          // PACK_L

    // 设置DATA_NUM为总的数据长度（4字节）
    frame_data[4] = (total_data_len >> 24) & 0xFF;
    frame_data[5] = (total_data_len >> 16) & 0xFF;
    frame_data[6] = (total_data_len >> 8) & 0xFF;
    frame_data[7] = total_data_len & 0xFF;


     if (Send_Command(CMD_UPDATE_DATA, frame_data, sizeof(frame_data),1500) != 0)
			{
					return -1; // 数据包发送失败
			}


    return 0;  // 初始数据包发送成功
}

int MyFLASH_ReadVersion(uint32_t addr, char *version, uint32_t max_len);
int readVersionAndPublish(uint32_t version_flash_addr);
char AliIot_DevDate_publish_int(char *attr, int value);
int BMS_OTA_Upgrade_Process(uint32_t bin_offset, uint32_t ota_data_size) {
    if (OTA_Check_State() != 0) {
        printf("OTA_Check_State failed\r\n");
delay_ms(500);
OTAresult=2;
send_to_Aliyun11();
OTAresult=3;
delay_ms(500);
delay_ms(500);
OTAresultNOW=2;
send_to_Aliyun22();
OTAresultNOW=0;
delay_ms(500);
        return -2; // BMS未就绪
    }
    printf("OTA_Check_State success\r\n");

    if (OTA_Start_Update() != 0) {
        printf("OTA_Start_Update failed\r\n");
delay_ms(500);
OTAresult=2;
send_to_Aliyun11();
OTAresult=3;
delay_ms(500);
delay_ms(500);
OTAresultNOW=2;
send_to_Aliyun22();
OTAresultNOW=0;
delay_ms(500);
        return -3; // 启动升级失败
    }
    printf("OTA_Start_Update success\r\n");

    uint16_t packet_id = 0;
    uint16_t crc = 0xFFFF; // 初始化CRC值

		uint16_t total_packs = ((ota_data_size + 1023) / 1024) * 8; //必须是8的倍数


    printf("total_packs=%d\r\n", total_packs);

    if (OTA_Send_Initial_Packet(packet_id, total_packs, ota_data_size) != 0) {
        printf("OTA_Send_Initial_Packet failed\r\n");
delay_ms(500);
OTAresult=2;
send_to_Aliyun11();
OTAresult=3;
delay_ms(500);
delay_ms(500);
OTAresultNOW=2;
send_to_Aliyun22();
OTAresultNOW=0;
delay_ms(500);
        return -4; // 启动升级失败
    }
    printf("OTA_Send_Initial_Packet success\r\n");

    packet_id++;

    for (uint32_t i = 0; i < ota_data_size; i += 1024) {
        uint32_t remaining = ota_data_size - i;
        uint32_t chunk_size = (remaining >= 1024) ? 1024 : remaining;
        uint8_t flash_buff[128] = {0}; // 用于存储每个128字节的数据帧

        // 发送每个1KB分段的数据，每个分段包含8个128字节的数据帧
        for (uint32_t j = 0; j < 1024; j += 128) {
            uint8_t data_len = (j < chunk_size) ? ((chunk_size - j >= 128) ? 128 : (chunk_size - j)) : 0;
            // 读取或填充数据
            if (data_len > 0) {
                for (uint8_t k = 0; k < data_len; k++) {
#ifdef USE_W25Q64
    // 如果定义了 USE_W25Q64，就使用 W25Q64_ReadData 来读取数据
    W25Q64_ReadData(REPO_ADDRESS + bin_offset + i + j, flash_buff, data_len);
#else
    // 如果没有定义 USE_W25Q64，就使用 MyFLASH_ReadByte 来读取数据
    
        flash_buff[k] = MyFLASH_ReadByte(START_ADDRESS + bin_offset + i + j + k);
    
#endif

                }
            }

            // 填充0xFF
            for (int remain = data_len; remain < 128; remain++) {
                flash_buff[remain] = 0xFF;
            }

            // 发送128字节的数据帧
            if (OTA_Send_Data(flash_buff, 128, packet_id++) != 0) {
                printf("Data transmission failed at packet ID %d\r\n", packet_id - 1);
delay_ms(500);
OTAresult=2;
send_to_Aliyun11();
OTAresult=3;
delay_ms(500);
delay_ms(500);
OTAresultNOW=2;
send_to_Aliyun22();
OTAresultNOW=0;
delay_ms(500);
                return -4; // 数据传输失败
            }

            // 更新CRC值
            crc = Calculate_CRC(flash_buff, 128, crc);
        }

        printf("1k CRC=0x%0x\r\n", crc);
        // 检查BMS的CRC
        if (OTA_Check_CRC(crc) != 0) {
            // 如果CRC校验失败，重置当前1KB数据并重新传输
            if (OTA_Reset_Data() != 0) {
delay_ms(500);
OTAresult=2;
send_to_Aliyun11();
OTAresult=3;
delay_ms(500);
delay_ms(500);
OTAresultNOW=2;
send_to_Aliyun22();
OTAresultNOW=0;
delay_ms(500);
return -5;
}
            i -= 1024;                    // 重传该1KB数据段
            packet_id -= (chunk_size / 128); // 重置 packet_id，使其指向当前1KB数据包的第一个分包
            crc = 0xFFFF;                 // 重置 CRC
            continue;
        }

        // 将1KB数据写入BMS的Flash
        if (OTA_Write_To_Flash() != 0) {
            printf("Flash write failed at 1KB segment starting at address 0x%X\r\n", START_ADDRESS + bin_offset + i);
delay_ms(500);
OTAresult=2;
send_to_Aliyun11();
OTAresult=3;
delay_ms(500);
delay_ms(500);
OTAresultNOW=2;
send_to_Aliyun22();
OTAresultNOW=0;
delay_ms(500);
            return -6; // 写入失败
        }

        // 重置 CRC 为初始值以准备计算下一个 1KB 数据块
        crc = 0xFFFF;
    }
OTAresult=1;
send_to_Aliyun11();
OTAresult=3;
delay_ms(1000);
OTAresultNOW=1;
send_to_Aliyun22();
OTAresultNOW=0;
delay_ms(500);
    // 完成OTA升级
delay_ms(2000);
    // 调用 readVersionAndPublish 函数，读取闪存中的 version 并发布

			readVersionAndPublish(VERSION_DATA);
delay_ms(2000);
delay_ms(2000);
delay_ms(2000);
    // 完成OTA升级
    if (OTA_End_Update() != 0) {
        printf("OTA_End_Update failed\r\n");
delay_ms(500);
OTAresultNOW=2;
send_to_Aliyun22();
OTAresultNOW=0;
delay_ms(500);
        return -7;
    }


    printf("OTA upgrade completed successfully.\r\n");
    return 0; // 成功完成升级
}
int MyFLASH_ReadVersion(uint32_t addr, char *version, uint32_t max_len)
{
    uint16_t halfWord;
    uint32_t i = 0;

    // 读取闪存中的每个半字直到遇到 null 字符（0x00）
    while (i < max_len - 1)  // 最多读取 max_len - 1 字符
    {
        halfWord = MyFLASH_ReadHalfWord(addr);  // 读取一个半字（16 位）

        // 将高字节和低字节转回字符
        uint8_t highByte = (halfWord >> 8);  // 高字节
        uint8_t lowByte = (halfWord & 0xFF);  // 低字节

        // 输出高字节和低字节的值

        version[i] = (char)highByte;  // 存储高字节
        if (version[i] == '\0') {
            break;  // 如果遇到 null 终止符，结束读取
        }
        i++;

        version[i] = (char)lowByte;  // 存储低字节
        if (version[i] == '\0') {
            break;  // 如果遇到 null 终止符，结束读取
        }
        i++;

        addr += sizeof(uint16_t);  // 移动到下一个半字
    }

    version[i] = '\0';  // 确保字符串以 null 结尾
    return 0;  
}
int readVersionAndPublish(uint32_t version_flash_addr)
{
    char version[64];  // 用于存储读取的 version 字符串
    // 从闪存中读取 version 字符串
    if (MyFLASH_ReadVersion(version_flash_addr, version, sizeof(version)) != 0) {
        // 读取失败的处理
        return -1;
    }

 AliIot_DevDate_PubVersion(version);  // 返回值表示是否成功
    return 0;
}
int readVersionAndPublish_TX(uint32_t version_flash_addr)
{
    char version[64];  // 用于存储读取的 version 字符串
    // 从闪存中读取 version 字符串
    if (MyFLASH_ReadVersion(version_flash_addr, version, sizeof(version)) != 0) {
        // 读取失败的处理
        return -1;
    }

AliIot_DevDate_PubVersion_TX(version);  // 返回值表示是否成功
    return 0;
}
extern char BMSsoftwareVersion[100];
void enter_bms_OTA_cmd()
{
		BMSsoftwareVersion[0]=0x32;
		BMSsoftwareVersion[0]=0x00;
		BMSsoftwareVersion[0]=0x00;
		OTA_Get_Version((uint8_t *)BMSsoftwareVersion,strlen(BMSsoftwareVersion));//进入OTA的命令
}
