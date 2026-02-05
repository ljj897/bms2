#include "rs485.h"
#include "fifo.h"
#include "delay.h"
#include "protocol.h"

extern int port_num;
void Rs485_Init()
{
    GPIO_InitTypeDef  GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(IO_RCC_TXRX_CTRL, ENABLE);	 //使能端口时钟

    GPIO_InitStructure.GPIO_Pin = IO_PIN_TXRX_CTRL;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 		 //推挽输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		 //IO口速度为50MHz
    GPIO_Init(IO_PORT_TXRX_CTRL, &GPIO_InitStructure);					 //根据设定参数初始化
    GPIO_SetBits(IO_PORT_TXRX_CTRL,IO_PIN_TXRX_CTRL);						 // 输出高

}

// IO引脚收发切换：0为接收模式，1为发送模式
void Set_Transmit_Mode() {
    GPIO_SetBits(IO_PORT_TXRX_CTRL, IO_PIN_TXRX_CTRL);  // 设置为发送模式
		delay_ms(100);
}

void Set_Receive_Mode() {
		
    GPIO_ResetBits(IO_PORT_TXRX_CTRL, IO_PIN_TXRX_CTRL);  // 设置为接收模式
		delay_ms(100);

}

// 发送单字节数据
void USART_SendByte(USART_TypeDef* USARTx, uint8_t data) {
    while (USART_GetFlagStatus(USARTx, USART_FLAG_TXE) == RESET);  // 等待发送缓冲区空
    USART_SendData(USARTx, data);  // 发送数据
    while (USART_GetFlagStatus(USARTx, USART_FLAG_TC) == RESET);  // 等待发送完成
}

// 接收单字节数据
uint8_t USART_ReceiveByte(USART_TypeDef* USARTx) {
    while (USART_GetFlagStatus(USARTx, USART_FLAG_RXNE) == RESET);  // 等待接收完成
    return (uint8_t)USART_ReceiveData(USARTx);  // 返回接收到的数据
}

// 发送数据帧
void Send_Frame(uint8_t address, uint8_t cmd, uint8_t *data, uint8_t data_len) {
    uint8_t frame[256]; // 根据需要调整
    uint8_t index = 0;
    
    // 起始位
    frame[index++] = FRAME_START_1;
    frame[index++] = FRAME_START_2;
    frame[index++] = FRAME_START_3;

    // 地址位
    frame[index++] = address;

    // CMD/ID
    frame[index++] = cmd;

    // 长度位
    frame[index++] = data_len;

    // 数据内容
    for (uint8_t i = 0; i < data_len; i++) {
        frame[index++] = data[i];
    }

    // 校验和计算
    uint16_t checksum = cmd + data_len;
    for (uint8_t i = 0; i < data_len; i++) {
        checksum += data[i];
    }
    checksum = ~checksum + 1;  // 取反加1

    // 校验和高低位
    frame[index++] = (checksum >> 8) & 0xFF;
    frame[index++] = checksum & 0xFF;

    // 停止位
    frame[index++] = FRAME_STOP;

    // 切换为发送模式
    Set_Transmit_Mode();
    
    // 发送数据帧
    for (uint8_t i = 0; i < index; i++) {
        USART_SendByte(USART2, frame[i]);  // 发送每个字节
port_num=1;
// 调试输出：打印中间值和最终值
printf("%02X ", frame[i]);
    }

    // 切换为接收模式
    Set_Receive_Mode();
}
extern int secondflag4;
int Receive_Frame(uint8_t *cmd, uint8_t *status,uint8_t *data, uint8_t *data_len) {
    uint8_t c;
    uint8_t frame[128];  // 根据需要调整
    uint8_t index = 0;

//		if(USART2_fifo.Read == USART2_fifo.Write) return -111;

secondflag4=0;
// 搜索起始位
		while(1)
		{
if(secondflag4>=5)		{  				NVIC_SystemReset();	}
			if (!U2_GetChar(&c))  continue;
			frame[index++] = c;
			if(frame[0] != FRAME_START_1) 
			{
				index=0;
				continue;
			}

			// 接收起始位
			for (int i = 1; i < 3; i++) {
					if (!U2_GetChar(&c)) {
							index=0;
							continue;
					}
					frame[index++] = c;
			}

			// 验证起始位
			if (frame[1] != FRAME_START_2 || frame[2] != FRAME_START_3) {
					index=0;
					continue;
			}

			break;
		}
//int attempts;
//for (attempts = 0; attempts < 5; attempts++) {
//    index = 0;

//    // 接收起始位1
//    if (!U2_GetChar(&c)) {
//        continue; // 进入下一轮尝试
//    }
//    frame[index++] = c;
//    if (frame[0] != FRAME_START_1) {
//        continue;
//    }

//    // 接收起始位2和3
//    for (int i = 1; i < 3; i++) {
//        if (!U2_GetChar(&c)) {
//            index = 0; // 重置索引，跳出内层循环
//            break;
//        }
//        frame[index++] = c;
//    }

//    // 检查是否接收完整
//    if (index < 3) {
//        continue;
//    }

//    // 验证起始位2和3
//    if (frame[1] != FRAME_START_2 || frame[2] != FRAME_START_3) {
//        continue;
//    }

//    // 成功接收起始位，跳出循环
//    break;
//}

//// 五次尝试均失败
//if (attempts >= 5) {
//    return -99;
//}

    // 接收地址位
    if (!U2_GetChar(&c)) return -2;  // 数据不足，等待
    uint8_t address = c;


    // 接收CMD/ID
    if (!U2_GetChar(&c)) return -3;  // 数据不足，等待
    *cmd = c;


// 接收状态
    if (!U2_GetChar(&c)) return -4;  // 数据不足，等待 
    *status = c;


    // 接收长度
    if (!U2_GetChar(&c)) return -5;  // 数据不足，等待
    *data_len = c;


    // 接收数据内容
    for (uint8_t i = 0; i < *data_len; i++) {
        if (!U2_GetChar(&c)) return -6;  // 数据不足，等待
        data[i] = c;
    }

    // 校验和计算
    uint16_t checksum = *cmd + *data_len+*status ;
    for (uint8_t i = 0; i < *data_len; i++) {
        checksum += data[i];
    }
    checksum = ~checksum + 1;

    // 接收校验和
    uint16_t received_checksum = 0;
    if (!U2_GetChar(&c)) return -7;  // 数据不足，等待
    received_checksum = (c << 8);
    if (!U2_GetChar(&c)) return -8;  // 数据不足，等待
    received_checksum |= c;

    if (checksum != received_checksum) {
        return -9;  // 校验和错误
    }

    // 接收停止位
    if (!U2_GetChar(&c)) return -10;  // 数据不足，等待
    if (c != FRAME_STOP) {
        return -11;  // 停止位错误
    }
   // 清空串口2的接收缓冲区
    while (U2_GetChar(&c)) {
        // 可以选择丢弃接收到的数据
    }
    return 0;  // 成功接收
}

