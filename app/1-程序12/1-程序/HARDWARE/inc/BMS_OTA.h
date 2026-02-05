#ifndef _BMS_OTA_H
#define _BMS_OTA_H

int OTA_Get_Version(uint8_t *data,int len);

int OTA_End_Update(void);

int check_bms_ota_status(void);
int save_bms_ota_status(void);

void enter_bms_OTA_cmd(void);

int BMS_OTA_Upgrade_Process(uint32_t bin_offset, uint32_t ota_data_size);

int read_bin_params(uint32_t *bin_addr,uint32_t *size);
int save_bin_params(uint32_t bin_addr,uint32_t size);
int readVersionAndPublish(uint32_t version_flash_addr);
int MyFLASH_ReadVersion(uint32_t addr, char *version, uint32_t max_len);
int readVersionAndPublish_TX(uint32_t version_flash_addr);
#endif
