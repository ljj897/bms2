#ifndef __ADDRESS_H
#define __ADDRESS_H

#define USE_W25Q64 

//#define START_ADDRESS       0x08007800 // 内部FLASH  从第64K开始存储 
//#define WRITE_FLASH_SIZE    (1024*60) // 内部FLASH  从第64K开始存储 

//#define REPO_ADDRESS 0x000000    // W25Q64 24bit


//#define USER_DATA 0x08005000  //保存升级标志位
//#define BIN_PARAMS 0x08005400  //bin文件 起始地址+数据大小
//#define VERSION_DATA 0x08005800
//#define MODE_DATA 0x08005C00
//#define OTA_DATA 0x08006000
//#define TXOTA_DATA 0x08006400
//#define DEVICE_DATA 0x08006800
//#define CONNECT_DATA 0x08006C00


#define START_ADDRESS       0x08007800 // 内部FLASH  从第64K开始存储 
#define WRITE_FLASH_SIZE    (1024*60) // 内部FLASH  从第64K开始存储 

#define REPO_ADDRESS 0x000000    // W25Q64 24bit


#define USER_DATA 0x0801FC00  //保存升级标志位
#define BIN_PARAMS 0x0801F800  //bin文件 起始地址+数据大小
#define VERSION_DATA 0x0801F400
#define MODE_DATA 0x0801F000
#define OTA_DATA 0x0801EC00
#define TXOTA_DATA 0x0801E800
#define DEVICE_DATA 0x0801E400
#define CONNECT_DATA 0x0801E000
#define CLOSE_PARAMS 0x0801DC00
#define CLOSE_STATE 0x0801D800
#endif
