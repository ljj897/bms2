#ifndef _LED_H_
#define _LED_H_
#include "sys.h"

#include "stm32f10x.h"

#define LED0 PCout(13)

void LedInit(void);


#endif


