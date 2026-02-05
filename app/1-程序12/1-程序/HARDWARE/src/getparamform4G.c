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
#include "MyFLASH.h"
extern int port_num;

void UART3_send_byte(char data)
{
    while (USART_GetFlagStatus(USART3, USART_FLAG_TXE) == RESET)
        ;
    USART_SendData(USART3, data);
}

void Uart3_SendStr(char *SendBuf) // 串口3打印数据
{
    while (*SendBuf)
    {
        while ((USART3->SR & 0X40) == 0)
            ; // 等待发送完成
        USART3->DR = (u8)*SendBuf;
        SendBuf++;
    }
}
void usart3_send(char *c,uint32_t cnt)
{
	usart1_send(c, cnt);//打印日志
	
	while(cnt--)
	{
		USART_SendData(USART3, *c++);
		while(USART_GetFlagStatus(USART3, USART_FLAG_TXE) == RESET );
	}
}
void usart1_send(char *c,uint32_t cnt)
{
	USART_SendData(USART1, *c++);
	while(USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET );
}

char ICCID[32] = {0};
char IMEI[32] = {0};
char GPS[64] = {0};
char Time[20];

int GetParamFormICCID(void)
{
    Get_ICCID();
    return 0;
}
int GetParamFormTime(void)
{
    Get_Time();
    return 0;
}
int GetParamFormIMEI(void)
{
    Get_IMEI();
    return 0;
}

int GetParamFormGPS(void)
{
    Get_GNSSRMA();
    return 0;
}


int preheating=2;
int restart=0;
int coerce=0;
int OTA_Flag=0;
int shutdown=0;
int power=0;
int Reserveheatingtime=0;
int reseton=0;
int refresh=0;
int TXOTA=0;
int re=0;
int LOCK=0;
int UNLOCK=0;
const char *threshold_string[]= {
    "preheating",
    "restart",
		"coerce",
		"OTA",
		"Shutdown",
		"power",
		"Reserveheatingtime",
"reseton",
"refresh",
"TXOTA",
"LOCK",
"UNLOCK"
};

char Pre_str[]="{\"method\":\"thing.service.property.set\"";

int preheat(void);
void CommandAnalyse(const char *RECS)
{
    u8 split_str[10];
    u8 n=0;

    if(strncmp(RECS,Pre_str,strlen(Pre_str))==0)
    {
        uint8_t i=0;

        while(RECS[i++] != '\0')
        {
            if(strncmp((RECS+i),threshold_string[0],strlen(threshold_string[0]))==0)
            {

                while(RECS[i++] != ':');
                while(RECS[i] != '}')
                {
                    split_str[n++]=RECS[i++];
                }
                split_str[n]='\0';

                preheating=atoi((const char*)split_str);

                port_num=1;
                printf("preheating:%d\r\n",preheating);
								
            }
            else if(strncmp((RECS+i),threshold_string[1],strlen(threshold_string[1]))==0)
            {
                while(RECS[i++] != ':');
                while(RECS[i] != '}')
                {
                    split_str[n++]=RECS[i++];
                }
                split_str[n]='\0';
                restart=atoi((const char*)split_str);
                                port_num=1;
                printf("restart:%d\r\n",restart);
								
            }
						else if(strncmp((RECS+i),threshold_string[2],strlen(threshold_string[2]))==0)
            {
                while(RECS[i++] != ':');
                while(RECS[i] != '}')
                {
                    split_str[n++]=RECS[i++];
                }
                split_str[n]='\0';
                coerce=atoi((const char*)split_str);
                                port_num=1;
                printf("coerce:%d\r\n",coerce);
								
            }
						else if(strncmp((RECS+i),threshold_string[3],strlen(threshold_string[3]))==0)
            {
                while(RECS[i++] != ':');
                while(RECS[i] != '}')
                {
                    split_str[n++]=RECS[i++];
                }
                split_str[n]='\0';
                OTA_Flag=atoi((const char*)split_str);
								re=1;
                                port_num=1;
                printf("OTA_Flag:%d\r\n",OTA_Flag);
								
            }
						else if(strncmp((RECS+i),threshold_string[4],strlen(threshold_string[4]))==0)
            {
                while(RECS[i++] != ':');
                while(RECS[i] != '}')
                {
                    split_str[n++]=RECS[i++];
                }
                split_str[n]='\0';
                shutdown=atoi((const char*)split_str);
                                port_num=1;
                printf("Shutdown:%d\r\n",shutdown);
								
            }
						else if(strncmp((RECS+i),threshold_string[5],strlen(threshold_string[5]))==0)
            {
                while(RECS[i++] != ':');
                while(RECS[i] != '}')
                {
                    split_str[n++]=RECS[i++];
                }
                split_str[n]='\0';
                power=atoi((const char*)split_str);
                                port_num=1;
                printf("power:%d\r\n",power);
								
            }
					else if(strncmp((RECS+i),threshold_string[6],strlen(threshold_string[6]))==0)
            {
                while(RECS[i++] != ':');
                while(RECS[i] != '}')
                {
                    split_str[n++]=RECS[i++];
                }
                split_str[n]='\0';
                Reserveheatingtime=atoi((const char*)split_str);
                                port_num=1;
                printf("Reserveheatingtime:%d\r\n",Reserveheatingtime);
								
            }
else if(strncmp((RECS+i),threshold_string[7],strlen(threshold_string[7]))==0)
            {
                while(RECS[i++] != ':');
                while(RECS[i] != '}')
                {
                    split_str[n++]=RECS[i++];
                }
                split_str[n]='\0';
                reseton=atoi((const char*)split_str);
                                port_num=1;
                printf("reseton:%d\r\n",reseton);
								
            }
else if(strncmp((RECS+i),threshold_string[8],strlen(threshold_string[8]))==0)
            {
                while(RECS[i++] != ':');
                while(RECS[i] != '}')
                {
                    split_str[n++]=RECS[i++];
                }
                split_str[n]='\0';
                refresh=atoi((const char*)split_str);
                                port_num=1;
                printf("refresh:%d\r\n",refresh);
								
            }
else if(strncmp((RECS+i),threshold_string[9],strlen(threshold_string[9]))==0)
            {
                while(RECS[i++] != ':');
                while(RECS[i] != '}')
                {
                    split_str[n++]=RECS[i++];
                }
                split_str[n]='\0';
                TXOTA=atoi((const char*)split_str);
                re=1;
                                port_num=1;
                printf("TXOTA:%d\r\n",TXOTA);
								
            }
else if(strncmp((RECS+i),threshold_string[10],strlen(threshold_string[10]))==0)
            {
                while(RECS[i++] != ':');
                while(RECS[i] != '}')
                {
                    split_str[n++]=RECS[i++];
                }
                split_str[n]='\0';
                LOCK=atoi((const char*)split_str);
                re=1;
                                port_num=1;
                printf("LOCK:%d\r\n",LOCK);
								
            }
else if(strncmp((RECS+i),threshold_string[11],strlen(threshold_string[11]))==0)
            {
                while(RECS[i++] != ':');
                while(RECS[i] != '}')
                {
                    split_str[n++]=RECS[i++];
                }
                split_str[n]='\0';
                UNLOCK=atoi((const char*)split_str);
                re=1;
                                port_num=1;
                printf("UNLOCK:%d\r\n",UNLOCK);
								
            }
        }

    }
}

#define TARGET_SEQUENCE "RAD"
#define SEQ_LEN 3
static char rad_buf[SEQ_LEN] = {0};
int RAD_FLAG=0;
void extractDeviceSecret() ;
extern u8 connect_flag;
extern int ssl_count;
extern int DownloadFile_Flag;
extern char DeviceSecret;
#define CACHE_SIZE 512       // 新的缓存区大小
uint8_t USART3_RX_CACHE[CACHE_SIZE];    // 新的缓存区
uint16_t cache_idx = 0;       // 新缓存区的索引
u8 Prefix_cnt=0;
void USART3_IRQHandler(void)                	//串口1中断服务程序
{
    u8 Res;
             
    if(USART_GetITStatus(USART3, USART_IT_RXNE) != RESET)  //接收中断(接收到的数据必须是0x0d 0x0a结尾)
    {
        Res =USART_ReceiveData(USART3);	//读取接收到的数据
//		 USART_SendData(USART1, Res); 
if(DownloadFile_Flag==0)
 {         
        rad_buf[0] = rad_buf[1];
rad_buf[1] = rad_buf[2];
rad_buf[2] = Res;

if (rad_buf[0] == 'R' && rad_buf[1] == 'D' && rad_buf[2] == 'Y') {
port_num=1;
printf("RDY______FLAG");
RAD_FLAG=1;
}}
		if(connect_flag==0)
        {
            if(DownloadFile_Flag==0)
            {		// JSON 数据处理逻辑
                if (Res == '{') 
                {
                    // 如果遇到 `{`，增加嵌套计数
                    if (Prefix_cnt == 0) 
                    {
                        cache_idx = 0;  // 开始接收新的 JSON 对象
                    }
                    Prefix_cnt++;  // 增加嵌套层级
                }

                // 存储接收到的数据
                if (Prefix_cnt > 0) 
                {
                    if (cache_idx < CACHE_SIZE - 1)  // 确保缓存不溢出
                    {
                        USART3_RX_CACHE[cache_idx++] = Res;
                    }
                }

                if (Res == '}') 
                {
                    // 如果遇到 `}`，减少嵌套计数
                    Prefix_cnt--;

                    if (Prefix_cnt == 0)  // 如果嵌套计数为0，表示一个完整的 JSON 对象接收完毕
                    { 
                        // 将接收到的完整 JSON 数据传给 CommandAnalyse
                        if(ssl_count==0){CommandAnalyse((const char *)USART3_RX_CACHE);}
						else {extractDeviceSecret();}
                        // 清空缓存区
                        memset(USART3_RX_CACHE, 0, sizeof(USART3_RX_CACHE));
                        cache_idx = 0;  // 重置缓存区索引
                    }
               
}
  USART3_RX_BUF[USART3_RX_STA++]=Res;

                if(USART3_RX_STA>=USART3_REC_LEN-2) USART3_RX_STA=0;
}

               

            else //正在下载
            {
          #ifdef USE_W25Q64
                W25Q64_PageProgram(REPO_ADDRESS + Upgrade_OTA.downloadbyte_cnt, &Res, 1);//按字节保存在W25Q64
          #else
                static u8 last_Res=0;
                static u8 i=0;
                static u16 write_data=0;
                
                if(Upgrade_OTA.downloadbyte_cnt<WRITE_FLASH_SIZE)
                {
                    i++;
                
                    if(i==2)
                    {
                        write_data=Res<<8|last_Res;
                        MyFLASH_ProgramHalfWord(START_ADDRESS+Upgrade_OTA.downloadbyte_cnt-1,write_data);
                        
                        i=0;
                    }
                    
                    last_Res=Res;
                }
                
          #endif  
                
               Upgrade_OTA.downloadbyte_cnt++;
                
//               USART_SendData(USART1, Res); 
            }

        } else {

            //大括号成对出现
            if(Res=='{') Prefix_cnt++;
            if(Res=='}')Prefix_cnt--;

            if(Prefix_cnt>0||Res=='}')
            {
                USART3_RX_BUF[USART3_RX_STA++]=Res;
                if(USART3_RX_STA>=USART3_REC_LEN-2) USART3_RX_STA=0;
            }

            if(USART3_RX_STA>0&&Prefix_cnt==0) {

#if 1 

                for(int i=0; i<USART3_RX_STA; i++)
                {
                    USART_SendData(USART1, USART3_RX_BUF[i]);
                    while( USART_GetFlagStatus(USART1,USART_FLAG_TC) != SET);
                }

#endif
 
                CommandAnalyse((const char *)USART3_RX_BUF);

                memset(USART3_RX_BUF,0,sizeof(USART3_RX_BUF));

                USART3_RX_STA=0;
            }

        }

    }
    
    if (USART_GetITStatus(USART3, USART_IT_IDLE) != RESET) // 接收模块返回的数据空闲
	{
		Res = USART_ReceiveData(USART3); // 接收模块的数据
	}

    if(USART_GetFlagStatus(USART3, USART_FLAG_ORE) != RESET)
    {

        USART_ClearFlag(USART3,USART_FLAG_ORE);//清除ORE标志位
        USART_ReceiveData(USART3);

    }

}
int device_flag=0;
char deviceSecret[64];
void extractDeviceSecret() {
port_num = 1;

    char* deviceSecretStart = strstr((const char*)USART3_RX_CACHE, "\"deviceSecret\":\"");
    if (deviceSecretStart != NULL) {
        deviceSecretStart += 16;  // ?? "\"deviceSecret\":\""

        // ????????,??? deviceSecret ????
        char* deviceSecretEnd = strstr(deviceSecretStart, "\"");
        if (deviceSecretEnd != NULL) {
            size_t length = deviceSecretEnd - deviceSecretStart;
            strncpy(deviceSecret, deviceSecretStart, length);
            deviceSecret[length] = '\0';  // ??? \0 ?????
            printf("Extracted deviceSecret: %s\n", deviceSecret);  
			MyFLASH_ProgramVersion(DEVICE_DATA, deviceSecret);
			device_flag=1;
	      MyFLASH_ErasePage(CONNECT_DATA);
			MyFLASH_ProgramWord(CONNECT_DATA, 0x12);
        }
    } else {
        printf("deviceSecret not found in the data.\n");
    }
}
