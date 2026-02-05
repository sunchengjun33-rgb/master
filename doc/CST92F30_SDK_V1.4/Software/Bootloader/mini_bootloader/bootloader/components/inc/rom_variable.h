/**
  ******************************************************************************
  * @file    fw_func_addr.h
  * @version V1.00
  * @date    2018.8.3
  * @brief   firmware functions address in MaskROM
  *          
  * @details 
  * @note
  *
  ******************************************************************************
  */
    
#ifndef __ROM_DATA_ADDR_H
#define __ROM_DATA_ADDR_H
/* Exported constants --------------------------------------------------------*/
/** 
  * @brief MaskROM variables address
  */

extern const uint8_t gapServiceUUID[2];
extern const uint8_t gattServiceUUID[2];

/**
 * GATT Attribute Types
 */
extern const uint8_t primaryServiceUUID[2];
extern const uint8_t secondaryServiceUUID[2];
extern const uint8_t includeUUID[2];
extern const uint8_t characterUUID[2];

/**
 * GATT Characteristic Descriptors
 */
extern const uint8_t charExtPropsUUID[2];
extern const uint8_t charUserDescUUID[2];
extern const uint8_t clientCharCfgUUID[2];
extern const uint8_t servCharCfgUUID[2];
extern const uint8_t charFormatUUID[2];
extern const uint8_t charAggFormatUUID[2];
extern const uint8_t validRangeUUID[2];
extern const uint8_t extReportRefUUID[2];
extern const uint8_t reportRefUUID[2];

/**
 * GATT Characteristic Types
 */
extern const uint8_t deviceNameUUID[2];
extern const uint8_t appearanceUUID[2];
extern const uint8_t periPrivacyFlagUUID[2];
extern const uint8_t reconnectAddrUUID[2];
extern const uint8_t periConnParamUUID[2];
extern const uint8_t serviceChangedUUID[2];



#endif /* __ROM_DATA_ADDR_H */
/********************** (C) COPYRIGHT CHIPSEA TECHNOLOGIES *****END OF FILE****/

