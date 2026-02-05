#ifndef __OTA_H_
#define __OTA_H_

#include "EC800M.h"
#include "string.h"
#include "usart3.h"

typedef struct _OTA
{   
    uint32_t size;
    uint32_t streamId;
    uint32_t downloadbyte_cnt;
    uint32_t bin_addr;
    char softversion[20];  
    char md5[64]; 
  
}OTA_t;
extern OTA_t Upgrade_OTA;

void EC800M_CreateTCPSokcet(void);
void EC800M_TCPSend(uint8_t *data);
int AliIot_DevDate_PubVersion(char *version);
int AliIot_DevDate_GetFileInfo(void);
char AliIot_DevDate_DownFile(char *version,int streamId,int fileSize); 
int AliIot_DevDate_PubVersion_TX(char *version);

void Erase_W25Q64(int Erase_Page);
int read_from_w25q64(uint32_t byte_cnt,uint32_t bin_offset);

void Erase_UserFlash(int Erase_Page);
int read_from_OnchipFlash(uint32_t byte_cnt,uint32_t bin_offset);

uint32_t find_bin_offset(const char *input,uint32_t offset);
int Read_data_header(uint32_t *start_addr);

int OTA_Process(void);
int TX_OTA_Process(void);
int TX_AliIot_DevDate_GetFileInfo(void);
char TX_AliIot_DevDate_DownFile(char *version, int streamId, int fileSize);
void MyFLASH_ProgramVersion(uint32_t addr, const char *version);
#endif

