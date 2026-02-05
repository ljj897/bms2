#include "stm32f10x_wwdg.h"
#include "wwdg.h"
// 初始化 WWDG
void WWDG_Init(u32 prer, u8 window, u8 counter)
{
    // 设置 WWDG 时钟预分频器
    WWDG_SetPrescaler(prer);  // 预分频器值（窗口看门狗时钟）
    
    // 设置 WWDG 窗口值
    WWDG_SetWindowValue(window);  // 设置窗口值

    // 设置 WWDG 计数器的初始值
    WWDG_SetCounter(counter);  // 设置计数器初始值

    // 启用 WWDG，传递计数器值（例如 127）
    WWDG_Enable(counter);
}

// 禁用 WWDG 复位机制
void WWDG_Disable(void)
{
    // 设置 WWDG 计数器最大值 127 和窗口值 127，防止复位
    WWDG_SetCounter(127);  // 将计数器设置为最大值，防止触发复位
    WWDG_SetWindowValue(127);  // 设置窗口值为最大值，禁用窗口检查
}

// 喂狗函数（重载计数器）
void WWDG_Feed(u8 counter)
{
    // 重新加载计数器
    WWDG_SetCounter(counter);  // 重新加载计数器，防止复位
}
