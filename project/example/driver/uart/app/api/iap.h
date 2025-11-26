#ifndef __IAP_H_
#define __IAP_H_

#include "stdint.h"
#include "xc6xxx.h"

#define IAP_DATA_LOG_ENABLE   0

#define IAP_DATA_POS          9

#define IAP_APP_ADDR          (1024 * 8)
#define BOOT2_SIZE            (1024 * 8)
#define XIP_FLASH_ADDR        (0x11000000)

#define IAP_BUFF_SIZE         (4126)
#define FLASH_WRITE_BUFF_SIZE 4096

#define OTA_PARAM_ADDR        ((8 * 1024) - 512)

#define PARAM_CNT             5

typedef struct
{
    uint8_t buff[IAP_BUFF_SIZE];
    uint16_t index;
    uint16_t packet_all;
    uint16_t cur_packet_idx;
    uint16_t cur_packet_checksum;
} uart_iap_t;

typedef struct
{
    uint32_t Status;  /**/
    uint32_t SoftVer; /**/
    uint32_t ACheck;  /*crc32*/
    uint32_t AAddr;   /*sector align*/
    uint32_t ALen;    /*page align*/
    uint32_t BCheck;  /**/
    uint32_t BAddr;   /**/
    uint32_t BLen;    /**/
    uint32_t ALoadAddr;
    uint32_t BLoadAddr;
    uint32_t RESERVED0[2];
} PARAM_UNIT;

typedef struct
{
    PARAM_UNIT ParamUnit[PARAM_CNT];
    uint32_t ParamCrc32;
    uint32_t RESERVED1[3];
} sBOOT_MESSAGE;

void iap_run(void);
#endif
