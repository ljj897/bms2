#ifndef __GPIO_H
#define __GPIO_H

#include "stm32f10x.h" // 标准外设库头文件

void alarm_send(void);
void Read_PC13_State(void) ; // 读取PC13状态的函数声明
void Disable_EXTI13_Interrupt(void);
#endif // __GPIO_H

