#ifndef _RS485_H_
#define _RS485_H_

#include "sys.h"

#define IO_RCC_TXRX_CTRL RCC_APB2Periph_GPIOB
#define IO_PIN_TXRX_CTRL    GPIO_Pin_7   
#define IO_PORT_TXRX_CTRL   GPIOB       

// 帧结构定义
#define FRAME_START_1 0x49
#define FRAME_START_2 0x4E
#define FRAME_START_3 0x4C
#define FRAME_STOP    0x46
#define BROADCAST_ADDR 0xFF

// CMD/ID 定义
#define CMD_HANDSHAKE                0x00  // 充电握手
#define CMD_HANDSHAKE_CONFIRM        0x01  // 充电握手确认帧
#define CMD_BMS_PRODUCT_INFO         0x02  // BMS板产品信息
#define CMD_READ_BASIC_INFO_STATUS   0x03  // 读取基本信息及状态
#define CMD_READ_CELL_VOLTAGE        0x04  // 读取电池单体电压
#define CMD_HEATING_CONTROL          0x05  // 加热控制指令
#define CMD_MOS_CONTROL              0x06  // 控制MOS指令
#define CMD_FORCE_BOOT_CONTROL       0x07  // 强启控制指令
#define CMD_SET_SOC                  0x08  // 设置SOC指令
#define CMD_RESTART        					 0x09  // 设置重启


#define CMD_GET_HW_VERSION     0x17  // 获取硬件参数
#define CMD_GET_SW_VERSION     0x18  // 获取软件参数

void Rs485_Init(void);
void Send_Frame(uint8_t address, uint8_t cmd, uint8_t *data, uint8_t data_len);
int Receive_Frame(uint8_t *cmd, uint8_t *status,uint8_t *data, uint8_t *data_len);

#endif

