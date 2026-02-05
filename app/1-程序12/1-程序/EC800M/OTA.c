#include "OTA.h"
#include "W25Q64.h"
#include "MyFLASH.h"
#include "addr.h"
#include "md5.h"
#include <stddef.h>
#include "wwdg.h"
void Uart3_SendDATA(u8 *SendBuf, u8 len);
void Uart1_SendStr(const char *SendBuf);

extern int port_num;
extern u8 connect_flag;

OTA_t Upgrade_OTA;



static void Uart3_SendByte(char SendBuf) // 串口1打印数据
{
    while ((USART3->SR & 0X40) == 0)
        ; // 等待发送完成
    USART3->DR = (u8)SendBuf;
}

void EC800M_CreateTCPSokcet(void) // 创建sokcet\042 \"
{
    connect_flag = 0;
    port_num = 3;
    printf("AT+QIOPEN=1,0,\"TCP\",\"101.200.212.234 \",10000,0,1\r\n"); // 这里是需要登陆的IP号码，采用直接吐出模式
    delay_ms(500);
    char *strx = strstr((const char *)USART3_RX_BUF, (const char *)"+QIOPEN: 0,0"); // 检查是否登陆成功
    while (strx == NULL)
    {
        strx = strstr((const char *)USART3_RX_BUF, (const char *)"+QIOPEN: 0,0"); // 检查是否登陆成功
        delay_ms(100);
    }
    delay_ms(500);
    Clear_Buffer();
    connect_flag = 1;
}

// 数据发送函数
void EC800M_TCPSend(uint8_t *data)
{
    connect_flag = 0;
    port_num = 3;

    printf("AT+QISEND=0\r\n");
    delay_ms(100);
    printf("%s", data);
    delay_ms(100);
    Uart3_SendByte((u8)0x1a); // 发送完成函数

    delay_ms(100);
    char *strx = strstr((char *)USART3_RX_BUF, (char *)"SEND OK"); // 是否正确发送
    while (strx == NULL)
    {
        strx = strstr((char *)USART3_RX_BUF, (char *)"SEND OK"); // 是否正确发送
        delay_ms(10);
    }
    delay_ms(100);
    Clear_Buffer();
    connect_flag = 1;
}

int AliIot_DevDate_PubVersion(char *version)
{
    int loop = 0;
    char *strx = NULL;
    connect_flag = 0;
    u8 data_len, datastr[10], send_jason[200];

    sprintf((char *)send_jason, "{\"id\": \"1\",\"params\": {\"version\": \"%s\",\"module\": \"default\"}}", version);

    data_len = strlen((char *)send_jason);

    sprintf((char *)datastr, "%d", data_len);

    port_num = 3;
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", OTA_VERSION_PubTopic, datastr); // 发布消息
    delay_ms(100);
    Uart3_SendDATA((u8 *)send_jason, data_len);

    strx = strstr((const char *)USART3_RX_BUF, (const char *)"+QMTPUBEX: 0,0,0"); // 发布成功   +QMTPUBEX: 0,0,0
    while (strx == NULL)
    {
        loop++;
        if (loop >= 10)
        {
            Uart1_SendStr("QMTPUBEX error\r\n");
            return -1;
        }
        delay_ms(100);
        strx = strstr((const char *)USART3_RX_BUF, (const char *)"+QMTPUBEX: 0,0,0"); // 发布成功   +QMTPUBEX: 0,0,0
    }

    delay_ms(500);
    Clear_Buffer();
    connect_flag = 1;

    return 0;
}
int AliIot_DevDate_PubVersion_TX(char *version)
{
    int loop = 0;
    char *strx = NULL;
    connect_flag = 0;
    u8 data_len, datastr[10], send_jason[200];

    sprintf((char *)send_jason, "{\"id\": \"1\",\"params\": {\"version\": \"%s\",\"module\": \"communica\"}}", version);

    data_len = strlen((char *)send_jason);

    sprintf((char *)datastr, "%d", data_len);

    port_num = 3;
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", OTA_VERSION_PubTopic, datastr); // 发布消息
    delay_ms(100);
    Uart3_SendDATA((u8 *)send_jason, data_len);

    strx = strstr((const char *)USART3_RX_BUF, (const char *)"+QMTPUBEX: 0,0,0"); // 发布成功   +QMTPUBEX: 0,0,0
    while (strx == NULL)
    {
        loop++;
        if (loop >= 10)
        {
            Uart1_SendStr("QMTPUBEX error\r\n");
            return -1;
        }
        delay_ms(100);
        strx = strstr((const char *)USART3_RX_BUF, (const char *)"+QMTPUBEX: 0,0,0"); // 发布成功   +QMTPUBEX: 0,0,0
    }

    delay_ms(500);
    Clear_Buffer();
    connect_flag = 1;

    return 0;
}
void MyFLASH_ProgramVersion(uint32_t addr, const char *version);
int extractValues(const char *input, uint32_t *size, uint32_t *streamId, char *md5, char *soft_ver)
{
    const char *sizePtr = strstr(input, "\"size\":");
    const char *streamIdPtr = strstr(input, "\"streamId\":");
    const char *md5Ptr = strstr(input, "\"md5\":\"");

    const char *version = strstr(input, "\"version\":\"");

    if (sizePtr == NULL)
    {
        return -1;
    }
    sscanf(sizePtr, "\"size\":%d", size);

    if (streamIdPtr == NULL)
    {
        return -1;
    }
    sscanf(streamIdPtr, "\"streamId\":%d", streamId);
    if (md5Ptr == NULL)
    {
        return -1;
    }
    sscanf(md5Ptr, "\"md5\":\"%[^\"]\"", md5);
    if (version == NULL)
    {
        return -1;
    }
    sscanf(version, "\"version\":\"%[^\"]\"", soft_ver);
MyFLASH_ProgramVersion(VERSION_DATA, soft_ver);
    return 0;
}
void MyFLASH_ProgramVersion(uint32_t addr, const char *version)
{    
    // 擦除 version 存储区域
    MyFLASH_ErasePage(addr);

    // 每次两个字符作为一个半字（16 位）写入闪存
    while (*version) 
    {
        // 获取当前字符的 ASCII 值
        uint16_t highByte = (uint8_t)*version;  // 高字节
        version++;

        // 如果没有更多字符，填充低字节为 0
        uint16_t lowByte = (*version) ? (uint8_t)*version : 0x00;  // 低字节

        // 合并成一个 16 位的半字（16 位）
        uint16_t halfWord = (highByte << 8) | lowByte;

        // 写入闪存
        MyFLASH_ProgramHalfWord(addr, halfWord);

        // 移动到下一个 2 字节位置
        addr += sizeof(uint16_t);

        version++;  // 继续处理下一个字符对
    }

    // 结束后填充 null 终止符（0x00），表示字符串结束
    MyFLASH_ProgramHalfWord(addr, 0x00);

}
extern char BMSsoftwareVersion[100];

int AliIot_DevDate_GetFileInfo()
{
    int loop = 0;
    char *strx = NULL;
    connect_flag = 0;
    u8 data_len, datastr[10], send_jason[200];

sprintf((char *)send_jason, "{\"id\": \"2\",\"version\": \"%s\",\"params\": {\"module\": \"default\"},\"method\": \"thing.ota.firmware.get\"}",BMSsoftwareVersion);
    data_len = strlen((char *)send_jason);

    sprintf((char *)datastr, "%d", data_len);

    port_num = 3;
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", OTA_GETINFO_PubTopic, datastr); // 发布消息
    delay_ms(100);
    Uart3_SendDATA((u8 *)send_jason, data_len);

    while (strx == NULL)
    {
        loop++;
        if (loop >= 10)
        {
            Uart1_SendStr("QMTPUBEX error\r\n");
            return -1;
        }
        delay_ms(100);
        strx = strstr((const char *)USART3_RX_BUF, (const char *)"+QMTPUBEX: 0,0,0"); // 发布成功   +QMTPUBEX: 0,0,0
    }

    delay_ms(500);

    int ret = extractValues((const char *)USART3_RX_BUF, &Upgrade_OTA.size, &Upgrade_OTA.streamId, Upgrade_OTA.md5, Upgrade_OTA.softversion);

    port_num = 1;
    if (ret != 0)
    {
        printf("not need upgrade\r\n");

        Clear_Buffer();
        connect_flag = 1;
        return -1;
    }

    printf("file_size:%d streamId:%d md5:%s version:%s \r\n", Upgrade_OTA.size, Upgrade_OTA.streamId, Upgrade_OTA.md5, Upgrade_OTA.softversion);

    Clear_Buffer();
    connect_flag = 1;
    return 0;
}

int DownloadFile_Flag = 0;
char AliIot_DevDate_DownFile(char *version, int streamId, int fileSize)
{
    int loop = 0;
    char *strx = NULL;

    connect_flag = 0;

    u8 data_len, datastr[10], send_jason[200];

    sprintf((char *)send_jason,
            "{\"id\": \"3\", \"version\": \"%s\", \"params\": {\"fileToken\": \"default\", \"fileInfo\": {\"streamId\": %d, \"fileId\": 1}, \"fileBlock\": {\"size\": %d, \"offset\": 0}}}", version, streamId, fileSize);

    data_len = strlen((char *)send_jason);

    sprintf((char *)datastr, "%d", data_len);

    port_num = 3;
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", OTA_Download_PubTopic, datastr); // 发布消息
    delay_ms(100);
    Uart3_SendDATA((u8 *)send_jason, data_len);

    DownloadFile_Flag = 1; // 开始下载

    //	while (strx == NULL)
    //	{
    //		loop++;
    //		if (loop >= 10)
    //		{
    //			Uart1_SendStr("QMTPUBEX error\r\n");
    //			return -1;
    //		}
    //		delay_ms(100);
    //		strx = strstr((const char *)USART3_RX_BUF, (const char *)"+QMTPUBEX: 0,0,0"); // 发布成功   +QMTPUBEX: 0,0,0
    //	}

    //	delay_ms(500);
    //	Clear_Buffer();
    //	connect_flag = 1;
    return 0;
}

void Erase_W25Q64(int Erase_Page)
{
    Uart1_SendStr("W25Q64 start erase flash\r\n");
    // 扇区擦除，FLASH必须先擦再写！！！因为FLASH只能由1写为0
    for (uint8_t i = 0; i < Erase_Page; i++) // i是偏移量，单位是4KB  擦除64K
    {
        W25Q64_SectorErase(REPO_ADDRESS + (i << 12)); // 起始地址加上i左移12位(扇区内地址有12位)得到特定扇区的起始地址
    }

    Uart1_SendStr("W25Q64 start erase success\r\n");
}

int read_from_w25q64(uint32_t byte_cnt, uint32_t bin_offset)
{
    uint32_t byte_total = 0;
    MD5_CTX mdCtx;
    uint8_t md5_buff[1024] = {0};
    uint32_t repoAddr = 0;
    uint8_t halfWord[2] = {0}; // halfWord[0]是低字节，halfWord[1]是高字节

    // 计算要读取的页数和字节数
    uint32_t totalWords = (byte_cnt + 1) / 2;   // 总半字数
    uint32_t pageCount = totalWords / 512;      // 页数
    uint32_t remainingWords = totalWords % 512; // 剩余半字数

    MD5Init(&mdCtx);

    for (uint32_t i = 0; i < pageCount; i++) // i是偏移量，单位是1KB
    {
        repoAddr = REPO_ADDRESS + (i << 10) + bin_offset;
        for (uint16_t j = 0; j < 512; j++) // j是偏移量，单位是2B
        {
            W25Q64_ReadData(repoAddr + (j << 1), halfWord, 2);
            USART_SendData(USART1, halfWord[0]);
            USART_SendData(USART1, halfWord[1]);

            byte_total += 2;

            md5_buff[j * 2] = halfWord[0];
            md5_buff[j * 2 + 1] = halfWord[1];
        }

        MD5Update(&mdCtx, md5_buff, 1024);
    }

    // 处理剩余的字节
    if (remainingWords > 0)
    {
        repoAddr = REPO_ADDRESS + (pageCount << 10) + bin_offset;
        for (uint16_t j = 0; j < remainingWords; j++) // 读取剩余的字节
        {
            W25Q64_ReadData(repoAddr + (j << 1), halfWord, 2);
            USART_SendData(USART1, halfWord[0]);
            USART_SendData(USART1, halfWord[1]);

            byte_total += 2;

            md5_buff[j * 2] = halfWord[0];
            md5_buff[j * 2 + 1] = halfWord[1];
        }

        MD5Update(&mdCtx, md5_buff, remainingWords * 2);
    }

    MD5Final(&mdCtx);
    // 显示结果
    port_num = 1;
    printf("MD5 result: ");
    for (int i = 0; i < 16; i++)
    {
        printf("%02x", mdCtx.digest[i]);
    }

    // 将digest转换为字符串进行比较
    char md5_str[33];
    for (int i = 0; i < 16; i++)
    {
        sprintf(&md5_str[i * 2], "%02x", mdCtx.digest[i]);
    }

    if (strcmp(md5_str, Upgrade_OTA.md5) != 0)
    {
        printf("md5 mapping failed\r\n");
        return -1;
    }

    printf("md5 mapping success\r\n");
    printf("\r\n byte_total:%d \r\n", byte_total);

    return 0;
}

int Read_data_header(uint32_t *start_addr)
{
#define HEADER_LEN 1500
#define HEADER_OFFSET 150 //100
    char data_header[HEADER_LEN] = {0};

#ifdef USE_W25Q64
    W25Q64_ReadData(REPO_ADDRESS + HEADER_OFFSET, data_header, HEADER_LEN); //+100的原因:前面的字符串包含了一个0x00,导致strstr函数失效
#else
    for (int m = 0; m < HEADER_LEN; m++)
    {
        data_header[m] = MyFLASH_ReadByte(START_ADDRESS + HEADER_OFFSET + m);
        USART_SendData(USART1, data_header[m]);
    }
#endif
    delay_ms(100); // 等待数据稳定

    *start_addr = find_bin_offset(data_header, HEADER_OFFSET);

    delay_ms(100); // 等待数据稳定

    if (*start_addr > 0) // 找到起始位置
    {

        return 0;
    }

    return -1;
}

void Erase_UserFlash(int Erase_Page)
{
    // 擦除UserApplication区
    for (uint8_t i = 0; i < Erase_Page; i++) // i是偏移量，单位是1KB
    {
        MyFLASH_ErasePage(START_ADDRESS + (i << 10)); // 起始地址加上i左移10位(页内地址有10位)得到特定页的起始地址
    }
}

int read_from_OnchipFlash(uint32_t byte_cnt, uint32_t bin_offset)
{
    uint32_t byte_total = 0;
    MD5_CTX mdCtx;
    uint8_t md5_buff[1024] = {0};

    uint32_t userAddr = 0;
    uint16_t halfWord = 0;

    // 计算要读取的页数和字节数
    uint32_t totalWords = (byte_cnt + 1) / 2;   // 总半字数
    uint32_t pageCount = totalWords / 512;      // 页数
    uint32_t remainingWords = totalWords % 512; // 剩余半字数

    MD5Init(&mdCtx);

    for (uint32_t i = 0; i < pageCount; i++) // i是偏移量，单位是1KB
    {
        userAddr = START_ADDRESS + (i << 10) + bin_offset;
        for (uint16_t j = 0; j < 512; j++) // j是偏移量，单位是2B
        {
            halfWord = MyFLASH_ReadHalfWord(userAddr + (j << 1));

            byte_total += 2;

            md5_buff[j * 2] = halfWord & 0xff;
            md5_buff[j * 2 + 1] = halfWord >> 8;
        }

        MD5Update(&mdCtx, md5_buff, 1024);
    }

    // 处理剩余的字节
    if (remainingWords > 0)
    {
        userAddr = START_ADDRESS + (pageCount << 10) + bin_offset;
        for (uint16_t j = 0; j < remainingWords; j++) // 读取剩余的字节
        {
            halfWord = MyFLASH_ReadHalfWord(userAddr + (j << 1));

            USART_SendData(USART1, halfWord & 0xff);
            USART_SendData(USART1, halfWord >> 8);

            byte_total += 2;

            md5_buff[j * 2] = halfWord & 0xff;
            md5_buff[j * 2 + 1] = halfWord >> 8;
        }

        MD5Update(&mdCtx, md5_buff, remainingWords * 2);
    }

    MD5Final(&mdCtx);
    // 显示结果
    port_num = 1;
    printf("MD5 result: ");
    for (int i = 0; i < 16; i++)
    {
        printf("%02x", mdCtx.digest[i]);
    }

    // 将digest转换为字符串进行比较
    char md5_str[33];
    for (int i = 0; i < 16; i++)
    {
        sprintf(&md5_str[i * 2], "%02x", mdCtx.digest[i]);
    }

    if (strcmp(md5_str, Upgrade_OTA.md5) != 0)
    {
        printf("md5 mapping failed\r\n");
        return -1;
    }

    printf("md5 mapping success\r\n");
    printf("\r\n byte_total:%d \r\n", byte_total);

    return 0;
}

const char *find_data_start(const char *input)
{
    // 查找 "success"
    const char *success_pos = strstr(input, "success");
    if (success_pos)
    {
        // 查找 "success" 后的第一个 '}' 字符
        const char *bracket_pos = strchr(success_pos, '}');
        if (bracket_pos)
        {
            return bracket_pos + 1; // 返回 '}' 后一个字符的地址
        }
    }
    return NULL; // 未找到
}

uint32_t find_bin_offset(const char *input, uint32_t offset)
{

    const char *data_start = find_data_start(input);
    if (data_start)
    {
        port_num = 1;
        delay_ms(10);
        uint32_t bin_start = (data_start - input) + offset;
        printf("BIN文件开始位置:%ld\r\n", bin_start);
        return bin_start;
    }
    else
    {
        port_num = 1;
        delay_ms(10);
        printf("未找到数据开始位置\r\n");
    }

    return 0;
}

int OTA_Process()
{
    int ret = 0;

    ret = AliIot_DevDate_GetFileInfo();

    if (ret == 0)
    {
#ifdef USE_W25Q64
        Erase_W25Q64(30); // 擦除64K
#else
        Erase_UserFlash(60);
#endif

        AliIot_DevDate_DownFile(Upgrade_OTA.softversion, Upgrade_OTA.streamId, Upgrade_OTA.size);

        for (int i = 0; i < 10; i++)
        {
            port_num = 1;
            printf("downloading  bytes:%u\r\n", Upgrade_OTA.downloadbyte_cnt);
            delay_ms(1000);
        }

        port_num = 1;
        printf("download bytes:%u\r\n", Upgrade_OTA.downloadbyte_cnt);

#ifdef USE_W25Q64

        Read_data_header(&Upgrade_OTA.bin_addr);

        port_num = 1;
        delay_ms(10);
        printf("bin size:%d %d %d\r\n", Upgrade_OTA.size, Upgrade_OTA.streamId, Upgrade_OTA.bin_addr);
				int save_bin_params(uint32_t bin_addr,uint32_t size);
				save_bin_params(Upgrade_OTA.bin_addr,Upgrade_OTA.size);//保存bin文件参数到flash
//        ret = read_from_OnchipFlash(Upgrade_OTA.size, Upgrade_OTA.bin_addr);
        ret = read_from_w25q64(Upgrade_OTA.size, Upgrade_OTA.bin_addr);

#else
        Read_data_header(&Upgrade_OTA.bin_addr);
        port_num = 1;
        delay_ms(10);
        printf("bin size:%d %d %d\r\n", Upgrade_OTA.size, Upgrade_OTA.streamId, Upgrade_OTA.bin_addr);

				int save_bin_params(uint32_t bin_addr,uint32_t size);
				save_bin_params(Upgrade_OTA.bin_addr,Upgrade_OTA.size);//保存bin文件参数到flash

        ret = read_from_OnchipFlash(Upgrade_OTA.size, Upgrade_OTA.bin_addr);
#endif

        connect_flag = 0;
        DownloadFile_Flag = 0;


    }

    connect_flag = 0;
    DownloadFile_Flag = 0;
    
    return ret;
}
int TX_OTA_Process()
{
    int ret = 0;

    ret = TX_AliIot_DevDate_GetFileInfo();
    if (ret == 0)
    {
#ifdef USE_W25Q64
        Erase_W25Q64(30); // 擦除64K
#else
        Erase_UserFlash(60);
#endif

        TX_AliIot_DevDate_DownFile(Upgrade_OTA.softversion, Upgrade_OTA.streamId, Upgrade_OTA.size);

        for (int i = 0; i < 10; i++)
        {
            port_num = 1;
            printf("downloading  bytes:%u\r\n", Upgrade_OTA.downloadbyte_cnt);
            delay_ms(1000);
        }

        port_num = 1;
        printf("download bytes:%u\r\n", Upgrade_OTA.downloadbyte_cnt);

#ifdef USE_W25Q64

        Read_data_header(&Upgrade_OTA.bin_addr);

        port_num = 1;
        delay_ms(10);
        printf("bin size:%d %d %d\r\n", Upgrade_OTA.size, Upgrade_OTA.streamId, Upgrade_OTA.bin_addr);
				int save_bin_params(uint32_t bin_addr,uint32_t size);
				save_bin_params(Upgrade_OTA.bin_addr,Upgrade_OTA.size);//保存bin文件参数到flash
//        ret = read_from_OnchipFlash(Upgrade_OTA.size, Upgrade_OTA.bin_addr);
        ret = read_from_w25q64(Upgrade_OTA.size, Upgrade_OTA.bin_addr);

#else
        Read_data_header(&Upgrade_OTA.bin_addr);
        port_num = 1;
        delay_ms(10);
        printf("bin size:%d %d %d\r\n", Upgrade_OTA.size, Upgrade_OTA.streamId, Upgrade_OTA.bin_addr);

				int save_bin_params(uint32_t bin_addr,uint32_t size);
				save_bin_params(Upgrade_OTA.bin_addr,Upgrade_OTA.size);//保存bin文件参数到flash

        ret = read_from_OnchipFlash(Upgrade_OTA.size, Upgrade_OTA.bin_addr);
#endif

        connect_flag = 0;
        DownloadFile_Flag = 0;

    }

    connect_flag = 0;
    DownloadFile_Flag = 0;
    
    return ret;
}
int TX_AliIot_DevDate_GetFileInfo()
{
    int loop = 0;
    char *strx = NULL;
    connect_flag = 0;
    u8 data_len, datastr[10], send_jason[200];
char TXVersion[] = "1.0";  // 设置 TXVersion 为 "1.0"
sprintf((char *)send_jason, "{\"id\": \"2\",\"version\": \"%s\",\"params\": {\"module\": \"communica\"},\"method\": \"thing.ota.firmware.get\"}",TXVersion);
    data_len = strlen((char *)send_jason);

    sprintf((char *)datastr, "%d", data_len);

    port_num = 3;
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", OTA_GETINFO_PubTopic, datastr); // 发布消息
    delay_ms(100);
    Uart3_SendDATA((u8 *)send_jason, data_len);

    while (strx == NULL)
    {
        loop++;
        if (loop >= 10)
        {
            Uart1_SendStr("QMTPUBEX error\r\n");
            return -1;
        }
        delay_ms(100);
        strx = strstr((const char *)USART3_RX_BUF, (const char *)"+QMTPUBEX: 0,0,0"); // 发布成功   +QMTPUBEX: 0,0,0
    }

    delay_ms(500);

    int ret = extractValues((const char *)USART3_RX_BUF, &Upgrade_OTA.size, &Upgrade_OTA.streamId, Upgrade_OTA.md5, Upgrade_OTA.softversion);

    port_num = 1;
    if (ret != 0)
    {
        printf("not need upgrade\r\n");

        Clear_Buffer();
        connect_flag = 1;
        return -1;
    }

    printf("file_size:%d streamId:%d md5:%s version:%s \r\n", Upgrade_OTA.size, Upgrade_OTA.streamId, Upgrade_OTA.md5, Upgrade_OTA.softversion);

    Clear_Buffer();
    connect_flag = 1;
    return 0;
}

char TX_AliIot_DevDate_DownFile(char *version, int streamId, int fileSize)
{
    int loop = 0;
    char *strx = NULL;

    connect_flag = 0;

    u8 data_len, datastr[10], send_jason[200];

    sprintf((char *)send_jason,
            "{\"id\": \"3\", \"version\": \"%s\", \"params\": {\"fileToken\": \"communica\", \"fileInfo\": {\"streamId\": %d, \"fileId\": 1}, \"fileBlock\": {\"size\": %d, \"offset\": 0}}}", version, streamId, fileSize);

    data_len = strlen((char *)send_jason);

    sprintf((char *)datastr, "%d", data_len);

    port_num = 3;
    printf("AT+QMTPUBEX=0,0,0,0,\"%s\",%s\r\n", OTA_Download_PubTopic, datastr); // 发布消息
    delay_ms(100);
    Uart3_SendDATA((u8 *)send_jason, data_len);

    DownloadFile_Flag = 1; // 开始下载

    //	while (strx == NULL)
    //	{
    //		loop++;
    //		if (loop >= 10)
    //		{
    //			Uart1_SendStr("QMTPUBEX error\r\n");
    //			return -1;
    //		}
    //		delay_ms(100);
    //		strx = strstr((const char *)USART3_RX_BUF, (const char *)"+QMTPUBEX: 0,0,0"); // 发布成功   +QMTPUBEX: 0,0,0
    //	}

    //	delay_ms(500);
    //	Clear_Buffer();
    //	connect_flag = 1;
    return 0;
}
