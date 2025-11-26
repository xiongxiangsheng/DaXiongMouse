
/**
 ****************************************************************************************
 *
 * @file app_hid.c
 *
 * @brief Hid profile database definitions.
 *
 * Copyright (c) 2022 - 2025, XinChip
 * All rights reserved.p
 *
 ****************************************************************************************
 */
#include "rwip_config.h"
#if (BLE_APP_PRESENT)
#include "app_hid.h"
//#include "ota_m4.h"
#include "app_sys_config.h"

uint8_t hid_user_lid                             = GATT_INVALID_USER_LID;
uint16_t hid_svc_start_hdl                       = GATT_INVALID_HDL;
uint8_t report_notify[MAX_HID_REPORT] ={0};
static uint8_t report_map_rd_cnt = 0;


const uint8_t hid_descriptor_keyboard_boot_mode[] =
{
#if 1
    0x05, 0x01,              // Usage Page (Generic Desktop Ctrls)
    0x09, 0x06,              // Usage (Keyboard)
    0xA1, 0x01,              // Collection (Application)
    0x85, KEYBOARD_REPORT_ID,//   Report ID (1)

    0x05, 0x07,              //   Usage Page (Kbrd/Keypad)
    0x19, 0xE0,              //   Usage Minimum (0xE0)
    0x29, 0xE7,              //   Usage Maximum (0xE7)
    0x15, 0x00,              //   Logical Minimum (0)S
    0x25, 0x01,              //   Logical Maximum (1)
    0x75, 0x01,              //   Report Size (1)
    0x95, 0x08,              //   Report Count (8)
    0x81, 0x02,              //   Input (Data,Var,Abs,No Wrap,Linear,Preferred State,No Null Position)
    0x95, 0x01,              //   Report Count (1)
    0x75, 0x08,              //   Report Size (8)
    0x81, 0x01,              //   Input (Const,Array,Abs,No Wrap,Linear,Preferred State,No Null Position)



    0x95, 0x05,              //   Report Count (5)
    0x75, 0x01,              //   Report Size (1)
    0x05, 0x08,              //   Usage Page (LEDs)
    0x19, 0x01,              //   Usage Minimum (Num Lock)
    0x29, 0x03,              //   Usage Maximum (Scroll Lock)
    0x91, 0x02,              //   Output (Data,Var,Abs,No Wrap,Linear,Preferred State,No Null Position,Non-volatile)
    0x95, 0x03,              //   Report Count (3)
    0x75, 0x01,              //   Report Size (1)
    0x91, 0x01,              //   Output (Const,Array,Abs,No Wrap,Linear,Preferred State,No Null Position,Non-volatile)


    0x95, 0x06,              //   Report Count (6)
    0x75, 0x08,              //   Report Size (8)
    0x15, 0x00,              //   Logical Minimum (0)
    0x26, 0xFF, 0x00,        //   Logical Maximum (255)
    0x05, 0x07,              //   Usage Page (Kbrd/Keypad)
    0x19, 0x00,              //   Usage Minimum (0x00)
    0x2A, 0xFF, 0x00,        //   Usage Maximum (0xFF)
    0x81, 0x00,              //   Input (Data,Array,Abs,No Wrap,Linear,Preferred State,No Null Position)
    0xC0,                    // End Collection
/////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////
//    0x05, 0x01,       // Usage Page (Generic Desktop)
//    0x09, 0x80,       // Usage (System Control)
//    0xA1, 0x01,       // Collection
//    0x85, SYS_CONTROL_REPORT_ID,       // Report ID (4)




//    0x19, 0x00,       // Usage Minimum (0)
//    0x29, 0xff,  		// Usage Maximum (255)
//    0x15, 0x00,       // Logical Minimum (0)
//    0x25, 0xff,  			// Logical Maximum (255)
//    0x75, 0x08,       // Report Size (8)
//    0x95, 0x01,       // Report Count (1)
//    0x81, 0x00,       // Input (Data, Array, Absolute)
//    0xC0,             // End Collection
/////////////////////////////////////////////////////////////////////////
//    0x05, 0x0C,        // Usage Page (Consumer)
//    0x09, 0x01,        // Usage (Consumer Control)
//    0xA1, 0x01,        // Collection (Application)
//    0x85, COUSTOM_CONTROL_REPORT_ID,//   Report ID (3)
//    0x75, 0x10,        //   Report Size (16)
//    0x95, 0x01,        //   Report Count (1)
//    0x15, 0x00,        //   Logical Minimum (0)
//    0x26, 0x88, 0x08,  //   Logical Maximum (652)
//    0x19, 0x00,        //   Usage Minimum (Unassigned)
//    0x2A, 0x88, 0x08,  //   Usage Maximum (AC Send)
//    0x81, 0x00,        //   Input (Data,Array,Abs,No Wrap,Linear,Preferred State,No Null Position)
//    0xC0,              // End Collection


    0x05, 0x0C,        // Usage Page (Consumer)
    0x09, 0x01,        // Usage (Consumer Control)
    0xA1, 0x01,        // Collection (Application)
    0x85, COUSTOM_CONTROL_REPORT_ID,        //   Report ID (3)

    0x15, 0x00,        //   Logical Minimum (0)
    0x25, 0x01,        //   Logical Maximum (1)
    0x75, 0x01,        //   Report Size (1)
    0x95, 0x16,        //   Report Count (22)


    0x0A, 0x23, 0x02,  //   Usage (AC HOME)								0x00 00 00 01  主页
    0x0A, 0x24, 0x02,  //   Usage (AC BACK)								0x00 00 00 02  返回
    0x0A, 0x25, 0x02,  //   Usage (AC FORWARD)						0x00 00 00 04
    0x0A, 0x21, 0x02,  //   Usage (AC SEARCH)							0x00 00 00 08  搜索
    0x0A, 0x83, 0x01,  //   Usage (MUSIC)									0x00 00 00 10  音乐播放器
    0x0A, 0x96, 0x01,  //   Usage (BROWSER)								0x00 00 00 20
    0x0A, 0x8A, 0x01,  //   Usage (EMAIL)									0x00 00 00 40  邮件
    0x0A, 0x9e, 0x01,  //   Usage (CALCULATOR)						0x00 00 00 80


    0x0A, 0x94, 0x01,  //   Usage (MY COMPUTER)						0x00 00 01 00 我的电脑
    0x0A, 0x2A, 0x02,  //   Usage (MY BOOKMARKS)					0x00 00 02 00 收藏
    0x09, 0xB5,        //   Usage (Next Track)						0x00 00 04 00 下一曲
    0x09, 0xCD,        //   Usage (PAUSE/PLAY)						0x00 00 08 00  播放
    0x09, 0xB6,        //   Usage (Previous Track)				0x00 00 10 00  上一曲
    0x09, 0xB7,        //   Usage (STOP)									0x00 00 20 00   停止
    0x09, 0xE2,        //   Usage (MUTE)									0x00 00 40 00   静音
    0x09, 0xEA,        //   Usage (Volume Decrement)			0x00 00 80 00  音量减



    0x09, 0xE9,        //   Usage (Volume Increment)			0x00 01 00 00  音量加
    0x09, 0x6F,        //   Usage (BRIGHTNESS_INCREASE)		0x00 02 00 00  亮度减
    0x09, 0x70,        //   Usage (BRIGHTNESS_REDUCTION)	0x00 04 00 00  亮度加
    0x09, 0x30,   		 //   Usage (LOCK SCREEN)						0x00 08 00 00
    0x0A, 0xAE, 0x01,  //   Usage (AL Keyboard Layout)  	0x00 10 00 00
    0x0A, 0x07, 0x03,  //   Usage (¨¨yD?¨¨¨a?¨1?¨?)						0x00 20 00 00

    0x81, 0x02,        //   Input (Data,Var,Abs,No Wrap,Linear,Preferred State,No Null Position)




    0x95, 0x01,        //   Report Count (1)
    0x75, 0x0A,        //   Report Size (10)
    0x81, 0x03,        //   Input (Const,Var,Abs,No Wrap,Linear,Preferred State,No Null Position)
    0xC0,              // End Collection

/////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////
    0x05,0x01,                  // USAGE_PAGE (Generic Desktop)     0
    0x09,0x02,                  // USAGE (Mouse)                    2
    0xA1,0x01,                  // COLLECTION (Application)         4
    0X85,MOUSE_POINT_REPORT_ID, // REPORT_ID (2)                6
    0x09,0x01,                  // USAGE (Pointer)                  8
    0xA1,0x00,                  // COLLECTION (Physical)            10

    0x05,0x09,                  // USAGE_PAGE (Button)              12
    0x19,0x01,                  // USAGE_MINIMUM (Button 1)         14
    0x29,0x03,                  // USAGE_MAXIMUM (Button 3)         16
    0x15,0x00,                  // LOGICAL_MINIMUM (0)              18
    0x25,0x01,                  // LOGICAL_MAXIMUM (1)              20
    0x75,0x01,                  // REPORT_SIZE (1)                  22
    0x95,0x03,                  // REPORT_COUNT (3)                 24
    0x81,0x02,                  // INPUT (Data,Var,Abs)             26

    0x95,0x01,                  // REPORT_COUNT (3)                 28
    0x75,0x05,                  // REPORT_SIZE (5)                  30
    0x81,0x03,                  // INPUT (Data,Var,Abs)             32

    0x05,0x01,                  // USAGE_PAGE (Generic Desktop)     34
    0x09,0x30,                  // USAGE (X)                        36
    0x09,0x31,                  // USAGE (Y)                        38
    0x09,0x38,                  // USAGE (WHEEL)                    40
    0x15,0x81,                  // LOGICAL_MINIMUM (-127)           42
    0x25,0x7F,                  // LOGICAL_MAXIMUM (127)            44
    0x75,0x08,                  // REPORT_SIZE (8)                  46
    0x95,0x03,                  // REPORT_COUNT (3)                 48
    0x81,0x06,                  // INPUT (Data,Var,Abs)             50


    0x05,0x0C,                  // USAGE_PAGE (Consumer devices)    52
    0x0A,0x38,0x02,             // AC Pan                           54
    0x95,0x01,                  // REPORT_COUNT (1)                 56
    0x81,0x06,                  // INPUT (Data,Var,Abs)             58
    0xC0,
    0xC0,
   #endif 
};


static const gatt_att_desc_t hid_server_atts[] = {
    [HOGPD_IDX_SVC] =
        {
            .uuid   = 0x00,0x28,
            .info     = GATT_ATT_RD_BIT | ATT_UUID(16),
            .ext_info = 0,
        },
     // Protocol Mode
    [HOGPD_IDX_PROTO_MODE_CHAR] =
        {
            .uuid   = 0x03, 0x28,
            .info     = GATT_ATT_RD_BIT| ATT_UUID(16),
            .ext_info = 0,
        },
    [HOGPD_IDX_PROTO_MODE_VAL] =
        {
            .uuid = PROTOCOL_MODE_UUID,
            .info   = GATT_ATT_WC_BIT | GATT_ATT_RD_BIT | ATT_UUID(128),
            .ext_info = 0,
        },
        
    // Keyboard input report 
    [KEYBOARD_INPUT_REPORT_CHAR] =
        {
            .uuid   = 0x03, 0x28,
            .info     = GATT_ATT_RD_BIT| ATT_UUID(16),
            .ext_info = 0,
        },
    [KEYBOARD_INPUT_REPORT_VAL] =
        {
            .uuid = REPORT_UUID,
            .info   =  GATT_ATT_N_BIT | GATT_ATT_RD_BIT| ATT_UUID(128),
            .ext_info = 0,
        },
    [KEYBOARD_INPUT_REPORT_NTF_CFG] =
        {
            .uuid   = 0x02, 0x29,
            .info     = GATT_ATT_RD_BIT | GATT_ATT_WR_BIT | ATT_UUID(16),
            .ext_info = 0,
        },
        
     [KEYBOARD_INPUT_REPORT_REP_REF] =
        {
            .uuid   = 0x08, 0x29,
            .info     = GATT_ATT_RD_BIT | ATT_UUID(16),
            .ext_info = 0,
        },  

          // Keyboard output report 
    [KEYBOARD_OUTPUT_REPORT_CHAR] =
        {
            .uuid   = 0x03, 0x28,
            .info     = GATT_ATT_RD_BIT| ATT_UUID(16),
            .ext_info = 0,
        },
    [KEYBOARD_OUTPUT_REPORT_VAL] =
        {
            .uuid = REPORT_UUID,
            .info   =  GATT_ATT_N_BIT | GATT_ATT_RD_BIT|GATT_ATT_WR_BIT|GATT_ATT_WC_BIT| ATT_UUID(128),
            .ext_info = KEYBOARD_OUTPUT_VAL_MAX_LENGTH,
        },
    [KEYBOARD_OUTPUT_REPORT_NTF_CFG] =
        {
            .uuid   = 0x02, 0x29,
            .info     = GATT_ATT_RD_BIT | GATT_ATT_WR_BIT | ATT_UUID(16),
            .ext_info = 0,
        },
        
     [KEYBOARD_OUTPUT_REPORT_REP_REF] =
        {
            .uuid   = 0x08, 0x29,
            .info     = GATT_ATT_RD_BIT | ATT_UUID(16),
            .ext_info = 0,
        },  
  
        
          //report 3  
    [HOGPD_IDX_REPORT3_CHAR] =
        {
            .uuid   = 0x03, 0x28,
            .info     = GATT_ATT_RD_BIT| ATT_UUID(16),
            .ext_info = 0,
        },
    [HOGPD_IDX_REPORT3_VAL] =
        {
            .uuid = REPORT_UUID,
            .info   =  GATT_ATT_N_BIT | GATT_ATT_RD_BIT| ATT_UUID(128),
            .ext_info = 0,
        },
    [HOGPD_IDX_REPORT3_NTF_CFG] =
        {
            .uuid   = 0x02, 0x29,
            .info     = GATT_ATT_RD_BIT | GATT_ATT_WR_BIT | ATT_UUID(16),
            .ext_info = 0,
        },
        
     [HOGPD_IDX_REPORT3_REP_REF] =
        {
            .uuid   = 0x08, 0x29,
            .info     = GATT_ATT_RD_BIT | ATT_UUID(16),
            .ext_info = 0,
        },  


     // Mouse input report  
    [MOUSE_INPUT_REPORT_CHAR] =
        {
            .uuid   = 0x03, 0x28,
            .info     = GATT_ATT_RD_BIT| ATT_UUID(16),
            .ext_info = 0,
        },
    [MOUSE_INPUT_REPORT_VAL] =
        {
            .uuid = REPORT_UUID,
            .info   =  GATT_ATT_N_BIT | GATT_ATT_RD_BIT| ATT_UUID(128),
            .ext_info = 0,
        },
    [MOUSE_INPUT_REPORT_NTF_CFG] =
        {
            .uuid   = 0x02, 0x29,
            .info     = GATT_ATT_RD_BIT | GATT_ATT_WR_BIT | ATT_UUID(16),
            .ext_info = 0,
        },
        
     [MOUSE_INPUT_REPORT_REP_REF] =
        {
            .uuid   = 0x08, 0x29,
            .info     = GATT_ATT_RD_BIT | ATT_UUID(16),
            .ext_info = 0,
        },  


    //report 5   
    [HOGPD_IDX_REPORT5_CHAR] =
        {
            .uuid   = 0x03, 0x28,
            .info     = GATT_ATT_RD_BIT| ATT_UUID(16),
            .ext_info = 0,
        },
    [HOGPD_IDX_REPORT5_VAL] =
        {
            .uuid = REPORT_UUID,
            .info   =  GATT_ATT_N_BIT | GATT_ATT_RD_BIT| ATT_UUID(128),
            .ext_info = 0,
        },
    [HOGPD_IDX_REPORT5_NTF_CFG] =
        {
            .uuid   = 0x02, 0x29,
            .info     = GATT_ATT_RD_BIT | GATT_ATT_WR_BIT | ATT_UUID(16),
            .ext_info = 0,
        },
        
     [HOGPD_IDX_REPORT5_REP_REF] =
        {
            .uuid   = 0x08, 0x29,
            .info     = GATT_ATT_RD_BIT | ATT_UUID(16),
            .ext_info = 0,
        },  

        
            //report 6   
    [HOGPD_IDX_REPORT6_CHAR] =
        {
            .uuid   = 0x03, 0x28,
            .info     = GATT_ATT_RD_BIT| ATT_UUID(16),
            .ext_info = 0,
        },
    [HOGPD_IDX_REPORT6_VAL] =
        {
            .uuid = REPORT_UUID,
            .info   =  GATT_ATT_N_BIT | GATT_ATT_RD_BIT| ATT_UUID(128),
            .ext_info = 0,
        },
    [HOGPD_IDX_REPORT6_NTF_CFG] =
        {
            .uuid   = 0x02, 0x29,
            .info     = GATT_ATT_RD_BIT | GATT_ATT_WR_BIT | ATT_UUID(16),
            .ext_info = 0,
        },
        
     [HOGPD_IDX_REPORT6_REP_REF] =
        {
            .uuid   = 0x08, 0x29,
            .info     = GATT_ATT_RD_BIT | ATT_UUID(16),
            .ext_info = 0,
        },  

        
    //report map
    [HOGPD_IDX_REPORT_MAP_CHAR] =
    {
        .uuid   = 0x03, 0x28,
        .info     = GATT_ATT_RD_BIT| ATT_UUID(16),
        .ext_info = 0,
    },
    [HOGPD_IDX_REPORT_MAP_VAL] =
    {
        .uuid = REPORT_MAP_UUID,
        .info   = GATT_ATT_RD_BIT| ATT_UUID(128),
        .ext_info = 0,
    },
        
        
    //boot keyboard input report   
        
     [HOGPD_IDX_BOOT_KB_IN_REPORT_CHAR] =
        {
            .uuid   = 0x03, 0x28,
            .info     = GATT_ATT_RD_BIT| ATT_UUID(16),
            .ext_info = 0,
        },
    [HOGPD_IDX_BOOT_KB_IN_REPORT_VAL] =
        {
            .uuid = BOOT_KB_IN_REPORT_UUID,
            .info   =  GATT_ATT_N_BIT | GATT_ATT_RD_BIT|GATT_ATT_WR_BIT| ATT_UUID(128),
            .ext_info = 0,
        },
    [ HOGPD_IDX_BOOT_KB_IN_REPORT_NTF_CFG] =
        {
            .uuid   = 0x02, 0x29,
            .info     = GATT_ATT_RD_BIT | GATT_ATT_WR_BIT | ATT_UUID(16),
            .ext_info = 0,
        },
        
     //boot keyboard output report   
        
     [HOGPD_IDX_BOOT_KB_OUT_REPORT_CHAR] =
        {
            .uuid   = 0x03, 0x28,
            .info     = GATT_ATT_RD_BIT| ATT_UUID(16),
            .ext_info = 0,
        },
    [HOGPD_IDX_BOOT_KB_OUT_REPORT_VAL] =
        {
            .uuid = BOOT_KB_OUT_REPORT_UUID,
            .info   =   GATT_ATT_RD_BIT|GATT_ATT_WR_BIT|GATT_ATT_WC_BIT| ATT_UUID(128),
            .ext_info = 0,
        },
   
           
      //boot mouse input report   
        
     [HOGPD_IDX_BOOT_MOUSE_IN_REPORT_CHAR] =
        {
            .uuid   = 0x03, 0x28,
            .info     = GATT_ATT_RD_BIT| ATT_UUID(16),
            .ext_info = 0,
        },
    [HOGPD_IDX_BOOT_MOUSE_IN_REPORT_VAL] =
        {
            .uuid = BOOT_MOUSE_IN_REPORT_UUID,
            .info   =  GATT_ATT_N_BIT | GATT_ATT_RD_BIT|GATT_ATT_WR_BIT| ATT_UUID(128),
            .ext_info = 0,
        },
    [HOGPD_IDX_BOOT_MOUSE_IN_REPORT_NTF_CFG] =
        {
            .uuid   = 0x02, 0x29,
            .info     = GATT_ATT_RD_BIT | GATT_ATT_WR_BIT | ATT_UUID(16),
            .ext_info = 0,
        },  
        
    //hid information    
        
     [HOGPD_IDX_HID_INFO_CHAR] =
        {
            .uuid   = 0x03, 0x28,
            .info     = GATT_ATT_RD_BIT| ATT_UUID(16),
            .ext_info = 0,
        },
    [HOGPD_IDX_HID_INFO_VAL] =
        {
            .uuid = HID_INFO_UUID,
            .info   =   GATT_ATT_RD_BIT| ATT_UUID(128),
            .ext_info = 0,
        },
        
     //hid control point   
        
     [HOGPD_IDX_HID_CTNL_PT_CHAR] =
        {
            .uuid   = 0x03, 0x28,
            .info     = GATT_ATT_RD_BIT| ATT_UUID(16),
            .ext_info = 0,
        },
    [HOGPD_IDX_HID_CTNL_PT_VAL] =
        {
            .uuid = HID_CTNL_PT_UUID,
            .info   =   GATT_ATT_WC_BIT| ATT_UUID(128),
            .ext_info = 0,
        },
        
};

uint8_t slave_send_hid_data(uint8_t *data, uint8_t len, uint8_t att_idx);

uint16_t hid_srv_get_hdl_from_att_idx(uint8_t idx)
{
    return hid_svc_start_hdl + idx ;
}

// This function is called when GATT server user has initiated event send to
// peer device or if an error occurs.
__STATIC void hid_svc_cb_event_sent(uint8_t conidx, uint8_t user_lid,
                                       uint16_t dummy, uint16_t status)
{
    struct app_env_tag *app_env = get_app_env();
//    LOGI("[%s] conidx:%d, usr_lid:%d, dummy:%d, status:%d \r\n", __func__,
//         conidx, user_lid, dummy, status);
    if(dummy == HID_NOTIFY_DUMMY_DATA)
    {
        app_env->hid_notify_cmp = true;
		//xc_gpio_write_pin(GPIO_4,GPIO_PIN_RESET);
    }
}


// This function is called when peer want to read local attribute database
// value.
__STATIC void hid_svc_cb_att_read_get(uint8_t conidx, uint8_t user_lid,
                                         uint16_t token, uint16_t hdl,
                                         uint16_t offset, uint16_t max_length)
{
    uint16_t status = GATT_NO_ERROR;
    uint8_t att_idx = 0;
    uint8_t data[2] = {0};
    att_idx = hdl - hid_svc_start_hdl;
//    LOGI("[%s] conidx:%d, usr_lid:%d, token:%d, hdl:%d, offset:%d, "
//    "max_length:%d  att_idx :%d \r\n",
//         __func__, conidx, user_lid, token, hdl, offset, max_length,att_idx);
        switch (att_idx)
        {
            case (KEYBOARD_INPUT_REPORT_REP_REF):
            {
               data[0]  = 1; //id = 1
               data[1]  = HOGPD_CFG_REPORT_IN; //input report
               status = xc_ble_gatt_srv_read_cfm(conidx, user_lid, token, GAP_ERR_NO_ERROR,
                                      sizeof(data), sizeof(data), data);
            } break;

            case (KEYBOARD_OUTPUT_REPORT_REP_REF):
            {
                 data[0]  = 1; //id = 1
                 data[1]  = HOGPD_CFG_REPORT_OUT; //output report
                 status = xc_ble_gatt_srv_read_cfm(conidx, user_lid, token, GAP_ERR_NO_ERROR,
                                      sizeof(data), sizeof(data), data);
            } break;

             case ( HOGPD_IDX_REPORT3_REP_REF):
            {
                data[0]  = 2; //id = 2
                data[1]  = HOGPD_CFG_REPORT_IN; //input report
                status = xc_ble_gatt_srv_read_cfm(conidx, user_lid, token, GAP_ERR_NO_ERROR,
                                      sizeof(data), sizeof(data), data);
            } break;
             case (MOUSE_INPUT_REPORT_REP_REF):
            {
                data[0]  = 3; //id = 3
                data[1]  = HOGPD_CFG_REPORT_IN; //input report
                status = xc_ble_gatt_srv_read_cfm(conidx, user_lid, token, GAP_ERR_NO_ERROR,
                                      sizeof(data), sizeof(data), data);
            } break;
            
            
             case ( HOGPD_IDX_REPORT5_REP_REF):
            {
                data[0]  = 3; //id = 3
                data[1]  = HOGPD_CFG_REPORT_OUT; //output report
                status = xc_ble_gatt_srv_read_cfm(conidx, user_lid, token, GAP_ERR_NO_ERROR,
                                      sizeof(data), sizeof(data), data);
            } break;
            
             case ( HOGPD_IDX_REPORT6_REP_REF):
            {
                data[0]  = 4; //id = 4
                data[1]  = HOGPD_CFG_REPORT_IN; //input report
                status = xc_ble_gatt_srv_read_cfm(conidx, user_lid, token, GAP_ERR_NO_ERROR,
                                      sizeof(data), sizeof(data), data);
            } break;
            
             case (  HOGPD_IDX_REPORT_MAP_VAL):
            {
                uint16_t report_map_length = sizeof(hid_descriptor_keyboard_boot_mode);
                //LOGI("report map sieze :%d \r\n",sizeof(hid_descriptor_keyboard_boot_mode));
                if(max_length >= sizeof(hid_descriptor_keyboard_boot_mode))
                {
                  
                    status = xc_ble_gatt_srv_read_cfm(conidx, user_lid, token, GAP_ERR_NO_ERROR,
                                      sizeof(hid_descriptor_keyboard_boot_mode), sizeof(hid_descriptor_keyboard_boot_mode), hid_descriptor_keyboard_boot_mode);
                }
                else
                {
                    LOGI("report map need subpackage send \r\n");
                    uint8_t max_length_time = report_map_length/max_length;
                    uint8_t less_max_length_data_cnt = report_map_length%max_length;
                    LOGI("time :%d  less_max:%d  report_map_rd_cnt:%d \r\n",max_length_time,less_max_length_data_cnt,report_map_rd_cnt);
                    if(report_map_rd_cnt <= max_length_time)
                    {
                        if(report_map_rd_cnt == max_length_time)
                        {
                            status = xc_ble_gatt_srv_read_cfm(conidx, user_lid, token, GAP_ERR_NO_ERROR,
                                          less_max_length_data_cnt, less_max_length_data_cnt, hid_descriptor_keyboard_boot_mode + report_map_rd_cnt*max_length);
                            report_map_rd_cnt = 0;
                            LOGI("send less max\r\n");
                        }
                        else
                        {
                              status = xc_ble_gatt_srv_read_cfm(conidx, user_lid, token, GAP_ERR_NO_ERROR,
                                          max_length, max_length, hid_descriptor_keyboard_boot_mode + report_map_rd_cnt*max_length);
                            LOGI("send max\r\n");
                        }
                        report_map_rd_cnt++;
                   }
                    
                }
              
                //  if mtu value atfer exchanged  less than hid_descriptor_keyboard_boot_mode length,you should send report map subpackage  as follows 
                //   in follows example, 132 = mtu - 1,  132 also equal to function parameter max_length
                //                report_map_rd_cnt++;   
                //                if(report_map_rd_cnt == 1){
                //                status = xc_ble_gatt_srv_read_cfm(conidx, user_lid, token, GAP_ERR_NO_ERROR,
                //                                     132, 132, hid_descriptor_keyboard_boot_mode);
                //                }
                //                if(report_map_rd_cnt == 2){
                //                 report_map_rd_cnt = 0;
                //                 status = xc_ble_gatt_srv_read_cfm(conidx, user_lid, token, GAP_ERR_NO_ERROR,
                //                                     79, 79, &hid_descriptor_keyboard_boot_mode[132]);
                //                }
               
            } break;
            case ( HOGPD_IDX_HID_INFO_VAL):
            {
                //uint8_t hid_info[4] = {01,01,00,02};
                struct hids_hid_info hid_info = {0};
                hid_info.bcdHID       = 0x100;         // HID Version 1.00
                hid_info.bCountryCode = 0x00;
                hid_info.flags        = HIDS_REMOTE_WAKE_CAPABLE | HIDS_NORM_CONNECTABLE;
                status = xc_ble_gatt_srv_read_cfm(conidx, user_lid, token, GAP_ERR_NO_ERROR,
                                      sizeof(hid_info), sizeof(hid_info), &hid_info);
            } break;
            
            case ( HOGPD_IDX_BOOT_MOUSE_IN_REPORT_VAL):
            {
                uint8_t boor_mouse[8] = {00,01,01,01};
                status = xc_ble_gatt_srv_read_cfm(conidx, user_lid, token, GAP_ERR_NO_ERROR,
                                      sizeof(boor_mouse), sizeof(boor_mouse), boor_mouse);
            } break;
            
            case ( HOGPD_IDX_BOOT_KB_IN_REPORT_VAL):
            {
                uint8_t boor_keyboard_input[8] = {00,00,06};
                status = xc_ble_gatt_srv_read_cfm(conidx, user_lid, token, GAP_ERR_NO_ERROR,
                                      sizeof(boor_keyboard_input), sizeof(boor_keyboard_input), boor_keyboard_input);
            } break;
            default:
            {
                status = xc_ble_gatt_srv_read_cfm(conidx, user_lid, token, GAP_ERR_NO_ERROR,
                                      0, 0, NULL);
            }
            break;
        }
   
    if (status != GATT_NO_ERROR) {
        LOGI_ERR("gatt_srv_read_cfm error 0x%x", status);
    }
}

// This function is called during a write procedure to modify attribute handle.
__STATIC void hid_svc_cb_att_val_set(uint8_t conidx, uint8_t user_lid,
                                        uint16_t token, uint16_t hdl,
                                        uint16_t offset, co_buf_t *p_data)
{
    uint16_t length = co_buf_data_len(p_data);
    uint16_t status;
    uint8_t att_idx = 0;
    att_idx = hdl - hid_svc_start_hdl;
//    LOGI("[%s] conidx:%d, usr_lid:%d, token:%d, hdl:%d, offset:%d, att_idx:%d  \r\n",
//         __func__, conidx, user_lid, token, hdl, offset,att_idx);
    status =
        xc_ble_gatt_srv_write_cfm(conidx, user_lid, token, GAP_ERR_NO_ERROR);
    if (status != GATT_NO_ERROR) {
        LOGI_ERR("gatt_srv_write_cfm error 0x%x", status);
    }
    //LOGI("length:%d data:\r\n", length);
    //DUMP_DATA_PRINTF(co_buf_data(p_data), length);
   // LOGI(" data0:%x ,data1 :%x \r\n",co_buf_data(p_data)[0],co_buf_data(p_data)[1]);
    switch (att_idx)
    {
        case (KEYBOARD_INPUT_REPORT_NTF_CFG):
        {
            if ((co_buf_data(p_data)[0] == 1) && (co_buf_data(p_data)[1] == 0)) 
            {
                report_notify[KEYBOARD_INPUT_REPORT] = ENABLE;
            } 
            else 
            {
                report_notify[KEYBOARD_INPUT_REPORT] = DISABLE;
            }
            
        } break;
        case (KEYBOARD_OUTPUT_REPORT_VAL):
        {
//            LOGI(" keyboard output val:%x\r\n",co_buf_data(p_data)[0]);
			
			app_env.hid_succeed_connect = true;
			
			extern uint8_t usedisReady;
			extern uint8_t phoneTypeReady;
			extern uint8_t led_strats_flag;
			phoneTypeReady = 1;
			usedisReady = 1;
			if(led_strats_flag!=co_buf_data(p_data)[0])
			{
				Led_Caps_Numlock_Scroll(co_buf_data(p_data)[0]);
				led_strats_flag = co_buf_data(p_data)[0];
			}
			
        } break;
        case ( KEYBOARD_OUTPUT_REPORT_NTF_CFG):
        {
            if ((co_buf_data(p_data)[0] == 1) && (co_buf_data(p_data)[1] == 0)) 
            {
                report_notify[KEYBOARD_OUTPUT_REPORT] = ENABLE;
            } 
            else 
            {
                report_notify[KEYBOARD_OUTPUT_REPORT] = DISABLE;
            }
        } break;

        case ( HOGPD_IDX_REPORT3_NTF_CFG):
        {
            if ((co_buf_data(p_data)[0] == 1) && (co_buf_data(p_data)[1] == 0)) 
            {
                report_notify[2] = ENABLE;
                 LOGI("repote 3 notify enable\r\n");
            } 
            else 
            {
                report_notify[2] = DISABLE;
            }
        } break;
        case ( MOUSE_INPUT_REPORT_NTF_CFG):
        {
            if ((co_buf_data(p_data)[0] == 1) && (co_buf_data(p_data)[1] == 0)) 
            {
                report_notify[MOUSE_INPUT_REPORT] = ENABLE;
            } 
            else 
            {
                report_notify[MOUSE_INPUT_REPORT] = DISABLE;
            }
        } break;
        
        
        case ( HOGPD_IDX_REPORT5_NTF_CFG):
        {
            if ((co_buf_data(p_data)[0] == 1) && (co_buf_data(p_data)[1] == 0)) 
            {
                report_notify[4] = ENABLE;
                LOGI("repote 5 notify enable\r\n");
            } 
            else 
            {
                report_notify[4] = DISABLE;
            }
        } break;
        
        case ( HOGPD_IDX_REPORT6_NTF_CFG):
        {
            if ((co_buf_data(p_data)[0] == 1) && (co_buf_data(p_data)[1] == 0)) 
            {
                report_notify[5] = ENABLE;
                 LOGI("repote 6 notify enable\r\n");
            } 
            else 
            {
                report_notify[5] = DISABLE;
            }
        } break;
        
        case ( HOGPD_IDX_BOOT_KB_IN_REPORT_NTF_CFG):
        {
             LOGI("boot keyboared input  notify enable\r\n");
        } break;
        
        case ( HOGPD_IDX_BOOT_MOUSE_IN_REPORT_NTF_CFG):
        {
             LOGI("boot mouse input  notify enable\r\n");
        } break;
        
        default:
        break;
    }
    
}


static const gatt_srv_cb_t hid_src_cb = {
    .cb_event_sent   = hid_svc_cb_event_sent,
    .cb_att_read_get = hid_svc_cb_att_read_get,
    .cb_att_val_set  = hid_svc_cb_att_val_set,
};

uint8_t hid_svc_add(void)
{
    int nb_att = sizeof(hid_server_atts) / sizeof(hid_server_atts[0]);
    uint16_t status;
    uint16_t hid_svc_uuid = GATT_SVC_HID;
    status = xc_ble_gatt_user_srv_register(GAP_LE_MTU_MAX, 0, &hid_src_cb,
                                           &hid_user_lid);
    if (status != GATT_NO_ERROR) {
        LOGI_ERR("gatt_user_srv_register error 0x%x", status);
    }
    status = xc_ble_gatt_service_add(
        hid_user_lid, GATT_UUID_16 << GATT_SVC_UUID_TYPE_LSB, &hid_svc_uuid,
        nb_att, NULL, &(hid_server_atts[0]), nb_att, &hid_svc_start_hdl);
//    LOGI("hid start hdl :%d \r\n",hid_svc_start_hdl);
    if (status != GATT_NO_ERROR) {
        LOGI_ERR("xc_ble_gatt_service_add error 0x%x", status);
    }
    return status;
}

uint8_t slave_send_hid_data(uint8_t *data, uint8_t len, uint8_t att_idx)
{
    uint16_t status = INVALID_DATA;
    struct app_env_tag * app_env = get_app_env();
	//xc_gpio_write_pin(GPIO_4,GPIO_PIN_SET);
	//LOGI_ERR("slave_send_hid_data\n");
    status = xc_ble_gatt_srv_notify(app_env->slave_conidx, hid_user_lid, HID_NOTIFY_DUMMY_DATA,
                                        hid_srv_get_hdl_from_att_idx(att_idx), len,
                                        data);
    if (status != GATT_NO_ERROR) {
		LOGI_ERR("gatt_srv_notify error 0x%x", status);
    }
    return status;
}
#endif // (BLE_APP_PRESENT)
