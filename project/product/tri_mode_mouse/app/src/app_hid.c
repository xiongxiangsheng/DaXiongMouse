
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

uint8_t hid_user_lid                             = GATT_INVALID_USER_LID;
uint16_t hid_svc_start_hdl                       = GATT_INVALID_HDL;
uint8_t report_notify[MAX_HID_REPORT] ={0};
uint8_t report_map_rd_cnt = 0;
static uint8_t log_cnt = 0;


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
#if 1

		      0x05, 0x01,					 // USAGE_PAGE (Generic Desktop)
			  0x09, 0x02,					 // USAGE (Mouse)
			  0xa1, 0x01,					 // COLLECTION (Application)
	
			  0x85,  MOUSE_POINT_REPORT_ID,					  // Report ID 1
	
			  0x09, 0x01,					 //   USAGE (Pointer)
	
			  0xa1, 0x00,					 //   COLLECTION (Physical)
	
		// #if 1
			   0x05, 0x09,					  //	 USAGE_PAGE (Button)
			   0x19, 0x01,					  //	 USAGE_MINIMUM (Button 1)
			   0x29, 0x03,					  //	 USAGE_MAXIMUM (Button 3)
			   0x15, 0x00,					  //	 LOGICAL_MINIMUM (0)
			   0x25, 0x01,					  //	 LOGICAL_MAXIMUM (1)
			   0x95, 0x03,					  //	 REPORT_COUNT (3)
			   0x75, 0x01,					  //	 REPORT_SIZE (1)
			   0x81, 0x02,					  //	 INPUT (Data,Var,Abs)
			   0x95, 0x01,					  //	 REPORT_COUNT (1)
			   0x75, 0x05,					  //	 REPORT_SIZE (5)
			   0x81, 0x03,					  //	 INPUT (Cnst,Var,Abs)
		// #endif
	
		// #if 1
			   0x05, 0x01,					  //	 USAGE_PAGE (Generic Desktop)
			   0x09, 0x30,					  //	 USAGE (X)
			   0x09, 0x31,					  //	 USAGE (Y)
			   0x09, 0x38,					 // 	 Usage (Wheel) hjl add
			   0x15, 0x81,					  //	 LOGICAL_MINIMUM (-127)
			   0x25, 0x7f,					  //	 LOGICAL_MAXIMUM (127)
			   0x75, 0x08,					  //	 REPORT_SIZE (8)
			   0x95, 0x03,					 // 	REPORT_COUNT (3) hjl add
			   0x81, 0x06,					  //	 INPUT (Data,Var,Rel)
		// #endif
	
			  0xc0, 						 //   END_COLLECTION
			  0xc0							 // END_COLLECTION



#else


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

    0x95,0x01,                  // REPORT_COUNT (1)                 28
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
    //LOGI("[%s] conidx:%d, usr_lid:%d, token:%d, hdl:%d, offset:%d, "
    //"max_length:%d  att_idx :%d \r\n",
    //      __func__, conidx, user_lid, token, hdl, offset, max_length,att_idx);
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
														report_map_rd_cnt++;
                            LOGI("send max\r\n");													
                        }
                        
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
                                      sizeof(hid_info), sizeof(hid_info), (uint8_t *)&hid_info);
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
    //LOGI("[%s] conidx:%d, usr_lid:%d, token:%d, hdl:%d, offset:%d, att_idx:%d  \r\n",
    //     __func__, conidx, user_lid, token, hdl, offset,att_idx);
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
            LOGI(" keyboard output val:%x\r\n",co_buf_data(p_data)[0]);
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
			LOGI("MOUSE_INPUT_REPORT_NTF_CFG\r\n");
			app_env.hid_notify_cmp = true;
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
        hid_user_lid, GATT_UUID_16 << GATT_SVC_UUID_TYPE_LSB,(uint8_t *) &hid_svc_uuid,
        nb_att, NULL, &(hid_server_atts[0]), nb_att, &hid_svc_start_hdl);
    LOGI("hid start hdl :%d \r\n",hid_svc_start_hdl);
    if (status != GATT_NO_ERROR) {
        LOGI_ERR("xc_ble_gatt_service_add error 0x%x", status);
    }
    return status;
}

uint8_t slave_send_hid_data(uint8_t *data, uint8_t len, uint8_t att_idx)
{
    uint16_t status = INVALID_DATA;
    struct app_env_tag * app_env = get_app_env();
    status = xc_ble_gatt_srv_notify(app_env->slave_conidx, hid_user_lid, HID_NOTIFY_DUMMY_DATA,
                                        hid_srv_get_hdl_from_att_idx(att_idx), len,
                                        data);
    log_cnt++;
    if(log_cnt> 50)
       log_cnt = 100; 
    if (status != GATT_NO_ERROR) {
    LOGI_ERR("gatt_srv_notify error 0x%x", status);
    }
    return status;
}




#if 0


///////////////////////////////////////////////////////////////////////////////////////////////////////
///////// touch pad begin ///////////////////////////////////////////////////////////////////////////////////

#define	CST128_POWER	22	//pin1
#define	CST128_SDA		23	//pin42
#define	CST128_SCL		24	//pin43
#define	CST128_INT		25	//pin41
#define	DELAY_TIME	20
#define SYD9557M_READ_ADDR          0x51
#define SYD9557M_WRITE_ADDR         0x50
 

#define touchPaddelay(dly_t)    \
    for(uint8_t i=0;i<dly_t;i++);

#define IIC_SCL_H(scl)    \
    xc_gpio_write_pin(scl, GPIO_PIN_SET); 

#define IIC_SCL_L(scl)    \
    xc_gpio_write_pin(scl, GPIO_PIN_RESET); 

#define IIC_SDA_DIR(sda, val) \
   do{                         \
    xc_gpio_direction_config(sda, GPIO_DIR_INPUT); \
       xc_gpio_pull_config(sda, val); \
   }while(0)

#define IIC_SDA_H(sda)    \
    xc_gpio_write_pin(sda, GPIO_PIN_SET); 

#define IIC_SDA_L(sda)    \
     xc_gpio_write_pin(sda, GPIO_PIN_RESET); 

#define IIC_SDA_READ(sda) \
    xc_gpio_read_pin(sda)



void soft_iic_start(void)
{
    IIC_SDA_H(CST128_SDA);
    touchPaddelay(DELAY_TIME);
    IIC_SCL_H(CST128_SCL);
    touchPaddelay(DELAY_TIME*2);
    IIC_SDA_L(CST128_SDA);
    touchPaddelay(DELAY_TIME);
    IIC_SCL_L(CST128_SCL);
    touchPaddelay(DELAY_TIME);
}

void soft_iic_stop(void)
{
    IIC_SDA_L(CST128_SDA);
    touchPaddelay(DELAY_TIME);
    IIC_SCL_H(CST128_SCL);
    touchPaddelay(DELAY_TIME*2);
    IIC_SDA_H(CST128_SDA);
    touchPaddelay(DELAY_TIME);
}


static uint8_t soft_iic_check_ack(void)
{
    uint8_t ack;

    IIC_SDA_DIR(CST128_SDA, 0);
    IIC_SCL_L(CST128_SCL);
    touchPaddelay(DELAY_TIME);

    IIC_SCL_H(CST128_SCL);
    touchPaddelay(DELAY_TIME);

    if (IIC_SDA_READ(CST128_SDA) == 0) {
        ack = 1;
    } else {
        ack = 0;
    }
    touchPaddelay(DELAY_TIME);

    IIC_SCL_L(CST128_SCL);
    touchPaddelay(DELAY_TIME);
    
     xc_gpio_pull_config(CST128_SDA,1);
    xc_gpio_direction_config(CST128_SDA,0);
    
   
    xc_gpio_direction_config(CST128_SDA,1);
    IIC_SDA_L(CST128_SDA);

    return ack;
}


uint8_t soft_iic_tx_byte(uint8_t byte)
{
    uint8_t i, ret;

    IIC_SCL_L(CST128_SCL);
    for (i = 0; i < 8; i++)
    {   //MSB FIRST
        if ((byte << i) & 0x80)
        {
            IIC_SDA_H(CST128_SDA);
        }
        else
        {
            IIC_SDA_L(CST128_SDA);
        }
        asm("nop");

        IIC_SCL_H(CST128_SCL);
        touchPaddelay(DELAY_TIME*2);
        IIC_SCL_L(CST128_SCL);
        asm("nop");
    }
    return soft_iic_check_ack();
}


static void soft_iic_rx_ack(void)
{
     xc_gpio_pull_config(CST128_SDA,1);
    xc_gpio_direction_config(CST128_SDA,0);
    
     xc_gpio_direction_config(CST128_SDA,1);
    IIC_SDA_L(CST128_SDA);
    touchPaddelay(DELAY_TIME);
    IIC_SCL_H(CST128_SCL);
    touchPaddelay(DELAY_TIME*2);
    IIC_SCL_L(CST128_SCL);
    touchPaddelay(DELAY_TIME);
}

static void soft_iic_rx_nack(void)
{
    xc_gpio_pull_config(CST128_SDA,1);
    xc_gpio_direction_config(CST128_SDA,0);
    
     xc_gpio_direction_config(CST128_SDA,1);
    IIC_SDA_H(CST128_SDA);
    touchPaddelay(DELAY_TIME);
    IIC_SCL_H(CST128_SCL);
    touchPaddelay(DELAY_TIME*2);
    IIC_SCL_L(CST128_SCL);
    touchPaddelay(DELAY_TIME);
}


uint8_t soft_iic_rx_byte(uint8_t ack)
{
    uint8_t byte = 0, i;
    IIC_SDA_DIR(CST128_SDA, 0);

    for (i = 0; i < 8; i++)
    {
        asm("nop");
        IIC_SCL_H(CST128_SCL);
        asm("nop");
        byte = byte << 1;
        if (IIC_SDA_READ(CST128_SDA))
        {
            byte |= 1;
        }
        asm("nop");
        IIC_SCL_L(CST128_SCL);
        asm("nop");
    }

    if (ack)
    {
        soft_iic_rx_ack();
    } else {
        soft_iic_rx_nack();
    }
    return byte;
}



void soft_iic_init(void)
{
    xc_gpio_mux_ctl(CST128_SCL,0);  		//BT CTRLl??gpio[11]
    xc_gpio_fun_sel(CST128_SCL,0);			//BT CTRL??ǖ?gpio[11]
    xc_gpio_pull_config(CST128_SCL, 1);
    xc_gpio_direction_config(CST128_SCL,0);
    xc_gpio_direction_config(CST128_SCL,1);
    xc_gpio_write_pin(CST128_SCL, GPIO_PIN_SET);  
    
    xc_gpio_mux_ctl(CST128_SDA,0);  		//SWCKl??gpio[12]
    xc_gpio_fun_sel(CST128_SDA,0);			//SWCK??ǖ?gpio[12]
    
    xc_gpio_pull_config(CST128_SDA, 1);
    xc_gpio_direction_config(CST128_SDA,0);
    xc_gpio_direction_config(CST128_SDA,1);
   
    xc_gpio_write_pin(CST128_SDA, GPIO_PIN_SET); 
    xc_gpio_mux_ctl(CST128_INT, 0);
    xc_gpio_fun_sel(CST128_INT,0);			//gpio[16]??ǖ?gpio[16]
    
     xc_gpio_pull_config(CST128_INT, 0);
    xc_gpio_direction_config(CST128_INT,0);
    xc_gpio_it_config(CST128_INT,FAIL_EDGE_INT);	//?????

    xc_gpio_mux_ctl(CST128_POWER,0);  		//SWCKl??gpio[13]
    xc_gpio_fun_sel(CST128_POWER,0);		//SWCK??ǖ?gpio[13]
    xc_gpio_pull_config(CST128_POWER, 1);
    xc_gpio_direction_config(CST128_POWER,0);

    xc_gpio_direction_config(CST128_POWER,1);
    xc_gpio_write_pin(CST128_POWER, GPIO_PIN_RESET); 
    
    touchPaddelay(DELAY_TIME);
    touchPaddelay(DELAY_TIME);
    touchPaddelay(DELAY_TIME);
    touchPaddelay(DELAY_TIME);

}










uint8_t syd9557m_get_ndata(uint8_t *buf, uint8_t data_len)
{
    uint8_t read_len = 0;

    soft_iic_start();
    if (0 == soft_iic_tx_byte(SYD9557M_WRITE_ADDR)) {   //check ack
        read_len = 0;
        goto __gdend;
    }
    if (0 == soft_iic_tx_byte(0x00))
    {   //check ack
        read_len = 0;
        goto __gdend;
    }
    soft_iic_stop();
    soft_iic_start();
    if (0 == soft_iic_tx_byte(SYD9557M_READ_ADDR)) {    //check ack
        read_len = 0;
        goto __gdend;
    }

    for (; data_len > 1; data_len--)
    {
        *buf++ = soft_iic_rx_byte(1);
        read_len ++;
    }
    *buf = soft_iic_rx_byte(0);
    read_len ++;

__gdend:
    soft_iic_stop();
    return read_len;
}




///////////////////////////////////////////////////////////////////////////////////////////////////////
///////// touch pad end ///////////////////////////////////////////////////////////////////////////////////





uint8_t hid_data[8] ={0};
uint8_t touchPadDataBuff[6] = {0};






///////////////////////////  frame   /////////////////


#define	MOUSE_SIZE	10
uint8_t touchPadCount = 0;
uint8_t autoFlag = 1;
uint8_t autoFlag2 = 0;

void gen_mouse_data(void)
{
    if(autoFlag == 1)
    {
        //autoFlag = 0;
        switch(autoFlag2)
        {
            case 0:
                touchPadDataBuff[1] = MOUSE_SIZE;
                touchPadDataBuff[2] = 0;
                break;
            case 1:
                touchPadDataBuff[1] = 0;
                touchPadDataBuff[2] = MOUSE_SIZE;
                break;
            case 2:
                touchPadDataBuff[1] = (0x100-MOUSE_SIZE);
                touchPadDataBuff[2] = 0;
                break;
            case 3:
                touchPadDataBuff[1] = 0;
                touchPadDataBuff[2] = (0x100-MOUSE_SIZE);
                break;
            default:
                break;
        }
        touchPadCount++;
        if(touchPadCount >= 20)
        {
            touchPadCount = 0;
            autoFlag2++;
            if(autoFlag2 >= 4)
                autoFlag2 = 0;
            
        }
    }
}



//////////////////////////////frame end /////////////////////



uint8_t keycode = _KEY_A;
static uint8_t send_notify_type = 0;
void hid_test(void)
{   
    struct app_env_tag *app_env = get_app_env();
if(app_env->slave_connected && app_env->hid_notify_cmp)
{
  
   #if 0
  if(!xc_gpio_read_pin(CST128_INT))
  {
      uint8_t ste = syd9557m_get_ndata(touchPadDataBuff, 6);
      if(log_cnt <50)
      printf(" std :%d  ,%d ,%d ,%d ,%d,%d ,%d\r\n",ste,touchPadDataBuff[0],touchPadDataBuff[1],touchPadDataBuff[2],touchPadDataBuff[3],touchPadDataBuff[4],touchPadDataBuff[5]);
        //send mouse data
       // if(send_notify_type == 0)        
        hid_data[0] = 0;
        hid_data[1] = touchPadDataBuff[3];
        hid_data[2] = touchPadDataBuff[4];
        hid_data[3] = 0;
        hid_data[4] = 0;
        hid_data[5] = 0;
        hid_data[6] = 0;
        hid_data[7] = 0;
        if(app_env->pair_cmp && report_notify[MOUSE_INPUT_REPORT])
        {
            slave_send_hid_data(hid_data, sizeof(hid_data),  MOUSE_INPUT_REPORT_VAL);
            app_env->hid_notify_cmp = false;
            if(log_cnt <50)
            LOGI("send  mouse data first pair\r\n");
        }
        else if(app_env->encrypt_cmp)
        {
            slave_send_hid_data(hid_data, sizeof(hid_data),  MOUSE_INPUT_REPORT_VAL);
            app_env->hid_notify_cmp = false;
         //   LOGI("send mouse data connected back\r\n");
        }
       
    }
        
       #else
        gen_mouse_data();
        hid_data[0] = 0;
        hid_data[1] = touchPadDataBuff[1];
        hid_data[2] = touchPadDataBuff[2];
        hid_data[3] = 0;
        hid_data[4] = 0;
        hid_data[5] = 0;
        hid_data[6] = 0;
        hid_data[7] = 0;
        
        if(app_env->pair_cmp && report_notify[MOUSE_INPUT_REPORT])
        {
            slave_send_hid_data(hid_data, sizeof(hid_data),  MOUSE_INPUT_REPORT_VAL);
            app_env->hid_notify_cmp = false;
            if(log_cnt <50)
            LOGI("send  mouse data first pair\r\n");
        }
        else if(app_env->encrypt_cmp)
        {
            slave_send_hid_data(hid_data, sizeof(hid_data),  MOUSE_INPUT_REPORT_VAL);
            app_env->hid_notify_cmp = false;
            LOGI("send mouse data connected back\r\n");
        } else {
          #if USER_CONNECT_TIMMEOUT
          static uint32_t repeat = 0;
          if (repeat++ >= 100000) {
                slave_send_hid_data(hid_data, sizeof(hid_data),  MOUSE_INPUT_REPORT_VAL);
                app_env->hid_notify_cmp = false;
          //LOGI("pair_cmp 0x%x,enc 0x%x,rpt_ntfy 0x%x\r\n",app_env->pair_cmp,app_env->encrypt_cmp,
                //report_notify[MOUSE_INPUT_REPORT]);
          }
          #endif
        }
         
    #endif
    
    
    
    


    
        
//        
//        //send keyboard keycode
//        if(send_notify_type == 1) 
//        {
//            hid_data[0] = 0;
//            hid_data[1] = 0;
//            hid_data[2] = keycode;
//            hid_data[3] = 0;
//            hid_data[4] = 0;
//            hid_data[5] = 0;
//            hid_data[6] = 0;
//            hid_data[7] = 0;
//            if(app_env->pair_cmp && report_notify[KEYBOARD_INPUT_REPORT])
//            {
//                slave_send_hid_data(hid_data, sizeof(hid_data), KEYBOARD_INPUT_REPORT_VAL);
//                app_env->hid_notify_cmp = false;
//                LOGI("send  keyboard data first pair\r\n");
//            }
//            else if(app_env->encrypt_cmp)
//            {
//                slave_send_hid_data(hid_data, sizeof(hid_data), KEYBOARD_INPUT_REPORT_VAL);
//                app_env->hid_notify_cmp = false;
//                LOGI("send  keyboard data connected back\r\n");
//            }
//            keycode++;
//            if(keycode> _KEY_CAPSLOCK)
//            keycode = _KEY_A;
//        }
//        //send keyboard none_keycode 
//        if(send_notify_type == 2) 
//        {
//            hid_data[0] = 0;
//            hid_data[1] = 0;
//            hid_data[2] = _KEY_NONE;
//            hid_data[3] = 0;
//            hid_data[4] = 0;
//            hid_data[5] = 0;
//            hid_data[6] = 0;
//            hid_data[7] = 0;
//            if(app_env->pair_cmp && report_notify[KEYBOARD_INPUT_REPORT])
//            {
//                slave_send_hid_data(hid_data, sizeof(hid_data), KEYBOARD_INPUT_REPORT_VAL);
//                app_env->hid_notify_cmp = false;
//                LOGI("send  keyboard data first pair\r\n");
//            }
//            else if(app_env->encrypt_cmp)
//            {
//                slave_send_hid_data(hid_data, sizeof(hid_data), KEYBOARD_INPUT_REPORT_VAL);
//                app_env->hid_notify_cmp = false;
//                LOGI("send  keyboard data connected back\r\n");
//            }
//        }
        
        
        
        
//        send_notify_type++;
//        if(send_notify_type >= 3)
//        {
//            send_notify_type = 0;
//        }
    }
    
}
#endif
#endif // (BLE_APP_PRESENT)
