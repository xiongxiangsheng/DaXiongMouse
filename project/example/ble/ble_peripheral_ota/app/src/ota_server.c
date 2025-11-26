
/**
 ****************************************************************************************
 *
 * @file ota_server.c
 *
 * @brief Custom Server  profile database definitions.
 *
 * Copyright (c) 2022 - 2025, XinChip
 * All rights reserved.p
 *
 ****************************************************************************************
 */
#include "rwip_config.h"

#if (BLE_APP_PRESENT)
#include "ota_protocol.h"
#include "ota_server.h"

uint8_t ota_srv_user_lid                       = GATT_INVALID_USER_LID;
uint16_t ota_svc_start_hdl                     = GATT_INVALID_HDL;
uint8_t ota_svc_tx_char_notify                 = DISABLE;
uint8_t ota_start_cmd[6]   = {0x00, 0x00, 0x00, 0x00, 0x01, 0x00};
static const gatt_att_desc_t ota_server_atts[] = {
    [OTA_SVC_DECL] =
        {
            .uuid = 0x00,
            0x28,
            .info     = GATT_ATT_RD_BIT | ATT_UUID(16),
            .ext_info = 0,
        },
    [OTA_SVC_RX_CHAR_DECL_CHAR] =
        {
            .uuid = 0x03,
            0x28,
            .info     = GATT_ATT_RD_BIT | ATT_UUID(16),
            .ext_info = 0,
        },
    [OTA_SVC_RX_CHAR_VAL] =
        {
            .uuid     = OTA_SVC_RX_CHAR_UUID,
            .info     = GATT_ATT_WC_BIT | GATT_ATT_RD_BIT | ATT_UUID(128),
            .ext_info = GATT_ATT_NO_OFFSET_BIT | OTA_SVC_RX_CHAR_VAL_MAX_LENGTH,
        },
    [OTA_SVC_TX_CHAR_DECL_CHAR] =
        {
            .uuid = 0x03,
            0x28,
            .info     = GATT_ATT_RD_BIT | ATT_UUID(16),
            .ext_info = 0,
        },
    [OTA_SVC_TX_CHAR_VAL] =
        {
            .uuid     = OTA_SVC_TX_CHAR_UUID,
            .info     = GATT_ATT_N_BIT | ATT_UUID(128),
            .ext_info = GATT_ATT_NO_OFFSET_BIT | OTA_SVC_TX_CHAR_VAL_MAX_LENGTH,
        },
    [OTA_SVC_TX_CHAR_CFG] =
        {
            .uuid = 0x02,
            0x29,
            .info     = GATT_ATT_RD_BIT | GATT_ATT_WR_BIT | ATT_UUID(16),
            .ext_info = 0,
        },
};

uint8_t ota_slave_send_data(uint8_t *data, uint8_t len, uint8_t att_idx);

uint16_t ota_srv_get_hdl_from_att_idx(uint8_t idx)
{
    return ota_svc_start_hdl + idx;
}

// This function is called when GATT server user has initiated event send to
// peer device or if an error occurs.
__STATIC void ota_svc_cb_event_sent(uint8_t conidx, uint8_t user_lid,
                                    uint16_t dummy, uint16_t status)
{
    LOGI("[%s] conidx:%d, usr_lid:%d, dummy:%d, status:%d \r\n", __func__,
         conidx, user_lid, dummy, status);
}

// This function is called when peer want to read local attribute database
// value.
__STATIC void ota_svc_cb_att_read_get(uint8_t conidx, uint8_t user_lid,
                                      uint16_t token, uint16_t hdl,
                                      uint16_t offset, uint16_t max_length)
{
    uint16_t status;
    uint8_t data[] = {0x12, 0x15, 0x46, 0x62};
    LOGI("[%s] conidx:%d, usr_lid:%d, token:%d, hdl:%d, offset:%d, "
         "max_length:%d \r\n",
         __func__, conidx, user_lid, token, hdl, offset, max_length);
    // Send result to peer device
    status = xc_ble_gatt_srv_read_cfm(conidx, user_lid, token, GAP_ERR_NO_ERROR,
                                      sizeof(data), sizeof(data), data);
    if (status != GATT_NO_ERROR) {
        LOGI_ERR("gatt_srv_read_cfm error 0x%x", status);
    }
}

// This function is called during a write procedure to modify attribute handle.
__STATIC void ota_svc_cb_att_val_set(uint8_t conidx, uint8_t user_lid,
                                     uint16_t token, uint16_t hdl,
                                     uint16_t offset, co_buf_t *p_data)
{
    uint16_t length = co_buf_data_len(p_data);
    uint16_t status;
    LOGI("[%s] conidx:%d, usr_lid:%d, token:%d, hdl:%d, offset:%d  \r\n",
         __func__, conidx, user_lid, token, hdl, offset);
    status =
        xc_ble_gatt_srv_write_cfm(conidx, user_lid, token, GAP_ERR_NO_ERROR);
    if (status != GATT_NO_ERROR) {
        LOGI_ERR("gatt_srv_write_cfm error 0x%x", status);
    }
    LOGI("length:%d data:\r\n", length);
    //    DUMP_DATA_PRINTF(co_buf_data(p_data), length);
    if (!memcmp(co_buf_data(p_data), ota_start_cmd, 6) || fotas_status.ota_status)
    {
        fotas_status.ota_status = 1;
        xc_fota_server_write_ind(co_buf_data(p_data), length);
    }
 
    // LOGI("hdl=%x  %x\r\n", hdl,
    // ota_srv_get_hdl_from_att_idx(OTA_SVC_TX_CHAR_CFG));
    if (hdl == ota_srv_get_hdl_from_att_idx(OTA_SVC_TX_CHAR_CFG)) {
        if ((co_buf_data(p_data)[1] == 0) && (co_buf_data(p_data)[0] == 0)) {
            ota_svc_tx_char_notify = DISABLE;
        } else {
            ota_svc_tx_char_notify = ENABLE;
            LOGI("ota_svc_tx_char_notify ENABLE\r\n");
            // uint8_t data[]            = {0x12, 0x13, 0x14};
            // ota_slave_send_data(data, sizeof(data), OTA_SVC_TX_CHAR_VAL);
        }
    }
}

static const gatt_srv_cb_t ota_src_cb = {
    .cb_event_sent   = ota_svc_cb_event_sent,
    .cb_att_read_get = ota_svc_cb_att_read_get,
    .cb_att_val_set  = ota_svc_cb_att_val_set,
};

uint8_t ota_svc_add(void)
{
    int nb_att = sizeof(ota_server_atts) / sizeof(ota_server_atts[0]);
    uint16_t status;
    uint8_t ota_svc_uuid[GATT_UUID_128_LEN] = OTA_SVC_UUID;
    status =
        xc_ble_gatt_user_srv_register(133, 0, &ota_src_cb, &ota_srv_user_lid);
    if (status != GATT_NO_ERROR) {
        LOGI_ERR("gatt_user_srv_register error 0x%x", status);
    }
    status = xc_ble_gatt_service_add(
        ota_srv_user_lid, GATT_UUID_128 << GATT_SVC_UUID_TYPE_LSB, ota_svc_uuid,
        nb_att, NULL, &(ota_server_atts[0]), nb_att, &ota_svc_start_hdl);
    if (status != GATT_NO_ERROR) {
        LOGI_ERR("xc_ble_gatt_service_add error 0x%x", status);
    }
    return status;
}

uint8_t ota_slave_send_data(uint8_t *data, uint8_t len, uint8_t att_idx)
{
    uint16_t status             = INVALID_DATA;
    struct app_env_tag *app_env = get_app_env();
    if (app_env->slave_connected && ota_svc_tx_char_notify) {
        status = xc_ble_gatt_srv_notify(
            app_env->slave_conidx, ota_srv_user_lid, 0,
            ota_srv_get_hdl_from_att_idx(att_idx), len, data);
        if (status != GATT_NO_ERROR) {
            LOGI_ERR("gatt_srv_notify error 0x%x", status);
        }
    }
    return status;
}

#endif // (BLE_APP_PRESENT)
