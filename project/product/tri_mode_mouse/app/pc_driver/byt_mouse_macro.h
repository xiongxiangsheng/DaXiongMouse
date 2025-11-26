/**
 * Copyright (c) @CompanyNameBeiyingTech 2024-2029. All rights reserved. \n
 *
 * Description: Beiying Mouse mouse macro header \n
 * V0.10\n
 * 2025-08-11, Author: @Xiong Xiang Sheng \n
 * History: Create file. \n
 */
 
#ifndef MOUSE_MACRO_H
#define MOUSE_MACRO_H

#include "app_mouse.h"

#ifdef __cplusplus
extern "C" {
#endif


#define MOUSE_MACRO_CYCLES			1
#define MOUSE_MACRO_TO_ANY_PRESS	2
#define MOUSE_MACRO_TO_RELEASE		4


typedef struct mouse_button_macro_data {
    uint8_t act0;
    uint8_t act1;
    uint8_t act2;
    uint8_t act3;
} byt_mouse_button_macro_data;

typedef struct {
    int8_t cmd_id;		//fixed 0x3F
    int8_t byte0;		//refer to 'button matrix' in <BY sle mouse driver protocol>
    int8_t byte1;
    int8_t byte2;
    int8_t byte3;
} low_latency_cmd_data_t;

void byt_mouse_send_macro(uint8_t* table, uint8_t pressed);
bool byt_mouse_data_macro_update(uint8_t* macro_data);

#ifdef __cplusplus
}
#endif

#endif //MOUSE_MACRO_H
