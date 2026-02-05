#ifndef _FLASH_H_
#define _FLASH_H_

#include "types.h"
#include "hal_mcu.h"

/**
* @def
* @brief flash register address
* Details.
*/
#define ADDR_FLASH_SPIF_DATA_FIFO 0x11080000
#define ADDR_FLASH_SPIF_WFIFO_DEPTH 0x11080080
#define ADDR_FLASH_SPIF_RFIFO_DEPTH 0x11080084
#define ADDR_FLASH_SPIF_RFIFO_LENGTH 0x11080088
#define ADDR_FLASH_SPIF_CTRL 0x1108008C
#define ADDR_FLASH_SPIF_STATUS 0x11080090
#define ADDR_FLASH_SPIF_INTEN 0x11080094
#define ADDR_FLASH_SPIF_DEBUG 0x11080098

/**
* @def
* @brief flash register
* Details.
*/
#define REG_FLASH_SPIF_DATA_FIFO_32 (*((volatile unsigned int *)(ADDR_FLASH_SPIF_DATA_FIFO)))
#define REG_FLASH_SPIF_DATA_FIFO_8 (*((volatile unsigned char *)(ADDR_FLASH_SPIF_DATA_FIFO)))
#define REG_FLASH_SPIF_WFIFO_DEPTH (*((volatile unsigned int *)(ADDR_FLASH_SPIF_WFIFO_DEPTH)))
#define REG_FLASH_SPIF_RFIFO_DEPTH (*((volatile unsigned int *)(ADDR_FLASH_SPIF_RFIFO_DEPTH)))
#define REG_FLASH_SPIF_RFIFO_LENGTH (*((volatile unsigned int *)(ADDR_FLASH_SPIF_RFIFO_LENGTH)))
#define REG_FLASH_SPIF_CTRL (*((volatile unsigned int *)(ADDR_FLASH_SPIF_CTRL)))
#define REG_FLASH_SPIF_STATUS (*((volatile unsigned int *)(ADDR_FLASH_SPIF_STATUS)))
#define REG_FLASH_SPIF_INTEN (*((volatile unsigned int *)(ADDR_FLASH_SPIF_INTEN)))
#define REG_FLASH_SPIF_DEBUG (*((volatile unsigned int *)(ADDR_FLASH_SPIF_DEBUG)))

/**
* @def
* @brief flash page write size
* Details.
*/
#define FLASH_PAGE_WRITE_SIZE 64

/**
* @def
* @brief flash operat command
* Details.
*/
typedef enum
{
	FLASH_CMD_WRITE_ENABLE = 0x06,   //!<flash  operating command :enable write
	FLASH_CMD_WRITE_DISABLE = 0x04,  //!<flash  operating command :disable write
	FLASH_CMD_READ_STATUS = 0x05,	 //!<flash  operating command :read current status
	FLASH_CMD_READ_DATA = 0x03,		 //!<flash  operating command :read data
	FLASH_CMD_WRITE_DATA = 0x02,	 //!<flash  operating command :write data
	FLASH_CMD_ERASE_SECTOR = 0x20,   //!<flash  operating command :sector erase
	FLASH_CMD_READ_ID = 0x9F,		 //!<flash  operating command :read device id
	FLASH_CMD_READ_UNIQUE_ID = 0x4B, //!<flash  operating command :reaad unique id
} FlashCommand_t;

/**
* @def
* @brief wait flash idle
* Details.
*/
#define WAIT_FLASH_IDLE()                       \
	{                                           \
		while (!(REG_FLASH_SPIF_STATUS & 0x04)) \
			;                                   \
	}

/**
* @fn void HalFlashInit(void)
* @brief flash Initialization function.
* @param NONE.
* @return NONE.
*/
void HalFlashInit(void);

/**
* @fn void HalFlashRead(uint32_t offset, uint8_t *buf, uint32_t len)
* @brief flash read function.
* @param[offset] read address in flash.
* @param[buf] receive data buffer.
* @param[len] receive data length.
* @return NONE.
*/
void HalFlashRead(uint32_t offset, uint8_t *buf, uint32_t len);

/**
* @fn ErrCode_t HalFlashWrite(uint32_t offset, uint8_t *buf, uint32_t len)
* @brief flash write function.
* @param offset: write address in flash.
* @param buf: write data buffer.
* @param len: write data length.
* @return ErrCode_t:return ERR_INVALID_PARAM when the input parameter is incorrect;
					return ERR_NONE when the operation is complete;
*/
ErrCode_t HalFlashWrite(uint32_t offset, uint8_t *buf, uint32_t len);

/**
* @fn ErrCode_t HalFlashErase(uint32_t sectorNum)
* @brief erase one sector(4K byte) from falsh.
* @param[sectorNum] erase sector number.
* @return ErrCode_t:return ERR_INVALID_PARAM when the input parameter is incorrect;
					return ERR_NONE when the operation is complete;
*/
ErrCode_t HalFlashErase(uint32_t sectorNum);

/**
* @fn void HalFlashUniqueIdRead(uint8_t *uid)
* @brief read unique ID of flash.
* @param[uid] receive unique id.
* @return NONE.
*/
void HalFlashUniqueIdRead(uint8_t *uid);

/**
* @fn void HalFlashDeviceIdRead(uint8_t *id)
* @brief read device ID of flash.
* @param[uid] receive device id.
* @return NONE.
*/
void HalFlashDeviceIdRead(uint8_t *id);

#endif
