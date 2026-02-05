#include "flash.h"
#include "ota_flash.h"
#include "crc16.h"
#include "ota_protocol.h"
#include "osal.h"
#include "log.h"

#define APP_MAX_LEN 0x18800
#define ONCE_READ	0x200

#define APP_BANK0_BOOT_INFO_ADDR    	0x3000		//0x3000~0x3fff	4KB BLE BANK INFO 0
#define APP_BANK1_BOOT_INFO_ADDR    	0x5000		//0x5000~0x5fff	4KB BLE BANK INFO 1
#define APP_BANK0_BIN_ADDR	       		0x10000		//0x10000~0x2ffff	128KB BLE BIN 1
#define APP_BANK1_BIN_ADDR	       		0x30000		//0x30000~0x4ffff	128KB BLE BIN 2

#define USER_DAT_ADDR	       			0x60000		//0x60000~0x7ffff	128KB user data

#define APP_BANK_INFO_SECTION_SIZE   	0x1000

#define APP_BANK_INFO_INDEX			0x04
#define APP_BANK_CHECKSUM_OFFSET		0x0C
#define APP_BANK_PARTITION_OFFSET		0x10

typedef struct {
	uint16_t flag;
	uint16_t partitionNum;
	uint32_t bankInfoIndex;
	uint32_t reserved;
	uint32_t crc16Checksum;		//CRC16
}BankBootInfoHeader_t;

typedef struct {
	uint32_t flashOffset;
	uint32_t partitionSize;
	uint32_t runAddress;
	uint32_t crc16Checksum;
}BankBootInfoSection_t;

typedef struct {
	uint32_t bankBootInfo_baseAddress;
	uint32_t bankApp_baseAddress;
	BankBootInfoHeader_t bankBootInfoHeader;			//bank boot info header
	BankBootInfoSection_t bankBootInfoSection_cur;		//current bank boot info section
	uint8_t bankBootInfoSection_cur_update;				//current bank boot info section update flag;
	uint8_t flashBuf[256];
	uint16_t flashBufLen;
}OtaFlashCtl_t;

OtaFlashCtl_t otaFlashCtl;

static uint8 ota_check_boot_bank(void)
{
    uint32 temp;
	uint16 bank_num = 0;
	uint32 bank0_info_flag = 0;
	uint32 bank1_info_flag = 0;
	uint16 check_crc16_value;
    uint16 get_crc16_value = 0;
	uint16 i;
    uint8 partition_info_buf[16];
		
    //获取partition name 信息
	temp = *((volatile uint32_t *) (FLASH_BASE+APP_BANK0_BOOT_INFO_ADDR));
    if((temp&0xFFFF) != 0xAA55 || (temp>>16) >= 256 || (temp>>16) == 0)    //信息头不正确
    {
        goto CHECK_BANK1;
    }
    else
    {   //判断CRC校验是否正确
		bank_num = (temp>>16);
		check_crc16_value = 0xffff;
		for(i=0;i<bank_num;i++) {
			HalFlashRead(APP_BANK0_BOOT_INFO_ADDR+APP_BANK_PARTITION_OFFSET+i*16, partition_info_buf, 16);
			check_crc16_value = calcCrc16((int8*)partition_info_buf, 16, check_crc16_value);  
		}
		get_crc16_value = *((volatile uint32_t *) (FLASH_BASE+APP_BANK0_BOOT_INFO_ADDR+APP_BANK_CHECKSUM_OFFSET));
        if(check_crc16_value != get_crc16_value) {
			goto CHECK_BANK1;
		}
		else
		{
			bank0_info_flag = *((volatile uint32_t *) (FLASH_BASE+APP_BANK0_BOOT_INFO_ADDR+APP_BANK_INFO_INDEX));
		}
    }

CHECK_BANK1:
	temp = *((volatile uint32_t *) (FLASH_BASE+APP_BANK1_BOOT_INFO_ADDR));
    if((temp&0xFFFF) != 0xAA55 || (temp>>16) >= 256 || (temp>>16) == 0)    //信息头不正确
    {
        goto EXIT;
    }
	else {
		//判断CRC校验是否正确
		bank_num = (temp>>16);
		check_crc16_value = 0xffff;
		for(i=0;i<bank_num;i++) {
			HalFlashRead(APP_BANK1_BOOT_INFO_ADDR+APP_BANK_PARTITION_OFFSET+i*16, partition_info_buf, 16);
			check_crc16_value = calcCrc16((int8*)partition_info_buf, 16, check_crc16_value);  
		}
		get_crc16_value = *((volatile uint32_t *) (FLASH_BASE+APP_BANK1_BOOT_INFO_ADDR+APP_BANK_CHECKSUM_OFFSET));
        if(check_crc16_value != get_crc16_value) {
			goto EXIT;
		}
		else
		{
			bank1_info_flag = *((volatile uint32_t *) (FLASH_BASE+APP_BANK1_BOOT_INFO_ADDR+APP_BANK_INFO_INDEX));
		}
	}          
EXIT:
	if(bank0_info_flag == 0 && bank1_info_flag == 0) {
		//all bank is invalid
		return 0xFF;
	}
	else {
		if(bank0_info_flag >= bank1_info_flag) {
			return 0;
		}
		else {
			return 1;
		}
	}
}


void otaFlash_Init(void)
{
	uint32_t bankInfoIndex_cur;
	uint8 bank_index;
	otaFlashCtl.bankBootInfoHeader.flag = 0xAA55;
	otaFlashCtl.bankBootInfoHeader.partitionNum = 0;
	otaFlashCtl.bankBootInfoHeader.crc16Checksum = 0xFFFF;
	
	bank_index = ota_check_boot_bank();
	if(bank_index == 0) {
		bankInfoIndex_cur = *((volatile uint32_t *) (FLASH_BASE+APP_BANK0_BOOT_INFO_ADDR+APP_BANK_INFO_INDEX));
		otaFlashCtl.bankBootInfo_baseAddress = APP_BANK1_BOOT_INFO_ADDR;
		otaFlashCtl.bankApp_baseAddress = APP_BANK1_BIN_ADDR;
		otaFlashCtl.bankBootInfoHeader.bankInfoIndex = bankInfoIndex_cur + 1;
	}
	else if(bank_index == 1) {
		bankInfoIndex_cur = *((volatile uint32_t *) (FLASH_BASE+APP_BANK1_BOOT_INFO_ADDR+APP_BANK_INFO_INDEX));
		otaFlashCtl.bankBootInfo_baseAddress = APP_BANK0_BOOT_INFO_ADDR;
		otaFlashCtl.bankApp_baseAddress = APP_BANK0_BIN_ADDR;
		otaFlashCtl.bankBootInfoHeader.bankInfoIndex = bankInfoIndex_cur + 1;
	}
	else {
		otaFlashCtl.bankBootInfo_baseAddress = APP_BANK1_BOOT_INFO_ADDR;
		otaFlashCtl.bankApp_baseAddress = APP_BANK1_BIN_ADDR;
		otaFlashCtl.bankBootInfoHeader.bankInfoIndex = 1;
	}
	otaFlashCtl.bankBootInfoSection_cur.flashOffset = otaFlashCtl.bankApp_baseAddress;
	otaFlashCtl.bankBootInfoSection_cur.partitionSize = 0;
	otaFlashCtl.bankBootInfoSection_cur.crc16Checksum = 0xFFFF;
	otaFlashCtl.bankBootInfoSection_cur_update = 0;
}

void otaFlash_SyncPartition(void)
{
	uint32_t offset;
	if(otaFlashCtl.bankBootInfoSection_cur_update) {
		offset = otaFlashCtl.bankBootInfo_baseAddress + (otaFlashCtl.bankBootInfoHeader.partitionNum)*0x10;
		HalFlashWrite(offset,(uint8_t *)&otaFlashCtl.bankBootInfoSection_cur, 0x10);
		otaFlashCtl.bankBootInfoSection_cur_update = 0;
	}
}

void otaFlash_NewPartition(uint32_t runAddr)
{
	if(otaFlashCtl.bankBootInfoHeader.partitionNum != 0) {
		//save previous bank boot info section
		otaFlash_SyncPartition();
	}
	if(((otaFlashCtl.bankBootInfoSection_cur.flashOffset + otaFlashCtl.bankBootInfoSection_cur.partitionSize)&0xFFF) != 0) {
		otaFlashCtl.bankBootInfoSection_cur.flashOffset = ((otaFlashCtl.bankBootInfoSection_cur.flashOffset + otaFlashCtl.bankBootInfoSection_cur.partitionSize)&0xFFFFF000) + 0x1000;
	}
	else {
		otaFlashCtl.bankBootInfoSection_cur.flashOffset = (otaFlashCtl.bankBootInfoSection_cur.flashOffset + otaFlashCtl.bankBootInfoSection_cur.partitionSize);
	}
	otaFlashCtl.bankBootInfoSection_cur.partitionSize = 0;
	otaFlashCtl.bankBootInfoSection_cur.runAddress = runAddr;
	otaFlashCtl.bankBootInfoSection_cur.crc16Checksum = 0xFFFF;
	otaFlashCtl.bankBootInfoHeader.partitionNum++;
	otaFlashCtl.bankBootInfoSection_cur_update = 1;
}



/**
* @fn ErrCode_t otaFlash_WriteData(uint8_t *buf, uint32_t len)
* @brief write data to OTA section.
* @param[buf] data buffer.
* @param[len] data length, the maximum value is 256.
* @return ErrCode_t:return ERR_NONE when the operation is complete
*/
ErrCode_t otaFlash_WriteData(uint8_t *buf, uint32_t len)
{
	uint32_t offset;
	uint32_t wrLen;
	uint8_t *ptr;
	//uint8_t logBuf[20] = {0};
	offset = otaFlashCtl.bankBootInfoSection_cur.flashOffset+otaFlashCtl.bankBootInfoSection_cur.partitionSize;
	ptr = buf;
	if(((offset+len-1)&0xFFFFFF00) != (offset&0xFFFFFF00)) {
		wrLen = 0x100 - (offset&0xFF);
		if((offset&0xFFF) == 0) {
			HalFlashErase(offset>>12);
		}
		HalFlashWrite(offset, ptr, wrLen);
		offset+=wrLen;
		ptr+=wrLen;
		wrLen = len-wrLen;
	}
	else {
		wrLen = len;
	}
	if((offset&0xFFF) == 0) {
		HalFlashErase(offset>>12);
	}
	HalFlashWrite(offset, ptr, wrLen);
	//delay_ms(5);
	//offset = otaFlashCtl.bankBootInfoSection_cur.flashOffset+otaFlashCtl.bankBootInfoSection_cur.partitionSize;
	//HalFlashRead(offset, logBuf, len);
	//if(osal_memcmp(logBuf, buf, len) == 0) {
	//	LOG("ERR\r\n");
	//}
	otaFlashCtl.bankBootInfoSection_cur.crc16Checksum = calcCrc16((int8 *)buf, len, otaFlashCtl.bankBootInfoSection_cur.crc16Checksum);
	otaFlashCtl.bankBootInfoSection_cur.partitionSize += len;
	return ERR_NONE;
}

ErrCode_t otaFlash_CalculateCRC16(uint8_t partitionNum, uint16_t crcValue)
{
	BankBootInfoSection_t selSection;
	uint32_t i, len;
	uint16_t crc = 0xffff;
	
	HalFlashRead(otaFlashCtl.bankBootInfo_baseAddress + (partitionNum+1)*0x10, (uint8_t *)&selSection, sizeof(selSection));
	for(i=0; i< selSection.partitionSize; i+=sizeof(otaFlashCtl.flashBuf)) {
		len = selSection.partitionSize-i;
		if(len > sizeof(otaFlashCtl.flashBuf)) {
			len = sizeof(otaFlashCtl.flashBuf);
		}
		HalFlashRead(selSection.flashOffset+i, otaFlashCtl.flashBuf, len);
		crc = calcCrc16((int8 *)otaFlashCtl.flashBuf, len, crc);
	}
	LOG("CheckCRC=%x,DownCRC=%x,SetCRC=%x\r\n",crc, selSection.crc16Checksum, crcValue);
	if(crc == crcValue && crc == selSection.crc16Checksum) {
		return ERR_NONE;
	}
	return ERR_CHECK;
}

ErrCode_t otaFlash_ActivateImage(void)
{
	BankBootInfoSection_t selSection;
	uint16_t i;
	uint16_t crc = 0xffff;
	if(otaFlashCtl.bankBootInfoHeader.partitionNum != 0) {
		//save previous bank boot info section
		otaFlash_SyncPartition();
	}
	for(i=0; i<otaFlashCtl.bankBootInfoHeader.partitionNum; i++) {
		HalFlashRead(otaFlashCtl.bankBootInfo_baseAddress + (i+1)*0x10, (uint8_t *)&selSection, sizeof(selSection));
		crc = calcCrc16((int8 *)&selSection, sizeof(selSection), crc);
	}
	otaFlashCtl.bankBootInfoHeader.crc16Checksum = crc;
	HalFlashWrite(otaFlashCtl.bankBootInfo_baseAddress,(uint8_t *)&otaFlashCtl.bankBootInfoHeader, sizeof(otaFlashCtl.bankBootInfoHeader));
	return ERR_NONE;
}

ErrCode_t otaFlash_DeactiveImage(void)
{
	HalFlashErase(otaFlashCtl.bankBootInfo_baseAddress>>12);
	return ERR_NONE;
}




