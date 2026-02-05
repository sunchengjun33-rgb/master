#ifndef __BOARD_H
#define __BOARD_H

#define DEFAULT_UART_BAUD   115200

#define REG_RTC_CC1                (*((volatile unsigned int *)(0x4000f030)))

typedef enum{
    OTA_NORMAL = 0,
    OTA_START,
}ota_status;

void HalBoardInitOTA(void);
void BootOTAMain(void);

#endif

