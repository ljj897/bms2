#include "stm32f10x.h" // 标准外设库头文件
#include "stm32f10x.h" // 标准外设库头文件
#include "delay.h"
#include "alarm.h"
#include <stdio.h>
#include "stm32f10x.h"
#include "RTC.h"
#include "led.h"
#include "delay.h"
#include "oled.h"
#include "usart3.h"
#include "usart.h"
#include "timer.h"
#include "fifo.h"
#include "rs485.h"
#include "protocol.h"
#include "getparamform4G.h"
#include "core_cm3.h"
#include "EC800M.h"
#include "alarm.h"
#include "TPV6823.h"
#include "OTA.h"
#include "W25Q64.h"
#include "addr.h"
#include "BMS_OTA.h"
#include "wdgg.h"
#include "wwdg.h"
extern int port_num;
extern int connect_flag;
int alarm=0;
extern int mode_value;

void alarm_send(void) {

    // 定义变量存储PC13的状态
    // 读取PC13引脚的电平状态并赋值
    if (GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_13) == Bit_RESET) {
        alarm = 0;  // PC13低电平，赋值0
    } else {
        alarm = 0;  // PC13高电平，赋值1
    }

}
// 配置GPIOC的PC13为输入模式并启用外部中断
void Read_PC13_State(void) {
    // 1. 使能GPIOC和AFIO时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC | RCC_APB2Periph_AFIO, ENABLE);
    
    // 2. 配置PC13为输入模式（上拉输入）
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;  // 上拉输入模式
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOC, &GPIO_InitStructure);
    
    // 3. 配置外部中断连接到PC13
    // 使用SYSCFG将PC13连接到EXTI Line13
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOC, GPIO_PinSource13);
    
    // 4. 配置EXTI Line13
    EXTI_InitTypeDef EXTI_InitStructure;
    EXTI_InitStructure.EXTI_Line = EXTI_Line13;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt; // 中断模式
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling; // 上升沿和下降沿触发
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);
    
    // 5. 配置EXTI Line13中断优先级
    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel = EXTI15_10_IRQn; // EXTI Line13在EXTI15_10范围
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x02; // 抢占优先级
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x01; // 子优先级
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

// 中断服务程序：处理PC13的上升沿和下降沿
void EXTI15_10_IRQHandler(void) {
    // 判断是否是EXTI Line13触发了中断

    if (EXTI_GetITStatus(EXTI_Line13) != RESET) {
        SystemInit();
PB3_Output_Low_Init();
  delay_ms(300); 
 connect_flag=0; 
		Uart3_SendStr("AT+QSCLK=0\r\n"); //关闭休眠模式
  delay_ms(300); 
  Clear_Buffer();
		Uart3_SendStr("AT+QSCLK?\r\n"); //关闭休眠模式
    delay_ms(300);
		Clear_Buffer();
 Uart3_SendStr("AT+QGPS=1\r\n"); // 对GNSS开机
  delay_ms(300); 
  Clear_Buffer();
		Uart3_SendStr("AT+QGPS?\r\n"); //关闭休眠模式
    delay_ms(300);
		Clear_Buffer();
connect_flag=1;
PB3_Output_High_Init();
port_num=1;
printf("报警");
        // 清除中断标志，准备下一次中断
        EXTI_ClearITPendingBit(EXTI_Line13);
    }
}
void Disable_EXTI13_Interrupt(void)
{
    EXTI_InitTypeDef EXTI_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    // 禁用 EXTI13 中断
    EXTI_InitStructure.EXTI_Line = EXTI_Line13;
    EXTI_InitStructure.EXTI_LineCmd = DISABLE;
    EXTI_Init(&EXTI_InitStructure);

    // 禁用 NVIC 中断
    NVIC_DisableIRQ(EXTI15_10_IRQn);
}
