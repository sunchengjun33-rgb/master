#ifndef __RF_LIB_H
#define __RF_LIB_H
#include "rcc.h"
#include "common.h"


/*******************************************************************************
 * Global Var
 */
 extern volatile uint8_t g_rfPhyTxPower;           //** rf pa output power setting [0x00 0x1f]  **//
 extern volatile uint8_t g_rfPhyPktFmt;            //** rf_phy pkt format config                **//
 extern volatile int8_t  g_rfPhyFreqOffSet;

 extern volatile SysClkSrc_t g_system_clk;
/*******************************************************************************
 * MACRO
 */
#define SDK_VER_MAJOR 1						//  major version
#define SDK_VER_MINOR 4						//  minor version

/*******************************************************************************
 * CONSTANTS
 */

#define RF_PHY_DTM_SYNC_WORD                        0x71764129
#define RF_PHY_DTM_PRBS9_SEED                       0xffffffff
#define RF_PHY_DTM_CRC_WT                           0x00555555
 
 //g_rfPhyPktFmt: frame type
#define PKT_FMT_ZIGBEE                              0
#define PKT_FMT_BLE1M                               1
#define PKT_FMT_BLE2M                               2
#define PKT_FMT_BLR500K                             3
#define PKT_FMT_BLR125K                             4

//g_rfPhyTxPower: tx power definition
#define RF_PHY_TX_POWER_EXTRA_MAX                   0x3f
#define RF_PHY_TX_POWER_MAX                         0x1f
#define RF_PHY_TX_POWER_MIN                         0x00

#define RF_PHY_TX_POWER_5DBM                        0x17
#define RF_PHY_TX_POWER_4DBM                        0x12
#define RF_PHY_TX_POWER_3DBM                        0x0f
#define RF_PHY_TX_POWER_0DBM                        0x0a

#define RF_PHY_TX_POWER_N3DBM                       0x06
#define RF_PHY_TX_POWER_N5DBM                       0x05
#define RF_PHY_TX_POWER_N6DBM                       0x04

#define RF_PHY_TX_POWER_N10DBM                      0x03
#define RF_PHY_TX_POWER_N15DBM                      0x02
#define RF_PHY_TX_POWER_N20DBM                      0x01

//g_rfPhyFreqOffSet: frequency offset setting
#define RF_PHY_FREQ_FOFF_00KHZ                      0
#define RF_PHY_FREQ_FOFF_20KHZ                      5
#define RF_PHY_FREQ_FOFF_40KHZ                      10
#define RF_PHY_FREQ_FOFF_60KHZ                      15
#define RF_PHY_FREQ_FOFF_80KHZ                      20
#define RF_PHY_FREQ_FOFF_100KHZ                     25
#define RF_PHY_FREQ_FOFF_120KHZ                     30
#define RF_PHY_FREQ_FOFF_140KHZ                     35
#define RF_PHY_FREQ_FOFF_160KHZ                     40
#define RF_PHY_FREQ_FOFF_180KHZ                     45
#define RF_PHY_FREQ_FOFF_200KHZ                     50
#define RF_PHY_FREQ_FOFF_N20KHZ                     -5
#define RF_PHY_FREQ_FOFF_N40KHZ                     -10
#define RF_PHY_FREQ_FOFF_N60KHZ                     -15
#define RF_PHY_FREQ_FOFF_N80KHZ                     -20
#define RF_PHY_FREQ_FOFF_N100KHZ                    -25
#define RF_PHY_FREQ_FOFF_N120KHZ                    -30
#define RF_PHY_FREQ_FOFF_N140KHZ                    -35
#define RF_PHY_FREQ_FOFF_N160KHZ                    -40
#define RF_PHY_FREQ_FOFF_N180KHZ                    -45
#define RF_PHY_FREQ_FOFF_N200KHZ                    -50

//DCDC setting
#define DCDC_CONFIG_SETTING(x)                      subWriteReg(0x4000f014,18,15, x)
/*******************************************************************************
 * FUNCION DEFINE
 */
void        rf_phy_direct_test  (void);
void        rf_phy_set_txPower  (uint8 txPower);
void rf_phy_dtm_ext_acc_code_set(uint32 accCode);
void    rf_phy_dtm_ext_tx_singleTone(uint8_t txPower, uint8_t rfChnIdx,int8_t rfFoff ,uint32 testTimeUs);
void    rf_phy_dtm_ext_tx_modulation(uint8_t txPower, uint8_t rfChnIdx,int8_t rfFoff ,uint8_t pktType,uint32 testTimeUs);
void    rf_phy_dtm_ext_tx_mod_burst(uint8_t txPower, uint8_t rfChnIdx,int8_t rfFoff ,
                                                uint8_t pktType, uint8_t pktLength,uint32 txPktNum,uint32 txPktIntv);
void    rf_phy_dtm_ext_rx_demod_burst(uint8_t rfChnIdx,int8_t rfFoff,uint8_t pktLength,uint32 rxTimeOut,uint32 rxWindow,
                                                    uint16_t* rxEstFoff,uint8_t* rxEstRssi,uint8_t* rxEstCarrSens,uint16_t* rxPktNum);


void HalIncSystick(void);								//unit time is 0.625ms
uint32_t HalGetSystick(void);							//unit time is 0.625ms
uint32_t HalGetIntervMsFromSystick(uint32_t startTick);	//unit time is 0.625ms
void HalIncSecondTick(void);
uint32_t HalGetSecondTick(void);
void HalSetHclkValue(uint32_t value);
uint32_t HalGetHclkValue(void);
void HalSetPclkValue(uint32_t value);
uint32_t HalGetPclkValue(void);
void RegisterISR(IRQn_Type IRQn, void (*IRQn_Ptr)(void));
void DeregisterISR(IRQn_Type IRQn);

void hal_rom_code_init(void);
void init_config(void);
uint32_t clock_time_rtc(void);

void HalEnterProgrammingMode(void);
void saveTimerAlignParam(void);
void BtlibGetVersion(uint8_t* version_major, uint8_t* version_minor);



#endif

