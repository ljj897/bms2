#ifndef __MCU_SLEEP_H
#define __MCU_SLEEP_H

#include "stm32f10x.h"

// Function declarations
void GPIO_Init_PB4(void);               
void EXTI4_IRQHandler(void);            
void Disable_EXTI4_Interrupt(void);     
void PB3_Output_Low_Init(void); 
void PB3_Output_High_Init(void);
void Disable_EXTI8_Interrupt(void);
void PB3_Input_Floating_Init(void);
void Read_PB8_State(void);   
void RTC_NVIC_Config(void);
u8 RTC_Init(void);
void RTC_Set_Alarm_Time(uint32_t AlarmValue);
void RTCAlarm_IRQHandler(void);
void Sys_Enter_STOPMode(void);
void MCU_STOP(void);



#endif // __MCU_SLEEP_H
