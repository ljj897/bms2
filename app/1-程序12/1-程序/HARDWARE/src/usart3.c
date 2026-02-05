#include "sys.h"
#include "usart3.h"
#include "string.h"
#include "fifo.h"
#include <stdio.h>
#include <string.h>
#include "MyFLASH.h"

extern int port_num;
u8 USART3_RX_BUF[USART3_REC_LEN];     //接收缓冲,最大USART_REC_LEN个字节.

u16 USART3_RX_STA=0;       //接收状态标记

void uart3_init(u32 bound) {
    //GPIO端口设置
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3,ENABLE);

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);	//使能USART3，GPIOA时钟

    //USART3_TX   GPIOB10
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10; 
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;	//复用推挽输出
    GPIO_Init(GPIOB, &GPIO_InitStructure);//初始化

    //USART3_RX	  GPIOB11
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    //Usart1 NVIC 配置
    NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=0 ;//抢占优先级3
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;		//子优先级3
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//IRQ通道使能
    NVIC_Init(&NVIC_InitStructure);	//根据指定的参数初始化VIC寄存器

    //USART 初始化设置

    USART_InitStructure.USART_BaudRate = bound;//串口波特率
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;//字长为8位数据格式
    USART_InitStructure.USART_StopBits = USART_StopBits_1;//一个停止位
    USART_InitStructure.USART_Parity = USART_Parity_No;//无奇偶校验位
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//无硬件数据流控制
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;	//收发模式

    USART_Init(USART3, &USART_InitStructure); //初始化串口1
    USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);//开启串口接受中断
    USART_Cmd(USART3, ENABLE);                    //使能串口1

}


/*******************************************************************************/
void uart2_init(u32 bound) {
    //GPIO端口设置
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2,ENABLE);

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);	//使能USART2，GPIOA时钟

    //USART2_TX   GPIOA2
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2; 
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;	//复用推挽输出
    GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化

    //USART2_RX	  GPIOA3
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    //Usart1 NVIC 配置
    NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=0 ;//抢占优先级3
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;		//子优先级3
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//IRQ通道使能
    NVIC_Init(&NVIC_InitStructure);	//根据指定的参数初始化VIC寄存器

    //USART 初始化设置

    USART_InitStructure.USART_BaudRate = bound;//串口波特率
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;//字长为8位数据格式
    USART_InitStructure.USART_StopBits = USART_StopBits_1;//一个停止位
    USART_InitStructure.USART_Parity = USART_Parity_No;//无奇偶校验位
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//无硬件数据流控制
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;	//收发模式

    USART_Init(USART2, &USART_InitStructure); //初始化串口1
    USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);//开启串口接受中断
    USART_Cmd(USART2, ENABLE);                    //使能串口1

}

#define EXPECTED_START_BYTE 0x49  // 数据开头字节是 0x49
#define EXPECTED_END_BYTE 0x46    // 数据结尾字节是 0x46
#define EXPECTED_BYTE 0x0d       // 第5个字节是否为0x0D
#include "addr.h"
// 存储接收到的数据
#define MAX_DATA_LENGTH 256  // 假设数据最大长度为 256 字节
uint8_t received_data[MAX_DATA_LENGTH];
uint8_t data_mode=0;
int mode_value=0;
// 当前数据索引
int data_index = 0;
extern int nowData;
extern int  secondflag;
#define MAX_END_BYTE_COUNT 2  // 允许接收到的结束位次数
uint8_t end_byte_count = 0;  // 结束位计数器

void USART2_IRQHandler(void)
{
    uint8_t Res;
    port_num = 1;
    if (USART_GetITStatus(USART2, USART_IT_RXNE) != RESET)  // 接收中断
    {
        Res = USART_ReceiveData(USART2);  // 读取接收到的数据
        // 确保不会超出数组大小
        if (data_index < MAX_DATA_LENGTH)
        {
            received_data[data_index] = Res;  // 将接收到的数据存入数组
//port_num=1;
           printf("%02X ", received_data[data_index]);
            data_index++;
        }
        else
        {
            // 如果接收缓冲区溢出，重置索引并丢弃数据
            data_index = 0;
            return;
        }

        // 每次遇到结束位 0x46 时进行校验和处理
        if (Res == EXPECTED_END_BYTE && data_index >= 4)
        {
            end_byte_count++;  // 遇到结束位，增加计数

            // 校验位检测
            uint16_t calculated_checksum = 0;
            for (uint8_t i = 4; i < data_index - 3; i++)  // 不包括校验位和结束位
            {
                calculated_checksum += received_data[i];
            }
            calculated_checksum = ~calculated_checksum + 1;  // 取反加1，得到校验值

            // 获取接收到的校验值（倒数第3个和倒数第2个字节）
            uint16_t received_checksum = (received_data[data_index - 3] << 8) | received_data[data_index - 2];
//port_num=1;
//// 调试输出：打印中间值和最终值
//printf("计算的校验值: %04X, 接收到的校验值: %04X\n", calculated_checksum, received_checksum);
            // 如果计算的校验值与接收到的校验值一致，校验成功
            if (calculated_checksum == received_checksum)
            {
                // 校验成功，处理数据
                if (received_data[4] == EXPECTED_BYTE)  // 第5位数据，即索引4
                {
                    // 提取 data1 数据（假设它在第7个字节，索引6）
                    data_mode = received_data[6];  // 获取正确的模式值
                    mode_value = data_mode;       // 更新模式值
                    port_num = 1;
                    printf("999mode%d\n", mode_value);
//							if(mode_value==2){
//	MyFLASH_ErasePage(CLOSE_PARAMS);
//MyFLASH_ProgramWord(CLOSE_PARAMS, 0x12);	
//	}	
//uint32_t storedData2 = MyFLASH_ReadWord(CLOSE_STATE); 
//if(mode_value==0&&storedData2 == 0x34){
//MyFLASH_ErasePage(CLOSE_STATE);}
//							if(mode_value==3){
//	MyFLASH_ErasePage(CLOSE_STATE);
//MyFLASH_ProgramWord(CLOSE_STATE, 0x34);	
//	}	
										secondflag=0;
										nowData=1;
                }
                else
                {
                    // 如果不是 EXPECTED_BYTE，则通过 U2_PutChar 转发数据
                    for (uint8_t i = 0; i < data_index; i++)
                    {
                        U2_PutChar(received_data[i]);
                    }
                }

                // 校验成功后，重置结束位计数器和数据索引，准备接收下一条数据
                end_byte_count = 0;
                data_index = 0;
            }
            else
            {
                // 如果校验失败且已经收到两次结束位，重置数据索引
                if (end_byte_count >= MAX_END_BYTE_COUNT)
                {
                    // 校验失败且接收到两次结束位，重置索引
                    data_index = 0;
                    end_byte_count = 0;  // 重置结束位计数器
                }
            }
        }
        else if (Res != EXPECTED_END_BYTE)
        {
            // 如果接收到的不是结束位，且没有校验成功，重置结束位计数器
            end_byte_count = 0;
        }
    }

    // 检查并清除溢出错误标志
    if (USART_GetFlagStatus(USART2, USART_FLAG_ORE) != RESET)
    {
        USART_ClearFlag(USART2, USART_FLAG_ORE);  // 清除溢出错误标志
        USART_ReceiveData(USART2);  // 读取数据以清除错误
    }
}
/**
  * 函 数：将 mode_value 存储到 Flash
  * 参 数：Address 要存储数据的 Flash 地址
  * 参 数：mode_value 要存储的 32 位整数值
  * 返 回 值：无
  */
void MyFLASH_ProgramMode(uint32_t Address, int mode_value)
{
    // 擦除目标页
    MyFLASH_ErasePage(Address);  // 擦除 Flash 页，准备写入新的数据

    // 将 mode_value 按 32 位（4 字节）写入 Flash
    MyFLASH_ProgramWord(Address, (uint32_t)mode_value);  // 写入 32 位数据
}

/**
  * 函 数：从 Flash 中读取 mode_value
  * 参 数：Address 要读取数据的 Flash 地址
  * 返 回 值：返回读取到的 32 位整数值
  */
int MyFLASH_ReadMode(uint32_t Address)
{
    // 读取 32 位（4 字节）的整数值
    return (int)MyFLASH_ReadWord(Address);  // 返回读取的 32 位数据
}

