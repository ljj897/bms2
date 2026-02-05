#ifndef _GET_GNSS_H_
#define _GET_GNSS_H_

#include "EC800M.h"
#include "string.h"
#include "usart3.h"
#include <stdlib.h>
#include <string.h>

void Get_GNSSRMA(void);//获取经纬度信息
void Getdata_Change(void);

void  Get_GNSSRMA(void);
void Get_ICCID(void);
void Get_IMEI(void);
void Get_Time(void);
#endif

