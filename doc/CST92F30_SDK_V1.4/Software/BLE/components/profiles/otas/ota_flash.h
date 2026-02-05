#ifndef __OTA_FLASH_H
#define __OTA_FLASH_H

#include "types.h"

#define APP_DEFAULT_RUN_ADDR 0x1FFF4000

void otaFlash_Init(void);
void otaFlash_SyncPartition(void);
void otaFlash_NewPartition(uint32_t runAddr);
ErrCode_t otaFlash_WriteData(uint8_t *buf, uint32_t len);
ErrCode_t otaFlash_CalculateCRC16(uint8_t partitionNum, uint16_t crcValue);
ErrCode_t otaFlash_ActivateImage(void);
ErrCode_t otaFlash_DeactiveImage(void);

#endif

