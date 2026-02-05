#ifndef __TPV6823_H
#define __TPV6823_H

#include "stm32f10x.h"

// 函数声明
void GPIO_Init_PB1(void);        // 初始化 GPIO PA0 用于喂狗
void TIM3_Init(void);            // 初始化定时器 TIM2
void TIM3_IRQHandler(void);      // 定时器 TIM2 中断处理函数
void GPIO_Deinit_PB1(void);

#endif /* __TPV6823_H */
