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
#include "TX_OTA.h"

void Uart1_SendStr(const char *SendBuf);
void send_to_Aliyun(void);
void send_to_Aliyun2(void);
int GetParamFormICCID(void);
int GetParamFormIMEI(void);
int GetParamFormGPS(void);
int GetParamFormTime(void);
extern int secondflag;
extern int secondflag3;
extern int secondflag5;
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
extern int TXOTA;
extern int OTAresult;
extern u8 connect_flag;
extern int DownloadFile_Flag;
extern int mode_value;
extern uint8_t data_mode;
extern int OTAresultNOW;
extern int nowData;
extern int TXOTAresult;
extern int heatingFunctionStatus;//加热功能状态
extern int LOCK;
extern int UNLOCK;
void parseUNLOCK2();
int execution_count = 0;  // 记录执行次数	
int execution_LOCK = 0; 

int slow_count = 0;  // 记录执行次数	
int mqtt_connect_count = 0;  // 记录执行次数
int re_count=0;
extern int biaoji;
extern int re;
void command(void)
{
IWDG_Feed();

    if (preheating == 1&&(mode_value==1||mode_value==0))
    {GPIO_SetBits(GPIOB, GPIO_Pin_9); 
            delay_ms(500);
						GPIO_ResetBits(GPIOB, GPIO_Pin_9);
        on_Preheat();
        preheating = 2;
				nowData=1;
				secondflag=0;		
    }
	else 
preheating=2;

    if (preheating == 0&&(mode_value==1||mode_value==0))
    {		GPIO_SetBits(GPIOB, GPIO_Pin_9); 
            delay_ms(500);
						GPIO_ResetBits(GPIOB, GPIO_Pin_9);
        off_Preheat();
        preheating = 2;
				nowData=1;
				secondflag=0;		
    }
	else 
preheating=2;

    if (restart == 1)
    {		GPIO_SetBits(GPIOB, GPIO_Pin_9); 
        delay_ms(500);
				GPIO_ResetBits(GPIOB, GPIO_Pin_9);
				send_to_Aliyun13();
        Restart();
        restart = 0;
				nowData=1;
				secondflag=0;		
    }
		else 
restart=0;
    if (coerce == 1&&(mode_value==1||mode_value==0||mode_value==2))
    {   GPIO_SetBits(GPIOB, GPIO_Pin_9); 
        delay_ms(500);
				GPIO_ResetBits(GPIOB, GPIO_Pin_9);
        Coerce();
        coerce = 0;
				nowData=1;
				secondflag=0;		
    }
		else 
coerce=0;
		if (shutdown == 1&&(mode_value==1||mode_value==0))
    {   GPIO_SetBits(GPIOB, GPIO_Pin_9); 
        delay_ms(500);
				GPIO_ResetBits(GPIOB, GPIO_Pin_9);
        Shutdown();
        shutdown = 0;
				nowData=1;
				secondflag=0;		
    }
		else 
shutdown=0;


if(LOCK==1)
{GPIO_SetBits(GPIOB, GPIO_Pin_9); 
        delay_ms(500);
				GPIO_ResetBits(GPIOB, GPIO_Pin_9);
LOCK1();
LOCK=0;
				nowData=1;
				secondflag=0;		


}


if(UNLOCK==1)
{GPIO_SetBits(GPIOB, GPIO_Pin_9); 
        delay_ms(500);
				GPIO_ResetBits(GPIOB, GPIO_Pin_9);

UNLOCK1();
UNLOCK=0;
				nowData=1;
				secondflag=0;		


}
		if (power == 1&&mode_value==3)
    {       
GPIO_SetBits(GPIOB, GPIO_Pin_9); 
        delay_ms(500);
				GPIO_ResetBits(GPIOB, GPIO_Pin_9);
        Power2();
delay_ms(1000);
        Power2();
delay_ms(1000);
 Power2();
        power = 0;
				nowData=1;
				secondflag=0;		
    }
	else power=0;



		if (refresh == 1&&mode_value==1)
    {		send_to_Aliyun20();
        refresh = 0;
				GPIO_SetBits(GPIOB, GPIO_Pin_9); 
        delay_ms(500);
				GPIO_ResetBits(GPIOB, GPIO_Pin_9);	
				nowData=1;
				secondflag=0;			

    }
    if (refresh == 1&&mode_value==0)
    {		send_to_Aliyun20();
				nowData=1;
				secondflag=0;			
				send_to_Aliyun1();
        refresh = 0;
	
    }		
    if (heatingFunctionStatus==1)
    {		
				nowData=1;
				secondflag=0;			
    }
//		if (alarm == 1)
//    {		GPIO_SetBits(GPIOB, GPIO_Pin_9); 
//        delay_ms(500);
//				GPIO_ResetBits(GPIOB, GPIO_Pin_9); 
//				nowData=1;
//				secondflag=0;		 
//    }

//		if (Reserveheatingtime != 0&&mode_value==1)
//    {		GPIO_SetBits(GPIOB, GPIO_Pin_9); 
//        delay_ms(500);
//				GPIO_ResetBits(GPIOB, GPIO_Pin_9);
//        prePreheat(Reserveheatingtime);
//        Reserveheatingtime = 0;
//				nowData=1;
//				secondflag=0;		
//    }
//		else if(Reserveheatingtime != 0&&mode_value!=1){
//        prePreheat(Reserveheatingtime);
//        Reserveheatingtime = 0;
//				nowData=1;
//				secondflag=0;		
//				}

		if(reseton==1){
				NVIC_SystemReset();
				reseton=0;

			}
		if(OTA_Flag==1)
				{
				GPIO_SetBits(GPIOB, GPIO_Pin_9); 
        delay_ms(500);
				GPIO_ResetBits(GPIOB, GPIO_Pin_9);
				int ret =0;
				send_to_Aliyun14();
				delay_ms(2000);

IWDG_Feed();
				OTA_Flag=0;
				ret = OTA_Process(); //检查是否有新的升级包
		if(ret ==0)
		{
				printf("OTA Upgrade success\r\n");
						enter_bms_OTA_cmd();	
		}
    else{
re=0;
        OTAresult=0;
        send_to_Aliyun11();
        OTAresult=3;
				delay_ms(500);
				OTAresultNOW=0;
				send_to_Aliyun22();
				delay_ms(500);

    }					
				}



    if(TXOTA==1)
				{
				GPIO_SetBits(GPIOB, GPIO_Pin_9); 
        delay_ms(500);
				GPIO_ResetBits(GPIOB, GPIO_Pin_9);
				int ret =0;
				send_to_Aliyun23();
				delay_ms(2000);

IWDG_Feed();
				TXOTA=0;
				ret = TX_OTA_Process(); //检查是否有新的升级包
		if(ret ==0)
		{   
	      MyFLASH_ErasePage(TXOTA_DATA);
MyFLASH_ProgramWord(TXOTA_DATA, 0x12);
						GPIO_Deinit_PB1();
					NVIC_SystemReset();		}


    else{
re=0;
        TXOTAresult=0;
        send_to_Aliyun24();
        delay_ms(500);

    }					
				}
		
}
void connect_mqtt(void)
{            

  if(mqtt_connect_count>=8&&mode_value==0){
				if(mode_value==0){
						getHardwareVersion();}
				if(mode_value==0){
            getSoftwareVersion();}
						connect_flag=0;
						port_num=3;
						printf("AT+QMTCONN?\r\n"); // 去登录MQTT服务器
						delay_ms(300);
						strx = strstr((const char *)USART3_RX_BUF, (const char *)"+QMTCONN: 0,3"); // 看下返回状态
						if (strx == NULL) { 
				    GPIO_SetBits(GPIOB, GPIO_Pin_9); 
            delay_ms(500);
				    GPIO_ResetBits(GPIOB, GPIO_Pin_9);      
            Restart();}
            Clear_Buffer();
            mqtt_connect_count=0;
						connect_flag=1;}

//if(mode_value==2&&secondflag3>=43200){
//						connect_flag=0;
//						port_num=3;
//						printf("AT+QMTCONN?\r\n"); // 去登录MQTT服务器
//						delay_ms(300);
//						strx = strstr((const char *)USART3_RX_BUF, (const char *)"+QMTCONN: 0,3"); // 看下返回状态
//						if (strx == NULL) { 
//				    GPIO_SetBits(GPIOB, GPIO_Pin_9); 
//            delay_ms(500);
//				    GPIO_ResetBits(GPIOB, GPIO_Pin_9);      
//            Restart();}
//            Clear_Buffer();
//            mqtt_connect_count=0;
//						connect_flag=1;}
//if(mode_value==3&&secondflag3>=43200){			
//						connect_flag=0;
//						port_num=3;
//						printf("AT+QMTCONN?\r\n"); // 去登录MQTT服务器
//						delay_ms(300);
//						strx = strstr((const char *)USART3_RX_BUF, (const char *)"+QMTCONN: 0,3"); // 看下返回状态
//						if (strx == NULL) { 
//				    GPIO_SetBits(GPIOB, GPIO_Pin_9); 
//            delay_ms(500);
//				    GPIO_ResetBits(GPIOB, GPIO_Pin_9);      
//            Restart();}
//            Clear_Buffer();
//            mqtt_connect_count=0;
//						connect_flag=1;}
}
void mode0(void){				
//if(mode_value==0){
//        if (nowData == 1) {
//            // 检查是否已开始 5分钟计时
//            if (secondflag <= 300) {			
//            GetParamFormGPS();
//            command();
//						GetParamFormTime();
//            command();
//				if(mode_value==0){
//            readBasicInfoStatus();}
//            command();
//				if(mode_value==0){
//            readCellVoltages(); }
//            command(); 
//						alarm_send();
//            command();
//						send_to_Aliyun1();
//					  execution_count=0;
//            slow_count=0;
//					  mqtt_connect_count++;
//						delay_ms(2000);
//						delay_ms(2000);
//            }else {
//								secondflag=0;
//                nowData = 0;  // 重置标志位
//            }
//        } else {
//            // 默认情况下，每 15分钟发送一次数据
//            if (secondflag >= 3) {
//            GetParamFormGPS();
//            command();
//						GetParamFormTime();
//            command();
//				if(mode_value==0){
//            readBasicInfoStatus();}
//            command();
//				if(mode_value==0){
//            readCellVoltages(); }
//            command(); 
//						alarm_send();
//            command();            
//						if (secondflag >= 900&&re_count<=5) {
//						send_to_Aliyun1();       
//						re_count++;	}
//						if (secondflag >= 900&&re_count>5) {
//						secondflag=0;
//						re_count=0;
//            nowData = 1; }
//            command();
//					  execution_count=0;
//            slow_count=0;
//					  mqtt_connect_count++;
//          
//        }
//}
//}
if(mode_value==0){
        if (nowData == 1) {
            // 检查是否已开始 5分钟计时
            if (secondflag <= 300) {			
            GetParamFormGPS();
            command();
						GetParamFormTime();
            command();
				if(mode_value==0){
            readBasicInfoStatus();}
            command();
				if(mode_value==0){
            readCellVoltages(); }
            command(); 
						alarm_send();
            command();
						send_to_Aliyun1();
					  execution_count=0;
execution_LOCK=0;
            slow_count=0;
secondflag3=0;
       secondflag5=0;
					  mqtt_connect_count++;
						delay_ms(2000);
						delay_ms(2000);
            }else {
								secondflag=0;
                nowData = 0;  // 重置标志位
            }
        } else {
            // 默认情况下，每 15分钟发送一次数据
            if (secondflag >= 3) {
            GetParamFormGPS();
            command();
						GetParamFormTime();
            command();
				if(mode_value==0){
            readBasicInfoStatus();}
            command();
				if(mode_value==0){
            readCellVoltages(); }
            command(); 
						alarm_send();
            command();            
						if (secondflag >= 900&&re_count<=5) {
						send_to_Aliyun1();       
						re_count++;	}
						if (secondflag >= 900&&re_count>5) {
						secondflag=0;
						re_count=0;
            nowData = 1; }
            command();
secondflag3=0;
       secondflag5=0;
					  execution_count=0;
execution_LOCK=0;
            slow_count=0;
					  mqtt_connect_count++;
          
        }
}
}
}
void mode1(void)
{			
if(mode_value==1){
        if (secondflag >= 5&&slow_count<10)
        {  
						GetParamFormGPS();
            command();
						GetParamFormTime();
            command();
						alarm_send();
            command();
						send_to_Aliyun1();
            command();
            secondflag = 0;
            slow_count++;
secondflag3=0;
       secondflag5=0;
					  execution_count=0;
execution_LOCK=0;
						nowData=1;
        }
            if (secondflag >= 10800&&slow_count>=10)
        {   
            GPIO_SetBits(GPIOB, GPIO_Pin_9); 
            delay_ms(500);
						GPIO_ResetBits(GPIOB, GPIO_Pin_9);
						connect_flag=0;
						port_num=3;
						printf("AT+QMTCONN?\r\n"); // 去登录MQTT服务器
						delay_ms(300);
						strx = strstr((const char *)USART3_RX_BUF, (const char *)"+QMTCONN: 0,3"); // 看下返回状态
						if (strx == NULL) {       
            GPIO_SetBits(GPIOB, GPIO_Pin_9); 
            delay_ms(500);
				    GPIO_ResetBits(GPIOB, GPIO_Pin_9);  
						Restart();}    
            Clear_Buffer();
						connect_flag=1;
						GetParamFormGPS();
            command();
						GetParamFormTime();
            command();
            readBasicInfoStatus();
            command();
            readCellVoltages(); 
            command(); 
						alarm_send();
            command();
						send_to_Aliyun1();
            command();
            secondflag = 0;
					  execution_count=0;
execution_LOCK=0;
        }}	
//if(mode_value==1){
//        if (secondflag >= 5&&slow_count<5)
//        {  
//						GetParamFormGPS();
//            command();
//						GetParamFormTime();
//            command();
//						alarm_send();
//            command();
//						send_to_Aliyun1();
//            command();
//            secondflag = 0;
//            slow_count++;
//					  execution_count=0;
//						nowData=1;
//        }
//            if (slow_count>=5)
//        {   slow_count=0;
//	      MyFLASH_ErasePage(MODE_DATA);

// 				MyFLASH_ProgramMode(MODE_DATA, mode_value);
//            GPIO_Deinit_PB1();
//						Read_PC13_State();
//						Read_PB8_State();
//						connect_flag=0;
//						Uart3_SendStr("AT+QGPS=0\r\n"); // 对GNSS开机
//						delay_ms(300);
//						Clear_Buffer();
//						Uart3_SendStr("AT+QSCLK=1\r\n"); //打开休眠模式
//						delay_ms(300);
//						Clear_Buffer();
//						connect_flag=1;
//			      GPIO_Init_PB4(); 
//						MCU_STOP();
//						Disable_EXTI4_Interrupt();
//						Disable_EXTI13_Interrupt();
//						Disable_EXTI8_Interrupt();
//							        connect_flag=0;
//        Uart3_SendStr("AT+QSCLK=0\r\n"); //关闭休眠模式
//        delay_ms(300); 
//        Clear_Buffer();
//        Uart3_SendStr("AT+QGPS=1\r\n"); // 对GNSS开机
//        delay_ms(300);
//        Clear_Buffer();
//        Clear_Buffer();
//        connect_flag=1;
//				mode_value = MyFLASH_ReadMode(MODE_DATA);

//        }}
}
void mode23(void)
{
//if (mode_value == 2 || mode_value == 3) {
//    if (secondflag >= 5 && execution_count < 5) {  // 前10秒内执行两遍
//       GetParamFormGPS();
//        command();
//        GetParamFormTime();
//        command();
//        alarm_send();
//        command();
//        send_to_Aliyun2();
//        command();
//        execution_count++;  // 增加执行次数
//        secondflag = 0;
//				slow_count=0;
//				nowData=1;
//    } else if (execution_count >= 5) {  // 超过10秒后每1800秒执行一次
//        execution_count=0;
//				connect_flag=0;
//				port_num=3;
//				printf("AT+QMTCONN?\r\n"); // 去登录MQTT服务器
//				delay_ms(300);
//				strx = strstr((const char *)USART3_RX_BUF, (const char *)"+QMTCONN: 0,3"); // 看下返回状态
//				if (strx == NULL) {       
//        GPIO_SetBits(GPIOB, GPIO_Pin_9); 
//        delay_ms(500);
//				GPIO_ResetBits(GPIOB, GPIO_Pin_9);  
//				Restart();}    
//        Clear_Buffer();
//				connect_flag=1;
//	      MyFLASH_ErasePage(MODE_DATA);

// 				MyFLASH_ProgramMode(MODE_DATA, mode_value);
//   
//				GPIO_Deinit_PB1();
//				Read_PC13_State();
//				Read_PB8_State();
//				connect_flag=0;
//				Uart3_SendStr("AT+QGPS=0\r\n"); // 对GNSS
//				delay_ms(300);
//				Clear_Buffer();
//				Uart3_SendStr("AT+QSCLK=1\r\n"); //打开休眠模式
//				delay_ms(300);
//				Clear_Buffer();
//				connect_flag=1;
//				GPIO_Init_PB4();  
//				MCU_STOP();
//				Disable_EXTI4_Interrupt();
//				Disable_EXTI13_Interrupt();
//				Disable_EXTI8_Interrupt();

//				        connect_flag=0;
//        Uart3_SendStr("AT+QSCLK=0\r\n"); //关闭休眠模式
//        delay_ms(300); 
//        Clear_Buffer();
//        Uart3_SendStr("AT+QGPS=1\r\n"); // 对GNSS开机
//        delay_ms(300);
//        Clear_Buffer();
//        Clear_Buffer();
//        connect_flag=1;
//				mode_value = MyFLASH_ReadMode(MODE_DATA);
//    }
//}
//if (mode_value == 2 || mode_value == 3) {
//    if (secondflag >= 5 && execution_count < 10) {  // 前10秒内执行两遍
//        GetParamFormGPS();
//        command();
//        GetParamFormTime();
//        command();
//        send_to_Aliyun2();
//        command();
//        execution_count++;  // 增加执行次数
//        secondflag = 0;
//				slow_count=0;
//				nowData=1;
//    } else if (secondflag >= 10800 && execution_count >= 10) {  // 超过10秒后每1800秒执行一次
//        connect_flag=0;
//				port_num=3;
//				printf("AT+QMTCONN?\r\n"); // 去登录MQTT服务器
//				delay_ms(300);
//				strx = strstr((const char *)USART3_RX_BUF, (const char *)"+QMTCONN: 0,3"); // 看下返回状态
//				if (strx == NULL) {  
////if(mode_value==3){
////	MyFLASH_ErasePage(CLOSE_PARAMS);
////MyFLASH_ProgramWord(CLOSE_PARAMS, 0x12);	
////	}		
//        GPIO_SetBits(GPIOB, GPIO_Pin_9); 
//        delay_ms(500);
//				GPIO_ResetBits(GPIOB, GPIO_Pin_9);  
//				Restart();}    
//        Clear_Buffer();
//				connect_flag=1;
//				GetParamFormGPS();
//        command();
//        GetParamFormTime();
//        command();
//        send_to_Aliyun2();
//        command();
//        secondflag = 0;
//				slow_count=0;

//    }
//}
		if (mode_value == 2) {
    if (secondflag3 <= 10800 && execution_count < 3) {  // 前10秒内执行两遍
                Power();
GetParamFormGPS();
            command();
						GetParamFormTime();
            command();
            readBasicInfoStatus();
            command();
            readCellVoltages(); 
            command();
						send_to_Aliyun1();
        execution_count++;  // 增加执行次数
				slow_count=0;
execution_LOCK=0;
       secondflag5=0;
				nowData=1;
if(execution_count==3){ Power();sleep();               }

    } else if (secondflag3 >= 10800 && execution_count >= 3) {  // 超过10秒后每1800秒执行一次
            connect_flag=0;
						port_num=3;
						printf("AT+QMTCONN?\r\n"); // 去登录MQTT服务器
						delay_ms(300);
						strx = strstr((const char *)USART3_RX_BUF, (const char *)"+QMTCONN: 0,3"); // 看下返回状态
						if (strx == NULL) {

            Power(); 
						Restart();}    
            Clear_Buffer();
						connect_flag=1;
				secondflag3=0;
       secondflag5=0;
execution_count=0; 
        secondflag = 0;
				slow_count=0;
        Power();


    }
}
		if (mode_value == 3) {
    if (secondflag3 <= 10800 && execution_count < 3) {  
           
GetParamFormGPS();
            command();
						GetParamFormTime();
            command(); 
    Power();
            readBasicInfoStatus();
            command();
            readCellVoltages(); 
            command();
						send_to_Aliyun1();
        execution_count++;  // 增加执行次数
				slow_count=0;
				nowData=1;
       secondflag5=0;
execution_LOCK=0;
if(execution_count==3){Power();Shutdown(); }
    } else if (secondflag3 >= 10800 && execution_count >= 3) {  
       secondflag3=0;
            connect_flag=0;
						port_num=3;
						printf("AT+QMTCONN?\r\n"); // 去登录MQTT服务器
						delay_ms(300);
						strx = strstr((const char *)USART3_RX_BUF, (const char *)"+QMTCONN: 0,3"); // 看下返回状态
						if (strx == NULL) {  
							
        Power();
        Restart();
}    
            Clear_Buffer();
						connect_flag=1;
execution_count=0;
        secondflag = 0;
				slow_count=0;
        Power();
        secondflag5=0;
        secondflag = 0;
				slow_count=0;

    }
}
		if (mode_value == 4) {
    if (secondflag5 <= 10800 && execution_LOCK < 3) {  
Power();
GetParamFormGPS();
            command();
						GetParamFormTime();
            command();


            readBasicInfoStatus();
            command();

            readCellVoltages(); 
            command();
						send_to_Aliyun1();
        execution_LOCK++;  // 增加执行次数
				slow_count=0;
				nowData=1;
execution_count=0;
if(execution_LOCK==3){Power();LOCK1(); 
}
    } else if (secondflag5 >= 10800 && execution_LOCK >= 3) {  
       secondflag5=0;
            connect_flag=0;
						port_num=3;
						printf("AT+QMTCONN?\r\n"); // 去登录MQTT服务器
						delay_ms(300);
						strx = strstr((const char *)USART3_RX_BUF, (const char *)"+QMTCONN: 0,3"); // 看下返回状态
						if (strx == NULL) {  
							

}    
            Clear_Buffer();
						connect_flag=1;
execution_count=0;
execution_LOCK=0;
        secondflag = 0;
				slow_count=0;
        Power();
 
        secondflag = 0;
				slow_count=0;

    }
}
}

void BMSOTA_BOOT(void)
{int ret=0;
re=1;
ret=check_bms_ota_status();  
		 port_num = 1;
		if(ret==0) //可以升级
		{
				printf("BMS  can OTA\r\n");
			
//				Upgrade_OTA.bin_addr=212;
//				Upgrade_OTA.size=52672;

       read_bin_params(&Upgrade_OTA.bin_addr,&Upgrade_OTA.size);

				if(Upgrade_OTA.bin_addr==0xffffffff||Upgrade_OTA.size==0xffffffff)
				{
					 printf("BMS bin params error\r\n");
				}
				else
				{
						printf("BMS bin_addr:%u size:%u \r\n",Upgrade_OTA.bin_addr,Upgrade_OTA.size);
						BMS_OTA_Upgrade_Process(Upgrade_OTA.bin_addr,Upgrade_OTA.size); 
				}
		}
		else
		{
				printf("BMS not can OTA\r\n");
				re=0;
		}}
