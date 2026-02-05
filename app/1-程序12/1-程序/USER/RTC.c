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

extern int connect_flag;
extern int port_num;
extern int mode_value;


void GPIO_Init_PB4(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    EXTI_InitTypeDef EXTI_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    // 1. 使能 GPIOB 时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    // 2. 配置 PB4 为输入浮动模式
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4;  // 配置 PB4
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;  
    GPIO_Init(GPIOB, &GPIO_InitStructure);  // 初始化 PB4

    // 3. 配置外部中断线 EXTI4
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);  // 使能 AFIO 时钟，用于配置外部中断线

    // 连接 EXTI Line 4 至 GPIOB 引脚
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource4);  

    // 配置 EXTI4 为下降沿触发
    EXTI_InitStructure.EXTI_Line = EXTI_Line4;         // 选择 EXTI4
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt; // 设置为中断模式
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling; // 设置为下降沿触发
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;           // 使能中断线
    EXTI_Init(&EXTI_InitStructure);                      // 初始化 EXTI4

    // 4. 配置 NVIC，允许外部中断
    NVIC_InitStructure.NVIC_IRQChannel = EXTI4_IRQn;  // 配置中断通道为 EXTI4
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;  // 设置抢占优先级
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;  // 设置响应优先级
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;     // 使能中断
    NVIC_Init(&NVIC_InitStructure);                      // 初始化 NVIC

    // 5. 使能外部中断中断服务程序
    // 外部中断触发后会自动调用 EXTI4_IRQHandler 函数
}

void EXTI4_IRQHandler(void)
{
    // 判断是否为 PB4 的中断
    if (EXTI_GetITStatus(EXTI_Line4) != RESET)
   {   
        SystemInit();

//        connect_flag=0;
//        Uart3_SendStr("AT+QSCLK=0\r\n"); //关闭休眠模式
//        delay_ms(300); 
//        Clear_Buffer();
//        Uart3_SendStr("AT+QGPS=1\r\n"); // 对GNSS开机
//        delay_ms(300);
//        Clear_Buffer();
//        Clear_Buffer();
//        connect_flag=1;

        port_num=1;
        printf("RI唤醒");

        // 在这里编写处理代码，比如切换 LED 或处理其他任务
        EXTI_ClearITPendingBit(EXTI_Line4);  // 清除中断挂起位
    }
}

void Disable_EXTI4_Interrupt(void)
{
    EXTI_InitTypeDef EXTI_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    // 禁用 EXTI4 中断
    EXTI_InitStructure.EXTI_Line = EXTI_Line4;
    EXTI_InitStructure.EXTI_LineCmd = DISABLE;
    EXTI_Init(&EXTI_InitStructure);

    // 禁用 NVIC 中断
    NVIC_DisableIRQ(EXTI4_IRQn);
}

void PB3_Output_Low_Init(void) {
    // 使能 GPIOB 时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, ENABLE);
//GPIO_PinRemapConfig(GPIO_Remap_SWJ_Disable, ENABLE);
GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);
    GPIO_InitTypeDef GPIO_InitStruct;
    
    // 配置 PB3 为推挽输出，初始拉低
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_3;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP; // 推挽输出模式
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz; // 输出速度
    GPIO_Init(GPIOB, &GPIO_InitStruct); // 初始化 PB3

    // 将 PB3 输出拉低
    GPIO_ResetBits(GPIOB, GPIO_Pin_3); // 设置 PB3 为低电平
}


void PB3_Output_High_Init(void) {
    // 使能 GPIOB 时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, ENABLE);
//GPIO_PinRemapConfig(GPIO_Remap_SWJ_Disable, ENABLE);
GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);
    GPIO_InitTypeDef GPIO_InitStruct;
    
    // 配置 PB3 为推挽输出，初始拉低
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_3;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP; // 推挽输出模式
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz; // 输出速度
    GPIO_Init(GPIOB, &GPIO_InitStruct); // 初始化 PB3

    // 将 PB3 输出拉高
    GPIO_SetBits(GPIOB, GPIO_Pin_3); 
}
void PB3_Input_Floating_Init(void) {
    // 使能 GPIOB 时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, ENABLE);
//GPIO_PinRemapConfig(GPIO_Remap_SWJ_Disable, ENABLE);
GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);

    GPIO_InitTypeDef GPIO_InitStruct;
    
    // 配置 PB3 为浮空输入
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_3;  // 更改为 PB3
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING; // 浮空输入模式
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz; // 输入速度
    GPIO_Init(GPIOB, &GPIO_InitStruct); // 初始化 PB3
}

// 配置GPIOB的PB8为输入模式并启用外部中断
void Read_PB8_State(void) {
    // 1. 使能GPIOB和AFIO时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, ENABLE);
    
    // 2. 配置PB8为输入模式（上拉输入）
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;  // 上拉输入模式
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
    
    // 3. 配置外部中断连接到PB8
    // 使用SYSCFG将PB8连接到EXTI Line8
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource8);
    
    // 4. 配置EXTI Line8
    EXTI_InitTypeDef EXTI_InitStructure;
    EXTI_InitStructure.EXTI_Line = EXTI_Line8;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt; // 中断模式
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling; // 下降沿触发
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);
    
    // 5. 配置EXTI Line8中断优先级
    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel = EXTI9_5_IRQn; // EXTI Line8在EXTI9_5范围
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x02; // 抢占优先级
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x01; // 子优先级
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

// 中断服务程序：处理PB8的外部中断
void EXTI9_5_IRQHandler(void) {
    // 判断是否是EXTI Line8触发了中断
    if (EXTI_GetITStatus(EXTI_Line8) != RESET) {
        SystemInit();
        
        // 执行中断处理，例如唤醒操作或发送指令
        PB3_Output_Low_Init();
        delay_ms(300); 
        connect_flag = 0; 
        Uart3_SendStr("AT+QSCLK=0\r\n"); //关闭休眠模式
        delay_ms(300); 
        Clear_Buffer();
        Uart3_SendStr("AT+QSCLK?\r\n"); //查询休眠模式状态
        delay_ms(300);
        Clear_Buffer();
        Uart3_SendStr("AT+QGPS=1\r\n"); // 对GNSS开机
        delay_ms(300); 
        Clear_Buffer();
        Uart3_SendStr("AT+QGPS?\r\n"); // 查询GNSS状态
        delay_ms(300);
        Clear_Buffer();
        connect_flag = 1;
        PB3_Output_High_Init(); // 重新配置PB3为浮空输入
        port_num = 1;
        printf("BMS");
        
        // 清除中断标志，准备下一次中断
        EXTI_ClearITPendingBit(EXTI_Line8);
    }
}

// 禁用EXTI8中断
void Disable_EXTI8_Interrupt(void)
{
    EXTI_InitTypeDef EXTI_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    // 禁用EXTI8中断
    EXTI_InitStructure.EXTI_Line = EXTI_Line8;
    EXTI_InitStructure.EXTI_LineCmd = DISABLE;
    EXTI_Init(&EXTI_InitStructure);

    // 禁用NVIC中断
    NVIC_DisableIRQ(EXTI9_5_IRQn);
}


static void RTC_NVIC_Config(void)
{	
  EXTI_InitTypeDef EXTI_InitStructure;  
  NVIC_InitTypeDef NVIC_InitStructure;
  NVIC_InitStructure.NVIC_IRQChannel = RTCAlarm_IRQn;		//RTC闹钟中断
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;	//先占优先级1位
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;	//先占优先级0位
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;		//使能该通道中断
  NVIC_Init(&NVIC_InitStructure);		//根据NVIC_InitStruct中指定的参数初始化外设NVIC寄存器
//  
  //闹钟中断接到第17线外部中断
  EXTI_ClearITPendingBit(EXTI_Line17);
  EXTI_InitStructure.EXTI_Line = EXTI_Line17;
  EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
  EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising;
  EXTI_InitStructure.EXTI_LineCmd = ENABLE;
  EXTI_Init(&EXTI_InitStructure); 

}

//实时时钟配置
//初始化RTC时钟,同时检测时钟是否工作正常
//BKP->DR1用于保存是否第一次配置的设置
//返回1:正常
//其他:错误代码
u8 RTC_Init(void)
{
  //检查是不是第一次配置时钟
  u8 temp=0;
  RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR | RCC_APB1Periph_BKP, ENABLE);	//使能PWR和BKP外设时钟   
  PWR_BackupAccessCmd(ENABLE);	//使能后备寄存器访问  
  if (BKP_ReadBackupRegister(BKP_DR1) != 0x5050)		//从指定的后备寄存器中读出数据:读出了与写入的指定数据不相乎
  {
    BKP_DeInit();	//复位备份区域 	
    //RCC_LSEConfig(RCC_LSE_ON);	//设置外部低速晶振(LSE),使用外设低速晶振
    RCC_LSICmd(ENABLE);//开启内部低速晶振LSI
    //while (RCC_GetFlagStatus(RCC_FLAG_LSERDY) == RESET)	//检查指定的RCC标志位设置与否,等待外部低速晶振就绪
    while (RCC_GetFlagStatus(RCC_FLAG_LSIRDY) == RESET)	//检查指定的RCC标志位设置与否,等待内部低速晶振就绪
    {
      temp++;
      delay_ms(10);
    }
    if(temp>=250)return 0;//初始化时钟失败,晶振有问题	    
    RCC_RTCCLKConfig(RCC_RTCCLKSource_LSI);   //设置RTC时钟(RTCCLK),选择LSI作为RTC时钟
    //RCC_RTCCLKConfig(RCC_RTCCLKSource_LSE);		//设置RTC时钟(RTCCLK),选择LSE作为RTC时钟    
    RCC_RTCCLKCmd(ENABLE);	//使能RTC时钟  
    RTC_WaitForLastTask();	//等待最近一次对RTC寄存器的写操作完成
    RTC_WaitForSynchro();		//等待RTC寄存器同步  
    
    RTC_WaitForLastTask();	//等待最近一次对RTC寄存器的写操作完成
    RTC_EnterConfigMode();/// 允许配置	
    RTC_SetPrescaler(32767); //设置RTC预分频的值
    RTC_WaitForLastTask();	//等待最近一次对RTC寄存器的写操作完成

    RTC_SetCounter(0);    //初始值设定为0s
    RTC_WaitForLastTask();
    
    RTC_ExitConfigMode(); //退出配置模式  
    BKP_WriteBackupRegister(BKP_DR1, 0X5050);	//向指定的后备寄存器中写入用户程序数据
  }
  else//系统继续计时
  {
    PWR_BackupAccessCmd(DISABLE);
    RTC_WaitForSynchro();	//等待最近一次对RTC寄存器的写操作完成
    RTC_WaitForLastTask();	//等待最近一次对RTC寄存器的写操作完成
  }
  RTC_NVIC_Config();//RCT中断分组设置		    				     
  return 1; //ok
}		 				    



//RTC定时闹钟时间设置以及开启
void RTC_Set_Alarm_Time(uint32_t AlarmValue)
{
  if(AlarmValue == 0)
  {
     return;
  }
  EXTI_ClearITPendingBit(EXTI_Line17);
  RTC_ClearFlag(RTC_FLAG_ALR);
  PWR_BackupAccessCmd(ENABLE);
  RTC_EnterConfigMode();	
  RTC_SetAlarm(AlarmValue+RTC_GetCounter());    //闹钟值设定为AlarmValue秒
  RTC_WaitForLastTask();
  RTC_ExitConfigMode();   
  PWR_BackupAccessCmd(DISABLE);
  RTC_NVIC_Config();
  RTC_ITConfig(RTC_IT_ALR, ENABLE);             //使能RTC闹钟中断
}

//RTC闹钟中断
void RTCAlarm_IRQHandler(void)
{
  EXTI_ClearITPendingBit(EXTI_Line17);
  RTC_ClearFlag(RTC_FLAG_ALR);
  SystemInit();//重要，由于停机下对所有时钟关闭，所以唤醒需要重新配置时钟！！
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
printf("定时");


  if(PWR_GetFlagStatus(PWR_FLAG_WU) != RESET)
  {
    PWR_ClearFlag(PWR_FLAG_WU);// 清除唤醒标志
  }
  RTC_ITConfig(RTC_IT_ALR, DISABLE);            //失能RTC闹钟中断
}


//系统进入停机模式
void Sys_Enter_STOPMode(void)
{  
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR, ENABLE);//使能PWR外设时钟
	PWR_EnterSTOPMode(PWR_Regulator_ON, PWR_STOPEntry_WFI);//进入停机模式
}


/***************************************************************************
名    称：MCU_STOP
功    能：MCU进入停机模式，且期间会唤醒进行喂狗，避免看门狗复位
入口参数：
uint32_t Stop_Time  ：停机时间长度（单位：秒）；
uint32_t Wdg_Time   ：休眠期间唤醒喂狗间隔（单位：秒），要小于看门狗复位时间，否则会来不及喂狗导致MCU复位
出口参数：无
说    明：
调用方法：MCU_STOP(300,15);即MCU休眠300S，期间每隔15S喂狗一次
***************************************************************************/
void MCU_STOP(void)
{

  if(RTC_Init())                         //RTC初始化成功
  {
      RTC_Set_Alarm_Time(1200);      //设置唤醒时间
      Sys_Enter_STOPMode();              //系统进入停机模式
    }

}



