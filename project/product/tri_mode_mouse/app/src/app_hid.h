/**
 ****************************************************************************************
 *
 * @file usr_server.h
 *
 * @brief Custom Server  profile database definitions.
 *
 * Copyright (c) 2022 - 2025, XinChip
 * All rights reserved.
 *
 ****************************************************************************************
 */
#ifndef _APP_HID_H_
#define _APP_HID_H_

#include "app_task.h"
#include "dbg.h"
#include "gatt.h"
#include "gatt_msg.h"
#include "rwble_hl_config.h"
#include "xc_gatt_server_api.h"
#include "xc6xxx.h"



#define CLIENT_CFG_DATA_LENGTH         2
#define HID_NOTIFY_DUMMY_DATA          15
#define KEYBOARD_OUTPUT_VAL_MAX_LENGTH (512)




#define KEYBOARD_REPORT_ID          0x1
//#define SYS_CONTROL_REPORT_ID       0x2
#define COUSTOM_CONTROL_REPORT_ID   0x2
#define MOUSE_POINT_REPORT_ID       0x3



#define PROTOCOL_MODE_UUID          0xFB,0x34,0x9B,0x5F,0x80,0x00,0x00,0x80,0x00,0x10,0x00,0x00,0x4E,0x2A,0x00,0x00
#define REPORT_UUID                 0xFB,0x34,0x9B,0x5F,0x80,0x00,0x00,0x80,0x00,0x10,0x00,0x00,0x4D,0x2A,0x00,0x00
#define REPORT_MAP_UUID             0xFB,0x34,0x9B,0x5F,0x80,0x00,0x00,0x80,0x00,0x10,0x00,0x00,0x4B,0x2A,0x00,0x00
#define BOOT_KB_IN_REPORT_UUID      0xFB,0x34,0x9B,0x5F,0x80,0x00,0x00,0x80,0x00,0x10,0x00,0x00,0x22,0x2A,0x00,0x00
#define BOOT_KB_OUT_REPORT_UUID     0xFB,0x34,0x9B,0x5F,0x80,0x00,0x00,0x80,0x00,0x10,0x00,0x00,0x32,0x2A,0x00,0x00
#define BOOT_MOUSE_IN_REPORT_UUID   0xFB,0x34,0x9B,0x5F,0x80,0x00,0x00,0x80,0x00,0x10,0x00,0x00,0x33,0x2A,0x00,0x00
#define HID_INFO_UUID               0xFB,0x34,0x9B,0x5F,0x80,0x00,0x00,0x80,0x00,0x10,0x00,0x00,0x4A,0x2A,0x00,0x00
#define HID_CTNL_PT_UUID            0xFB,0x34,0x9B,0x5F,0x80,0x00,0x00,0x80,0x00,0x10,0x00,0x00,0x4C,0x2A,0x00,0x00



enum hid_svc
{
    HOGPD_IDX_SVC ,
    // Protocol Mode
    HOGPD_IDX_PROTO_MODE_CHAR,
    HOGPD_IDX_PROTO_MODE_VAL,
     // Keyboard input report
    KEYBOARD_INPUT_REPORT_CHAR ,
    KEYBOARD_INPUT_REPORT_VAL,
    KEYBOARD_INPUT_REPORT_NTF_CFG, //5
    KEYBOARD_INPUT_REPORT_REP_REF,
    
     // Keyboard output report
    KEYBOARD_OUTPUT_REPORT_CHAR ,
    KEYBOARD_OUTPUT_REPORT_VAL,
    KEYBOARD_OUTPUT_REPORT_NTF_CFG,  //9
    KEYBOARD_OUTPUT_REPORT_REP_REF,   //10
   
    
      // Report 3
    HOGPD_IDX_REPORT3_CHAR ,
    HOGPD_IDX_REPORT3_VAL,
    HOGPD_IDX_REPORT3_NTF_CFG,
    HOGPD_IDX_REPORT3_REP_REF,
   
    
      // Mouse input report
    MOUSE_INPUT_REPORT_CHAR ,
    MOUSE_INPUT_REPORT_VAL,
    MOUSE_INPUT_REPORT_NTF_CFG,
    MOUSE_INPUT_REPORT_REP_REF,    //18
   
    
      // Report 5
    HOGPD_IDX_REPORT5_CHAR ,
    HOGPD_IDX_REPORT5_VAL,
    HOGPD_IDX_REPORT5_NTF_CFG,
    HOGPD_IDX_REPORT5_REP_REF,
   
    
      // Report 6
    HOGPD_IDX_REPORT6_CHAR ,
    HOGPD_IDX_REPORT6_VAL,
    HOGPD_IDX_REPORT6_NTF_CFG,
    HOGPD_IDX_REPORT6_REP_REF,     //26
    
    
    // Report Map
    HOGPD_IDX_REPORT_MAP_CHAR,
    HOGPD_IDX_REPORT_MAP_VAL,    //28
  
     // Boot Keyboard Input Report
    HOGPD_IDX_BOOT_KB_IN_REPORT_CHAR,
    HOGPD_IDX_BOOT_KB_IN_REPORT_VAL,
    HOGPD_IDX_BOOT_KB_IN_REPORT_NTF_CFG,

    // Boot Keyboard Output Report
    HOGPD_IDX_BOOT_KB_OUT_REPORT_CHAR,
    HOGPD_IDX_BOOT_KB_OUT_REPORT_VAL,
    
     // Boot Mouse Input Report
    HOGPD_IDX_BOOT_MOUSE_IN_REPORT_CHAR,
    HOGPD_IDX_BOOT_MOUSE_IN_REPORT_VAL,    //35
    HOGPD_IDX_BOOT_MOUSE_IN_REPORT_NTF_CFG,

     // HID Information
    HOGPD_IDX_HID_INFO_CHAR,
    HOGPD_IDX_HID_INFO_VAL,   //38
    
      // HID Control Point
    HOGPD_IDX_HID_CTNL_PT_CHAR,
    HOGPD_IDX_HID_CTNL_PT_VAL,
    
    HOGPD_ATT_MAX,
};



enum hid_reprot
{
    KEYBOARD_INPUT_REPORT ,
    KEYBOARD_OUTPUT_REPORT ,
    HID_REPORT3 ,
    MOUSE_INPUT_REPORT,
    HID_REPORT5 ,
    HID_REPORT6 ,
    MAX_HID_REPORT,
};


enum hogpd_report_cfg
{
    /// Input Report
    HOGPD_CFG_REPORT_IN     = 0x01,
    /// Output Report
    HOGPD_CFG_REPORT_OUT    = 0x02,
    //HOGPD_CFG_REPORT_FEAT can be used as a mask to check Report type
    /// Feature Report
    HOGPD_CFG_REPORT_FEAT   = 0x03,
    /// Input report with Write capabilities
    HOGPD_CFG_REPORT_WR     = 0x10,
};

/// HID Information structure
struct hids_hid_info
{
    /// bcdHID
    uint16_t bcdHID;
    /// bCountryCode
    uint8_t  bCountryCode;
    /// Flags
    uint8_t  flags;
};

/// HID Information bit values
enum hogp_info_bit
{
    /// Device capable of providing wake-up signal to a HID host
    HIDS_REMOTE_WAKE_CAPABLE           = 0x01,
    /// Normally connectable support bit
    HIDS_NORM_CONNECTABLE              = 0x02,
};


//keycode 

#define _KEY_NONE 0x00 // No key pressed
#define _KEY_ERR_OVF 0x01 //  Keyboard Error Roll Over - used for all slots if too many keys are pressed ("Phantom key")
// 0x02 //  Keyboard POST Fail
// 0x03 //  Keyboard Error Undefined
#define _KEY_A 0x04 // Keyboard a and A
#define _KEY_B 0x05 // Keyboard b and B
#define _KEY_C 0x06 // Keyboard c and C
#define _KEY_D 0x07 // Keyboard d and D
#define _KEY_E 0x08 // Keyboard e and E
#define _KEY_F 0x09 // Keyboard f and F
#define _KEY_G 0x0a // Keyboard g and G
#define _KEY_H 0x0b // Keyboard h and H
#define _KEY_I 0x0c // Keyboard i and I
#define _KEY_J 0x0d // Keyboard j and J
#define _KEY_K 0x0e // Keyboard k and K
#define _KEY_L 0x0f // Keyboard l and L
#define _KEY_M 0x10 // Keyboard m and M
#define _KEY_N 0x11 // Keyboard n and N
#define _KEY_O 0x12 // Keyboard o and O
#define _KEY_P 0x13 // Keyboard p and P
#define _KEY_Q 0x14 // Keyboard q and Q
#define _KEY_R 0x15 // Keyboard r and R
#define _KEY_S 0x16 // Keyboard s and S
#define _KEY_T 0x17 // Keyboard t and T
#define _KEY_U 0x18 // Keyboard u and U
#define _KEY_V 0x19 // Keyboard v and V
#define _KEY_W 0x1a // Keyboard w and W
#define _KEY_X 0x1b // Keyboard x and X
#define _KEY_Y 0x1c // Keyboard y and Y
#define _KEY_Z 0x1d // Keyboard z and Z

#define _KEY_1 0x1e // Keyboard 1 and !
#define _KEY_2 0x1f // Keyboard 2 and @
#define _KEY_3 0x20 // Keyboard 3 and #
#define _KEY_4 0x21 // Keyboard 4 and $
#define _KEY_5 0x22 // Keyboard 5 and %
#define _KEY_6 0x23 // Keyboard 6 and ^
#define _KEY_7 0x24 // Keyboard 7 and &
#define _KEY_8 0x25 // Keyboard 8 and *
#define _KEY_9 0x26 // Keyboard 9 and (
#define _KEY_0 0x27 // Keyboard 0 and )

#define _KEY_ENTER 0x28 // Keyboard Return (ENTER)
#define _KEY_ESC 0x29 // Keyboard ESCAPE
#define _KEY_BACKSPACE 0x2a // Keyboard DELETE (Backspace)
#define _KEY_TAB 0x2b // Keyboard Tab
#define _KEY_SPACE 0x2c // Keyboard Spacebar
#define _KEY_MINUS 0x2d // Keyboard - and _
#define _KEY_EQUAL 0x2e // Keyboard = and +
#define _KEY_LEFTBRACE 0x2f // Keyboard [ and {
#define _KEY_RIGHTBRACE 0x30 // Keyboard ] and }
#define _KEY_BACKSLASH 0x31 // Keyboard \ and |
#define _KEY_HASHTILDE 0x32 // Keyboard Non-US # and ~
#define _KEY_SEMICOLON 0x33 // Keyboard ; and :
#define _KEY_APOSTROPHE 0x34 // Keyboard ' and "
#define _KEY_GRAVE 0x35 // Keyboard ` and ~
#define _KEY_COMMA 0x36 // Keyboard , and <
#define _KEY_DOT 0x37 // Keyboard . and >
#define _KEY_SLASH 0x38 // Keyboard / and ?
#define _KEY_CAPSLOCK 0x39 // Keyboard Caps Lock


extern uint8_t slave_send_hid_data(uint8_t *data, uint8_t len, uint8_t att_idx);
extern uint8_t hid_svc_add(void);




#endif //_APP_HID_H_

