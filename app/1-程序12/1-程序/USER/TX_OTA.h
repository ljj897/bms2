#ifndef __TX_OTA_UPGRADE_PROCESS_H__
#define __TX_OTA_UPGRADE_PROCESS_H__

#include <stdint.h>
#include "MyFLASH.h"
#include "W25Q64.h"
#include "addr.h"
#include "OTA.h"

typedef void (*load_a)(void);
// 函数声明
/**
 * @brief OTA 升级过程函数
 * 
 * @param bin_offset 固件在存储中的偏移地址
 * @param ota_data_size 固件数据的总大小
 * @return int 返回 0 表示成功，其他值表示失败
 */
int TX_OTA_Upgrade_Process(uint32_t bin_offset, uint32_t ota_data_size);
void MSR_SP(uint32_t addr);
//__asm void MSR_SP(uint32_t addr);
void LOAD_A(uint32_t addr);
void Bootloader_clear(void);
#endif /* __TX_OTA_UPGRADE_PROCESS_H__ */
