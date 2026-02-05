#include "Get_GNSS.h"

extern int port_num;
extern u8 USART3_RX_BUF[USART3_REC_LEN];     //接收缓冲,最大USART_REC_LEN个字节.
extern u16 USART3_RX_STA;
extern u8 connect_flag;

//GPS模块的经纬度数据值
struct 
{
char Latitude[20];//经度原数据
char longitude[20];//纬度源数据
char Latitudess[3];//整数部分
char longitudess[2];
char Latitudedd[7];//小数点部分
char longitudedd[7];
float TrueLatitude;//转换过数据
float Truelongitude;//转换过数据	
char buffer[200];//存储转换的经纬度数据
char data_len[10];	
}LongLatidata; 

extern char ICCID[32];
extern char IMEI[32];
extern char GPS[64];
extern char Time[20];
void  Get_GNSSRMA(void)//获取经纬度信息
{
    char *strx;
    port_num=3;
    connect_flag=0;
    
    printf("AT+QGPSGNMEA=\"RMC\"\r\n"); //获取定位信息
    delay_ms(300);
    strx=strstr((char*)USART3_RX_BUF,(char*)"+QGPSGNMEA:");//是否获取到GPS正确发送
    if(strx)
    {
        Getdata_Change();//解析GPS数据
    }
    Clear_Buffer();
    connect_flag=1;
}

void Uart1_SendStr(const char *SendBuf);
/*************将原始数据解析出经纬度数据*******************/
void Getdata_Change(void)
{
    unsigned char i;
    char *strx;
    char *p;
    char json[]="{lon:%d.%06d:lat:%d.%06d}";
    strx=strstr((const char*)USART3_RX_BUF,(const char*)"A,");//返回N，表明经纬度数据被正确获取了
    if(strx)
    {
        memcpy(LongLatidata.buffer,USART3_RX_BUF,100);
        //		 Uart1_SendStr(LongLatidata.buffer);
        p=strtok(LongLatidata.buffer,",");
        p=strtok(NULL,",");
        p=strtok(NULL,",");
        p=strtok(NULL,",");
        // 	// //  Uart1_SendStr(p);
        memset(LongLatidata.longitude,0,9);
        memcpy(LongLatidata.longitude,p,9);
        Uart1_SendStr(LongLatidata.longitude);
        p=strtok(NULL,",");
        p=strtok(NULL,",");
        memset(LongLatidata.Latitude,0,10);
        memcpy(LongLatidata.Latitude,p,10);
        Uart1_SendStr(LongLatidata.Latitude);
        strx=strstr((const char*)USART3_RX_BUF,(const char*)"E,");//返回E，读取纬度数据11702.5641
        if(strx)
        {
            for(i=0; i<3; i++)
                LongLatidata.Latitudess[i]=LongLatidata.Latitude[i];
            for(i=3; i<10; i++)
                LongLatidata.Latitudedd[i-3]=LongLatidata.Latitude[i];
            LongLatidata.Truelongitude=(LongLatidata.Latitudess[0]-0x30)*100+(LongLatidata.Latitudess[1]-0x30)*10+(LongLatidata.Latitudess[2]-0x30)\
                                       +((LongLatidata.Latitudedd[0]-0x30)*10+(LongLatidata.Latitudedd[1]-0x30)+(float)(LongLatidata.Latitudedd[3]-0x30)/10+\
                                         (float)(LongLatidata.Latitudedd[4]-0x30)/100+(float)(LongLatidata.Latitudedd[5]-0x30)/1000+(float)(LongLatidata.Latitudedd[6]-0x30)/10000)/60.0;//获取完整的数据
            //			///////////////////////////////////////////
            for(i=0; i<2; i++)
                LongLatidata.longitudess[i]=LongLatidata.longitude[i];
            for(i=2; i<9; i++)
                LongLatidata.longitudedd[i-2]=LongLatidata.longitude[i];
            LongLatidata.TrueLatitude=(LongLatidata.longitudess[0]-0x30)*10+(LongLatidata.longitudess[1]-0x30)\
                                      +((LongLatidata.longitudedd[0]-0x30)*10+(LongLatidata.longitudedd[1]-0x30)+(float)(LongLatidata.longitudedd[3]-0x30)/10+\
                                        (float)(LongLatidata.longitudedd[4]-0x30)/100+(float)(LongLatidata.longitudedd[5]-0x30)/1000+(float)(LongLatidata.longitudedd[6]-0x30)/10000)/60.0;//获取完整的数据b
            sprintf(LongLatidata.buffer, json, (unsigned int )LongLatidata.Truelongitude,(unsigned int)((LongLatidata.Truelongitude-(unsigned int )LongLatidata.Truelongitude)*1000000)\
                    ,(unsigned int)LongLatidata.TrueLatitude,(unsigned int)((LongLatidata.TrueLatitude-(unsigned int )LongLatidata.TrueLatitude)*1000000));//浮点型数据转成字符串数据
            
            memcpy(GPS,LongLatidata.buffer,sizeof(GPS));
        }
        else
        {
            LongLatidata.Truelongitude=0;
            LongLatidata.TrueLatitude=0;
        }
        

    }


}


void Get_IMEI(void) // 获取IMEI号的函数
{
    char *strx;
    port_num = 3; // 设置端口号（根据实际情况修改）
    connect_flag = 0;

    printf("AT+GSN\r\n"); // 发送AT+GSN命令请求IMEI号
    delay_ms(300); // 等待响应

    strx = strstr((char*)USART3_RX_BUF, (char*)"OK"); // 检查是否收到“OK”响应
    if (strx)
    {
        char *imei_start = (char*)USART3_RX_BUF; // 从接收缓冲区的开始位置查找
        // 搜索AT命令之后的换行符（如'\n'），它会将IMEI号与命令分隔开
        while (*imei_start != '\n' && imei_start < strx) imei_start++;
        imei_start++; // 移动到下一行，即IMEI号所在的行

        // 从响应中提取IMEI号（假设IMEI号位于"OK"之前的一行）
       // 用于存储IMEI号的缓冲区（15位数字+空终止符）
        
        strncpy(IMEI, imei_start, 15); // 复制15位IMEI号
        IMEI[15]='\0';
        
//        port_num = 1; //串口1打印
//        printf("IMEI: %s\n", IMEI); // 打印或处理IMEI号
    }

    Clear_Buffer(); // 清空接收缓冲区
    connect_flag = 1;
}

void Get_ICCID(void) // 获取ICCID号的函数
{
    char *strx;
    port_num = 3; // 设置端口号（根据实际情况修改）
    connect_flag = 0;

    printf("AT+QCCID\r\n"); // 发送AT+QCCID命令请求ICCID号
    delay_ms(300); // 等待响应

    strx = strstr((char*)USART3_RX_BUF, (char*)"OK"); // 检查是否收到“OK”响应
    if (strx)
    {
        char *iccid_start = (char*)USART3_RX_BUF; // 从接收缓冲区的开始位置查找
        // 搜索ICCID号的开始，即": "之后的部分
        iccid_start = strstr(iccid_start, ": ");
        if (iccid_start != NULL)
        {
            iccid_start += 2; // 移动到ICCID号的起始位置

            // 从响应中提取ICCID号
             // ICCID一般为20位数字，外加一个空终止符
            strncpy(ICCID, iccid_start, 20); // 复制20位ICCID号
            IMEI[20]='\0';
            
//            port_num = 1; //串口1打印
//            printf("ICCID: %s\n", ICCID); // 打印或处理ICCID号
        }
    }

    Clear_Buffer(); // 清空接收缓冲区
    connect_flag = 1;
}

void Get_Time(void) {
    char *strx;
    port_num = 3;
    connect_flag = 0;
    
    printf("AT+QLTS=2\r\n"); // 获取时间信息
    delay_ms(300);
    
    strx = strstr((char*)USART3_RX_BUF, (char*)"+QLTS: ");
    if (strx) {
        // 假设收到的格式是 +QLTS: "2024/11/23,12:20:39+32,0"
        // 现在提取并格式化成 20241123122039 的形式
        
        int year, month, day, hour, minute, second;
        if (sscanf(strx, "+QLTS: \"%d/%d/%d,%d:%d:%d", &year, &month, &day, &hour, &minute, &second) == 6) {
            // 格式化并保存为YYYYMMDDHHMMSS
            snprintf(Time, sizeof(Time), "%04d%02d%02d%02d%02d%02d", year, month, day, hour, minute, second);
//           port_num=1; 
//					printf("Time%s\n", Time);
        } 
    }

    Clear_Buffer();
    connect_flag = 1;
}
