#ifndef _PROTOCOL_H
#define _PROTOCOL_H

#include "stm32f10x.h"

extern char BMSsoftwareVersion[100];

int readBasicInfoStatus(void);
int readCellVoltages(void);
int getHardwareVersion(void);
int getSoftwareVersion(void);
int on_Preheat(void);
int off_Preheat(void);
int prePreheat(int time);
int Restart(void);
int Coerce(void);
int Shutdown(void);
int Power(void);
int sleep(void);
int Power2(void);
int LOCK1(void);
int UNLOCK1(void);
void send_to_Aliyun11(void);
void send_to_Aliyun12(void);
void send_to_Aliyun13(void);
void send_to_Aliyun14(void);
void send_to_Aliyun1(void);
void send_to_Aliyun2(void);
void send_to_Aliyun20(void);
void send_to_Aliyun22(void);
void send_to_Aliyun23(void);
void send_to_Aliyun24(void);
void GPIO_Init_PB9(void);
#endif
