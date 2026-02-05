#include "cst92f30.h"
#include "osal.h"
#include "flash.h"

/**
* @fn void HalFlashInit(void)
* @brief flash Initialization function.
* @param NONE.
* @return NONE.
*/
void HalFlashInit(void)
{
	REG_FLASH_SPIF_RFIFO_LENGTH = 0;
	REG_FLASH_SPIF_CTRL = 0x00;
	REG_FLASH_SPIF_CTRL = 0x32;
	REG_FLASH_SPIF_STATUS = 0x03;
	REG_FLASH_SPIF_CTRL = 0x07;
}

/**
* @fn static void HalFlashWriteEnable(void)
* @brief flash write enable function,static function
* @param NONE.
* @return NONE.
*/
static void HalFlashWriteEnable(void)
{
	WAIT_FLASH_IDLE();
	REG_FLASH_SPIF_RFIFO_LENGTH = 0;
	REG_FLASH_SPIF_DATA_FIFO_8 = FLASH_CMD_WRITE_ENABLE;
	WAIT_FLASH_IDLE();
}

/**
* @fn static void HalFlashWriteDisable(void)
* @brief flash write disable function,static function
* @param NONE.
* @return NONE.
*/
static void HalFlashWriteDisable(void)
{
	WAIT_FLASH_IDLE();
	REG_FLASH_SPIF_RFIFO_LENGTH = 0;
	REG_FLASH_SPIF_DATA_FIFO_8 = FLASH_CMD_WRITE_DISABLE;
	WAIT_FLASH_IDLE();
}

/**
* @fn static int HalFlashReadStatus(void)
* @brief flash read status function,static function
* @param NONE.
* @return int:flash current status.
*/
static int HalFlashReadStatus(void)
{
	uint32_t flashStatus = 0;
	WAIT_FLASH_IDLE();
	REG_FLASH_SPIF_RFIFO_LENGTH = 1;
	REG_FLASH_SPIF_DATA_FIFO_8 = FLASH_CMD_READ_STATUS;
	WAIT_FLASH_IDLE();
	flashStatus = REG_FLASH_SPIF_DATA_FIFO_8;
	return (flashStatus & 0xFF);
}

/**
* @fn static int HalFlashIsBusy(void)
* @brief flash check busy function,static function
* @param NONE.
* @return int:return 1 when flash is busy, otherwise return 0;
*/
static int HalFlashIsBusy(void)
{
	return (HalFlashReadStatus() & 0x01);
}

/**
* @fn void HalFlashRead(uint32_t offset, uint8_t *buf, uint32_t len)
* @brief flash read function.
* @param offset: read address in flash.
* @param buf: receive data buffer.
* @param len: receive data length.
* @return NONE.
*/
void HalFlashRead(uint32_t offset, uint8_t *buf, uint32_t len)
{
	uint32_t pageIndex = 0;
	uint32_t pageNumber = (len + FLASH_PAGE_WRITE_SIZE - 1) / FLASH_PAGE_WRITE_SIZE;
	uint32_t readIndex = 0;

	uint8_t i = 0;
	uint8_t pageSize = 0;
	uint32_t reaadAddress = 0;
	uint32_t sendReadAddress = 0;
	for (pageIndex = 0; pageIndex < pageNumber; pageIndex++)
	{
		pageSize = ((len - readIndex) > FLASH_PAGE_WRITE_SIZE) ? FLASH_PAGE_WRITE_SIZE : (len - readIndex);
		reaadAddress = offset + readIndex;
		sendReadAddress = (reaadAddress & 0xff) << 16 | (reaadAddress & 0xff0000) >> 16 | (reaadAddress & 0xff00);

		WAIT_FLASH_IDLE();
		REG_FLASH_SPIF_RFIFO_LENGTH = pageSize;
		REG_FLASH_SPIF_DATA_FIFO_32 = (FLASH_CMD_READ_DATA | (sendReadAddress << 8));
		WAIT_FLASH_IDLE();

		for (i = 0; i < pageSize; i++)
		{
			buf[readIndex++] = REG_FLASH_SPIF_DATA_FIFO_8;
		}
	}
}

/**
* @fn static void HalFlashPageWrite64B(uint32_t offset, uint8_t *buf, uint16_t len)
* @brief flash write function. write length should be smaller than 64 bytes, write data should be in one page(256 bytes align).
* @param offset: write address in flash.
* @param buf: write data buffer.
* @param len: write data length.
* @return None.
*/
static void HalFlashPageWrite64B(uint32_t offset, uint8_t *buf, uint16_t len)
{
	uint32_t * writeBuf;
	uint32_t writeAddress;
	uint16_t i, remain, writeLen;
	uint32_t pageValue[FLASH_PAGE_WRITE_SIZE/4];
	
	if(((uint32_t)buf&0x03) == 0) 	//buf is align to 4 bytes, use the buf as write bufdirectly
	{		
		writeBuf = (uint32_t *)buf;
	}
	else 	//buf is not align to 4 bytes, should copy data to buf which is align to 4 bytes.
	{			
		writeBuf = pageValue;
		osal_memcpy(writeBuf, buf, len);
		osal_memset(((uint8_t *)writeBuf)+len, 0, FLASH_PAGE_WRITE_SIZE-len);
	}
	writeAddress = (offset & 0xff)<<16 | (offset &0xff0000)>>16 | (offset & 0xff00);
	
	while (HalFlashIsBusy());
	HalFlashWriteEnable(); //enable write
	
	writeLen = (len>>2);
	i=0;
	remain = len - (writeLen<<2);
	HAL_ENTER_CRITICAL_SECTION();
	
	REG_FLASH_SPIF_RFIFO_LENGTH = 0;
	REG_FLASH_SPIF_DATA_FIFO_32 = (FLASH_CMD_WRITE_DATA | (writeAddress << 8));
	while(i<writeLen) 
	{
		REG_FLASH_SPIF_DATA_FIFO_32 = writeBuf[i++];
	}
	switch(remain) 
	{
		case 1:
			REG_FLASH_SPIF_DATA_FIFO_8 = buf[len - 1];
			break;
		case 2:
			REG_FLASH_SPIF_DATA_FIFO_8 = buf[len - 2];
			REG_FLASH_SPIF_DATA_FIFO_8 = buf[len - 1];
			break;
		case 3:
			REG_FLASH_SPIF_DATA_FIFO_8 = buf[len - 3];
			REG_FLASH_SPIF_DATA_FIFO_8 = buf[len - 2];
			REG_FLASH_SPIF_DATA_FIFO_8 = buf[len - 1];
			break;
		default:
			break;
	}
	HAL_EXIT_CRITICAL_SECTION();
	
	while (HalFlashIsBusy());
	//HalFlashWriteDisable(); //diasble write
}

/**
* @fn ErrCode_t HalFlashWrite(uint32_t offset, uint8_t *buf, uint32_t len)
* @brief flash write function.
* @param offset: write address in flash.
* @param buf: write data buffer.
* @param len: write data length.
* @return ErrCode_t:return ERR_INVALID_PARAM when the input parameter is incorrect;
					return ERR_NONE when the operation is complete;
*/
ErrCode_t HalFlashWrite(uint32_t offset, uint8_t *buf, uint32_t len)
{
	uint32_t writtingLen, writePageLen;
	
	if ((offset & 0x7FFFF) < 0x2000 || (offset + len) > 0x7FFFF || len == 0)
	{
		return ERR_INVALID_PARAM;
	}
	if((offset & 0xffffff00) == ((offset+len-1) & 0xffffff00)) 	//data is in one page
	{	
		while(len > 0) 
		{
			writtingLen = len;
			if(writtingLen > FLASH_PAGE_WRITE_SIZE) 
			{
				writtingLen = FLASH_PAGE_WRITE_SIZE;
			}
			HalFlashPageWrite64B(offset, buf, writtingLen);
			offset += writtingLen;
			buf += writtingLen;
			len -= writtingLen;
		}
	}
	else 	//data is not in one page
	{	
		//write first page
		writePageLen = 0x100 - (offset & 0xFF);
		//LOG("first page:%d\n",writePageLen);
		while(writePageLen > 0) 
		{
			writtingLen = writePageLen;
			if(writtingLen > FLASH_PAGE_WRITE_SIZE) 
			{
				writtingLen = FLASH_PAGE_WRITE_SIZE;
			}
			HalFlashPageWrite64B(offset, buf, writtingLen);
			offset += writtingLen;
			buf += writtingLen;
			len -= writtingLen;
			writePageLen -= writtingLen;
		}
		//write middle page
		//LOG("middle page\n");
		while(len >= 0x100) 
		{
			HalFlashPageWrite64B(offset, buf, 64);
			HalFlashPageWrite64B(offset+64, buf+64, 64);
			HalFlashPageWrite64B(offset+128, buf+128, 64);
			HalFlashPageWrite64B(offset+192, buf+192, 64);
			offset += 0x100;
			buf += 0x100;
			len -= 0x100;
		}
		//write end page
		writePageLen = len;
		//LOG("end page:%d\n",writePageLen);
		while(writePageLen > 0) 
		{
			writtingLen = writePageLen;
			if(writtingLen > FLASH_PAGE_WRITE_SIZE) 
			{
				writtingLen = FLASH_PAGE_WRITE_SIZE;
			}
			HalFlashPageWrite64B(offset, buf, writtingLen);
			offset += writtingLen;
			buf += writtingLen;
			len -= writtingLen;
			writePageLen -= writtingLen;
		}
	}
	return ERR_NONE;
}

/**
* @fn ErrCode_t HalFlashErase(uint32_t sectorNum)
* @brief erase one sector(4K byte) from falsh.
* @param sectorNum: erase sector number.
* @return ErrCode_t:return ERR_INVALID_PARAM when the input parameter is incorrect;
					return ERR_NONE when the operation is complete;
*/
ErrCode_t HalFlashErase(uint32_t sectorNum)
{
	if (sectorNum < 2)
	{
		return ERR_INVALID_PARAM;
	}

	int eraseAddress = (sectorNum << 12);
	int sendEraseAddress = 0;
	while (HalFlashIsBusy())
		;
	HalFlashWriteEnable(); //enable write
	REG_FLASH_SPIF_RFIFO_LENGTH = 0;
	sendEraseAddress = ((eraseAddress & 0xff) << 16 | (eraseAddress & 0xff0000) >> 16 | (eraseAddress & 0xff00));
	REG_FLASH_SPIF_DATA_FIFO_32 = (FLASH_CMD_ERASE_SECTOR | (sendEraseAddress << 8));
	while (HalFlashIsBusy())
		;
	HalFlashWriteDisable(); //diasble write

	return ERR_NONE;
}

/**
* @fn void HalFlashUniqueIdRead(uint8_t *uid)
* @brief read unique ID of flash.
* @param uid: receive unique id.
* @return NONE.
*/
void HalFlashUniqueIdRead(uint8_t *uid)
{
	WAIT_FLASH_IDLE();
	REG_FLASH_SPIF_RFIFO_LENGTH = 24;
	REG_FLASH_SPIF_DATA_FIFO_8 = FLASH_CMD_READ_UNIQUE_ID;
	REG_FLASH_SPIF_DATA_FIFO_8 = 0;
	REG_FLASH_SPIF_DATA_FIFO_8 = 0;
	REG_FLASH_SPIF_DATA_FIFO_8 = 0;
	WAIT_FLASH_IDLE();

	uint32_t index = 0;
	for (index = 0; index < 24; index++)
	{
		if ((index >= 5) && (index < 21))
		{
			uid[index - 5] = REG_FLASH_SPIF_DATA_FIFO_8;
		}
		else
		{
			uint8_t tempData = REG_FLASH_SPIF_DATA_FIFO_8;
		}
	}
}

/**
* @fn void HalFlashDeviceIdRead(uint8_t *id)
* @brief read device ID of flash.
* @param uid: receive device id.
* @return NONE.
*/
void HalFlashDeviceIdRead(uint8_t *id)
{
	WAIT_FLASH_IDLE();
	REG_FLASH_SPIF_RFIFO_LENGTH = 3;
	REG_FLASH_SPIF_DATA_FIFO_8 = FLASH_CMD_READ_ID;
	WAIT_FLASH_IDLE();
	id[0] = REG_FLASH_SPIF_DATA_FIFO_8;
	id[1] = REG_FLASH_SPIF_DATA_FIFO_8;
	id[2] = REG_FLASH_SPIF_DATA_FIFO_8;
}
