#include "stm32f10x.h"
#include "stm32f10x_tim.h"  // 定时器相关头文件
#include "TPV6823.h"
#include <string.h>
extern int port_num;
// 初始化 GPIO 引脚 PB1（用于喂狗的输出引脚）
void GPIO_Init_PB1(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // 启用 GPIOB 时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    // 配置 PB1 为下拉输入模式
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD;  // 下拉输入
    GPIO_Init(GPIOB, &GPIO_InitStructure);
}
void GPIO_Deinit_PB1(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // 配置 PB1 为浮动输入模式
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;  // 浮动输入
    GPIO_Init(GPIOB, &GPIO_InitStructure);
}
// 初始化定时器 TIM3（用于定时喂狗）
void TIM3_Init(void)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    // 启用 TIM3 时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);

    // 配置定时器时基单元，设置定时器溢出时间
    TIM_TimeBaseStructure.TIM_Period = 999;  // 自动重装载值
    TIM_TimeBaseStructure.TIM_Prescaler = 7199;  // 预分频器值
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);

    // 启用定时器更新中断
    TIM_ITConfig(TIM3, TIM_IT_Update, ENABLE);

    // 配置 NVIC，用于 TIM3 中断
    NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;  // 抢占优先级 0，最高优先级
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;         // 子优先级 0
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    // 启动定时器
    TIM_Cmd(TIM3, ENABLE);
}

// TIM3 中断处理函数
void TIM3_IRQHandler(void)
{
    // 检查是否触发更新中断
    if (TIM_GetITStatus(TIM3, TIM_IT_Update) != RESET)
    {
        // 切换 PB1 的状态
        GPIO_WriteBit(GPIOB, GPIO_Pin_1, (BitAction)(1 - GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_1)));



        // 清除更新中断标志
        TIM_ClearITPendingBit(TIM3, TIM_IT_Update);
    }
}
