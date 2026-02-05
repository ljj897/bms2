#ifndef _GET_PARAMFORM4G_H
#define _GET_PARAMFORM4G_H

#include "stm32f10x.h"
	
void UART3_send_byte(char data);
void Uart3_SendStr(char*SendBuf);

void Clear_Buffer_UART1(void);
void CommandAnalyse(const char *RECS);
 int GetParamForm4G(void);
 void usart3_send(char *c,uint32_t cnt);
void usart1_send(char *c,uint32_t cnt);
#endif
