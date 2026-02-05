#ifndef __WDGG_H
#define __WDGG_H

#include "stm32f10x_wwdg.h"  // 引入 STM32 的 WWDG 驱动库



// 禁用 WWDG
void IWDG_Init_LongTimeout(void);

// 喂狗函数（重新加载计数器）
void IWDG_Feed(void);

#endif  /* __WDGG_H */
