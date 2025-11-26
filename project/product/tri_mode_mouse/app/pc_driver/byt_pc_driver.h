/**
 * Copyright (c) @CompanyNameBeiyingTech 2024-2029. All rights reserved. \n
 *
 * Description: Beiying Mouse driver header \n
 * V0.10\n
 * 2025-08-11, Author: @Xiong Xiang Sheng \n
 * History: Create file. \n
 */
 
#ifndef MOUSE_PC_DRIVER_H
#define MOUSE_PC_DRIVER_H

#include "app_mouse.h"

#ifdef __cplusplus
extern "C" {
#endif

#define CUSTOM_RW_PAGE_REPORT_ID    0x09
#define RECV_MAX_LENGTH             64




typedef enum data_pack_index {
    BASIC_DATA = 1,
    SENSOR_DATA,
    BUTTON_DATA
} byt_data_pack_index;

#define MACRO_DATA 4


void byt_mouse_usb_receive_task_register(void);

#ifdef __cplusplus
}
#endif

#endif //MOUSE_PC_DRIVER_H
