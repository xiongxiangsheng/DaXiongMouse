/**
 ****************************************************************************************
 *
 * @file ota_server.h
 *
 * @brief Custom Server  profile database definitions.
 *
 * Copyright (c) 2022 - 2025, XinChip
 * All rights reserved.
 *
 ****************************************************************************************
 */
#ifndef _OTA_SERVER_H_
#define _OTA_SERVER_H_

#include "app_task.h"
#include "dbg.h"
#include "gatt.h"
#include "gatt_msg.h"
#include "rwble_hl_config.h"
#include "xc6xxx.h"
#include "xc_gatt_server_api.h"

#define OTA_SVC_UUID                                                           \
    {                                                                          \
        0xFA, 0x34, 0x9B, 0x5F, 0x80, 0x00, 0x00, 0x80, 0x00, 0x10, 0x00,      \
            0x00, 0x10, 0xFF, 0x00, 0x00                                       \
    }
#define OTA_SVC_TX_CHAR_UUID                                                   \
    0xFB, 0x34, 0x9B, 0x5F, 0x80, 0x00, 0x00, 0x80, 0x00, 0x10, 0x00, 0x00,    \
        0x11, 0xFF, 0x00, 0x00
#define OTA_SVC_RX_CHAR_UUID                                                   \
    0xFB, 0x34, 0x9B, 0x5F, 0x80, 0x00, 0x00, 0x80, 0x00, 0x10, 0x00, 0x00,    \
        0x12, 0xFF, 0x00, 0x00

#define OTA_SVC_RX_CHAR_VAL_MAX_LENGTH (512)
#define OTA_SVC_TX_CHAR_VAL_MAX_LENGTH (512)

enum ota_svc
{
    OTA_SVC_DECL = 0,
    OTA_SVC_RX_CHAR_DECL_CHAR,
    OTA_SVC_RX_CHAR_VAL,
    OTA_SVC_TX_CHAR_DECL_CHAR,
    OTA_SVC_TX_CHAR_VAL,
    OTA_SVC_TX_CHAR_CFG,
};
uint8_t ota_svc_add(void);
uint8_t ota_slave_send_data(uint8_t *data, uint8_t len, uint8_t att_idx);
#endif // _OTA_SERVER_H_
