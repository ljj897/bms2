#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include "rs485.h"
#include "delay.h"
#include "BMS_OTA.h"
#include "MyFLASH.h"
#include "addr.h"
#include "OTA.h"
#include "protocol.h"
#include "W25Q64.h"
#include "TX_OTA.h"

load_a load_A;
int TX_OTA_Upgrade_Process(uint32_t bin_offset, uint32_t ota_data_size) {

    for (uint32_t i = 0; i < ota_data_size; i += 1024) {
        uint32_t remaining = ota_data_size - i;
        uint32_t chunk_size = (remaining >= 1024) ? 1024 : remaining;
        uint8_t flash_buff[128] = {0}; // 用于存储每个128字节的数据帧

        // 发送每个1KB分段的数据，每个分段包含8个128字节的数据帧
        for (uint32_t j = 0; j < 1024; j += 128) {
            uint8_t data_len = (j < chunk_size) ? ((chunk_size - j >= 128) ? 128 : (chunk_size - j)) : 0;
            // 读取或填充数据
            if (data_len > 0) {
                for (uint8_t k = 0; k < data_len; k++) {
#ifdef USE_W25Q64
    // 如果定义了 USE_W25Q64，就使用 W25Q64_ReadData 来读取数据
    W25Q64_ReadData(REPO_ADDRESS + bin_offset + i + j, flash_buff, data_len);
#else
    // 如果没有定义 USE_W25Q64，就使用 MyFLASH_ReadByte 来读取数据
    
        flash_buff[k] = MyFLASH_ReadByte(START_ADDRESS + bin_offset + i + j + k);
    
#endif

                }
            }

            // 填充0xFF
            for (int remain = data_len; remain < 128; remain++) {
                flash_buff[remain] = 0xFF;
            }

 uint32_t flash_addr = START_ADDRESS + i + j;
for (int idx = 0; idx < 128; idx += 4) {
    // 确保写入的数据是按32位字对齐
    uint32_t data = (flash_buff[idx + 3] << 24) | (flash_buff[idx + 2] << 16) | (flash_buff[idx + 1] << 8) | flash_buff[idx];

    // 写入 Flash
    MyFLASH_ProgramWord(flash_addr + idx, data);

    // 从 Flash 读取已存储的数据
    uint32_t read_data = MyFLASH_ReadWord(flash_addr + idx);

    // 打印已写入的数据和读取的数据
//    printf("Write to flash: 0x%08X at address 0x%08X\n", data, flash_addr + idx);
//    printf("Read from flash: 0x%08X at address 0x%08X\n", read_data, flash_addr + idx);
}


// 打印整个 128 字节的数据
printf("Written data in flash starting at address 0x%08X:\n", flash_addr);
for (int idx = 0; idx < 128; idx += 4) {
    uint32_t data = (flash_buff[idx] << 24) | (flash_buff[idx + 1] << 16) | (flash_buff[idx + 2] << 8) | flash_buff[idx + 3];
    printf("0x%08X ", data);
    if ((idx + 4) % 32 == 0) {
        printf("\n");  // 每32个32位字打印一行
    }
}
printf("\n");

   
}}
 return 0; // 成功完成升级}
}



__asm void MSR_SP(uint32_t addr){
		MSR MSP, r0
		BX r14
}
void LOAD_A(uint32_t addr){
		if ((*(uint32_t *)addr>=0x20000000)&&(*(uint32_t *)addr<=0x20004FFF))
		{		MSR_SP(*(uint32_t *)addr);
				load_A = (load_a)*(uint32_t *)(addr+4);
Bootloader_clear();
				load_A();
}
}

void Bootloader_clear(void){
GPIO_DeInit(GPIOA);
GPIO_DeInit(GPIOB);
GPIO_DeInit(GPIOC);
USART_DeInit(USART1);
USART_DeInit(USART2);
USART_DeInit(USART3);
TIM_ITConfig(TIM2, TIM_IT_Update, DISABLE);
    TIM_Cmd(TIM2, DISABLE);  //使能TIMx外设	}

}

