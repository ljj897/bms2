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
#include "RTC.h"
#include "mode_command.h"
#include "MyFLASH.h"
#include "TX_OTA.h"
int nowData=1;
void Uart1_SendStr(const char *SendBuf);
void send_to_Aliyun(void);
void send_to_Aliyun2(void);
int GetParamFormICCID(void);
int GetParamFormIMEI(void);
int GetParamFormGPS(void);
int GetParamFormTime(void);
extern int secondflag;
extern int secondflag2;
extern int port_num;
int preheat(void);
extern char *strx;
extern int preheating;
extern int restart;
extern int coerce;
extern int OTA_Flag;
extern int shutdown;
extern int power;
extern int Reserveheatingtime;
extern int reseton;
extern int refresh;
extern int alarm;
extern int OTAresult;
extern u8 connect_flag;
extern int DownloadFile_Flag;
extern int mode_value;
extern uint8_t data_mode;
extern int OTAresultNOW;
extern int secondflag4;
int biaoji=0;
extern int RAD_FLAG;
extern int workMode;
int lo=0;
void Uart3_SendDATA(u8 *SendBuf, u16 len) // 串口3打印数据
{
    u8 i;
    for (i = 0; i < len; i++)
    {
        while ((USART3->SR & 0X40) == 0)
        {
        } // 等待发送完成
        USART3->DR = (u8)SendBuf[i];
    }
}




int main(void)
{


    SystemInit();
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
 


    delay_init();
#ifdef USE_W25Q64//OTA下载固件储存位置是选外置flash还是内置flash
    W25Q64_Init();
#endif
    uart_init(115200);
    uart2_init(9600);
    uart3_init(115200);
    port_num = 1;

    Rs485_Init();
    FIFO_Init(&USART2_fifo);
		GPIO_Init_PB9();
            GPIO_SetBits(GPIOB, GPIO_Pin_9); 
            delay_ms(500);
				    GPIO_ResetBits(GPIOB, GPIO_Pin_9);  
   TIM2_Int_Init(9999,7199);//1S进入一次中断		
//		Read_PB8_State();//初始化BMS唤醒mcu

//uint32_t storedData = MyFLASH_ReadWord(CLOSE_PARAMS);  
//uint32_t storedData2 = MyFLASH_ReadWord(CLOSE_STATE); 
    EC800M_Init();
					GetParamFormIMEI();
	if(MyFLASH_ReadWord(CONNECT_DATA)!=0x12){
    MQTT_Init();
}
	mqtt_init_aly();



//		GPIO_Init_PB4();//初始化4g模块唤醒mcu
//		Disable_EXTI4_Interrupt();//关闭中断只在低功耗打开
//		Read_PB8_State();//初始化BMS唤醒mcu
//		Disable_EXTI8_Interrupt();//关闭中断只在低功耗打开
		PB3_Output_Low_Init();//4g模块DTR
		GetParamFormTime();
		GetParamFormIMEI();
		connect_flag=1;

    BMSOTA_BOOT();
    GPIO_Init_PB1(); // 初始化 GPIO PB1 用于外接看门狗喂狗
//    TIM2_Int_Init(9999,7199);//1S进入一次中断		
IWDG_Init_LongTimeout();
//if(storedData == 0x12) {
//mode_value=2;

//    MyFLASH_ErasePage(CLOSE_PARAMS);
//}

//if(mode_value==5&&storedData2 == 0x34) {
//mode_value=3;
//}
//else{mode_value=0;}
Power();
readBasicInfoStatus();
mode_value=workMode;
port_num=1;
printf("mode=%d",mode_value);

    GetParamFormICCID();
		GetParamFormIMEI();
Power();
		getHardwareVersion();
    getSoftwareVersion(); 
RAD_FLAG=0;
    while (1)

    {  			
if(secondflag4>=1000)	secondflag4=0;

if(RAD_FLAG==1)
{ 
Power();
delay_ms(500);
Restart();
RAD_FLAG=0;}


//					alarm_send();//检查报警
          command();//控制BMS
          connect_mqtt();//检查4g模块是否连接阿里云
					mode0();//模式0
					mode1();//模式1
					mode23();//-9模式23
		
    }
}
