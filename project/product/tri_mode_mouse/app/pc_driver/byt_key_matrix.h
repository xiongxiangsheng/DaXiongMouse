/**
 * Copyright (c) @CompanyNameBeiyingTech 2024-2029. All rights reserved. \n
 *
 * Description: Beiying Mouse key matrix header \n
 * V0.10\n
 * 2025-08-11, Author: @Xiong Xiang Sheng \n
 * History: Create file. \n
 */
 
#ifndef MOUSE_KEY_MATRIX_H
#define MOUSE_KEY_MATRIX_H

#include "app_mouse.h"

#ifdef __cplusplus
extern "C" {
#endif


#define BUTTON_MATRIX_KEYBOARD 0
#define BUTTON_MATRIX_BUTTON 1
#define BUTTON_MATRIX_MEDIA 2
#define BUTTON_MATRIX_MACRO 3
#define BUTTON_MATRIX_CUSTOM 4
#define BUTTON_MATRIX_DPI 5
#define BUTTON_MATRIX_RATE 9
#define BUTTON_MATRIX_SNIPE 10

#define MOUSE_DPI_MODE_ADD			1
#define MOUSE_DPI_MODE_MINUS		2
#define MOUSE_DPI_MODE_LOOP			4
#define MOUSE_DPI_MODE_FINE_ADD		8
#define MOUSE_DPI_MODE_FINE_MINUS	16

#define MOUSE_RATE_SET		0
#define MOUSE_RATE_PLUS		1
#define MOUSE_RATE_MINUS	2
#define MOUSE_RATE_LOOP		3

#define MOUSE_SEND_KEYBOARD_DATA	1
#define MOUSE_SEND_CONSUMER_DATA	2
#define MOUSE_SEND_MACRO_DATA		3
#define MOUSE_SEND_COSTOM_DATA      4

#define MOUSE_KEYBOARD_ID	0x80
#define MOUSE_CONSUMER_ID	0x81
#define MOUSE_MACRO_DATA_ID	0x82
#define MOUSE_CUSTOM_ID     0x84
#define MOUSE_EMPTY_ID      0x8f

#define MOUSE_DATA_EP		1
#define KAYBOARD_DATA_EP	2
#define CUSTOM_DATA_EP		3

typedef struct {
	uint8_t keyboard_data_valid;
	uint8_t* keyboard_data;
	uint8_t keyboard_data_length;
} byt_mouse_keyboard_data_t;

typedef struct {
	uint8_t media_data_valid;
	uint8_t* media_data;
	uint8_t media_data_length;
} byt_mouse_media_data_t;

typedef struct {
    uint8_t changed;
    uint8_t setting;
} byt_mouse_dpi_t;

typedef enum {
    byt_mouse_wired = 0x00,
    byt_mouse_rf 	= 0x01,
    byt_mouse_ble   = 0x02,
    byt_mouse_DTM   = 0x03,
} byt_mouse_mode;

void multi_click_task(void);
void byt_mouse_button_matrix_process(uint8_t key_id, uint8_t pressed);
void usb_get_report_cbk(uint8_t **data, uint16_t *length, uint8_t *device_index, uint8_t pack_ind);
bool byt_mouse_data_button_update(uint8_t* button_data);
bool byt_mouse_data_sensor_update(uint8_t* sensor_data);

#ifdef __cplusplus
}
#endif

#endif //MOUSE_KEY_MATRIX_H
