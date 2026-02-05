#include "wdgg.h"
#include "stm32f10x_iwdg.h"

void IWDG_Init_LongTimeout(void) 
{
    // 使能对 IWDG_PR 和 IWDG_RLR 的写操作
    IWDG_WriteAccessCmd(IWDG_WriteAccess_Enable);

    // 设置 IWDG 预分频器值：64
    IWDG_SetPrescaler(IWDG_Prescaler_256);

    // 设置 IWDG 重装载值：585
    IWDG_SetReload(65500);
    // 重装载计数器，以便它从设定的值开始计数
    IWDG_ReloadCounter();

    // 使能 IWDG
    IWDG_Enable();
}

// 喂狗函数
void IWDG_Feed(void)
{
    // 重装载 IWDG 计数器
    IWDG_ReloadCounter();
}
