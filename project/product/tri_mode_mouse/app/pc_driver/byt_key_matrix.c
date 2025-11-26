/**
 * Copyright (c) @CompanyNameBeiyingTech 2024-2029. All rights reserved. \n
 *
 * Description: Beiying Mouse key matrix source \n
 * Author: @Xiong Xiang Sheng \n
 * History: V0.10\n
 * 2025-08-11, Create file. \n
 */
//#include "rf_2_4g_main.h"
#include "usbd_def.h"
#include "usbd_hid_keyboard.h"
#include "usbd_hid_mouse.h"
#include "usbd_hid_custom.h"
#include "byt_key_matrix.h"


//#define XXS_MOUSE_BUTTON_MATRIX_TEST  1


#define BYT_MOUSE_CLICK_TIMING 80
#define KEYBOARD_DATA_LENGTH   8
#define MEDIA_DATA_LENGTH      2

uint8_t matrix_2p4g_non_mouse_data_flag = 0;		//1-keyboard, 2-consumer, 3-macro

byt_mouse_keyboard_data_t mouse_send_keyboard;
uint8_t matrix_keyboard_data[8] = {0};

byt_mouse_media_data_t mouse_send_media;
uint8_t mouse_media_data[4] = {0};

uint8_t g_button_multi_function_process_in_use = 0;  //0-nothing, 1-macro play, 2-multi click, 3-send data pack, 4-send keyboard

bool g_mouse_data_button_changed = false;
bool g_mouse_dpi_changed = false;
bool g_mouse_rate_changed = false;

byt_mouse_dpi_t byt_Mouse_dpi = {
    .changed = 0,
    .setting = 3
};

static uint8_t g_button_to_do_click = 0;

static uint16_t g_byt_macro_step = 0;
static uint16_t g_byt_macro_step_total = 0;

static uint8_t multi_click_task_id = 0xff;

static uint8_t actively_data[64] = {0};

uint8_t mouse_report_rate = 3;		//3=1k, 2=500, 1=250, 0=125

static uint8_t* byt_data_pack = NULL;
static uint8_t pack_data_length = 0;

const uint8_t button_table_ptr[11] = {0, 0, 0, 36, 16, 20, 24, 28, 32, 40, 44};		//pointer to byt_pack_data_button table

uint8_t byt_pack_data_button[64] = {  //will change to a point to byt_peripheral.c 'byt_mouse_button_t byt_mouse_button'
    0x0A,
    0x26,                           //1 checksum
    0x23,                           //2 main CMD
    0x00,                           //3 sub CMD
    0x01,                           //4 total pack
    0x00,                           //5 current pack (start from 0)
    0x38,                           //6 data length (56)
    0x00,                           //7 pack refernce
    3,                              //8 debounce
    0, 0, 0, 0, 0, 0, 0,            //9 reserved
    0x01, 0x01, 0x01, 0x50,         //16 left                   //byt_mouse_matrix_click(pin, 1);
#ifdef XXS_MOUSE_BUTTON_MATRIX_TEST
    //0x01, 0x02, 0x03, 0x50,         //20 right to 3 click       //byt_mouse_matrix_click(pin, 2);
	0x03, 0x01, 0x01, 0x00,         //20 right to macro 1st     //byt_mouse_matrix_click(pin, 2);
	0x02, 0x00, 0x92, 0x01,			//24 Mid to 'Clac'          //byt_mouse_matrix_click(pin, 3);
	0x00, 0x00, 0x04, 0x00,         //28 forward to keyboard 'a'//byt_mouse_matrix_click(pin, 4);
#else
	0x01, 0x02, 0x01, 0x50,			//20 right                  //byt_mouse_matrix_click(pin, 2);
	0x01, 0x03, 0x01, 0x50,         //24 mid                    //byt_mouse_matrix_click(pin, 3);
	0x01, 0x04, 0x01, 0x50,         //28 forward                //byt_mouse_matrix_click(pin, 4);
#endif
    0x01, 0x05, 0x01, 0x50,         //32 backward               //byt_mouse_matrix_click(pin, 5);
    0x05, 0x04, 0x00, 0x00,         //36 dpi (loop)             //byt_mouse_matrix_click(pin, 6); 7
    0x09, 0x03, 0x00, 0x02,         //40 report rate            //byt_mouse_matrix_click(pin, 7); 8
    0x0A, 0x00, 0x00, 0x00,         //44 snipe                  //byt_mouse_matrix_click(pin, 8); 9
    0, 0, 0, 0, 0, 0, 0, 0,         //48 reserved
    0, 0, 0, 0, 0, 0, 0, 0,
};

uint8_t sle_pack_data_sensor[64] = {                //will change to a point to byt_peripheral.c 'byt_sle_mouse_sensor_t byt_mouse_sensor'
    0x0A,
    0x4F,                           //1 checksum
    0x21,                           //2 main CMD
    0x00,                           //3 sub CMD
    0x01,                           //4 total pack
    0x00,                           //5 current pack (start from 0)
    0x37,                           //6 data length (55 bytes)
    0x00,                           //7 pack refernce
    0x01,                           //8 sensor inform down 3395
    0x03,                           //9 currents rate 1000 (need update when send report)
    0x26,                           //10 currents DPI of total DPI (need update when send report)
    0,                              //11 LOD distance
    0,                              //12 performance
    0,                              //13 reserved
    0x0B, 0x00, 0x16, 0x00, 0x22, 0x00, 0x50, 0x00, 0x73, 0x00, 0xEB, 0x00, 0x00, 0x00,         //14 currents X dpi
    0x0B, 0x00, 0x16, 0x00, 0x22, 0x00, 0x50, 0x00, 0x73, 0x00, 0xEB, 0x00, 0x00, 0x00,         //28 currents Y dpi
    //yelloe,    cyan,        green,     purple,      blue,      red,       NULL
    //255, 255, 0, 0, 255, 255, 0, 255, 0, 255, 0, 255, 0, 0, 255, 255, 0, 0, 0, 0, 0,     		//42 dpi indicator colors
	//red       ,green     ,blue      ,Yellow,     ,purple,     ,cyan        ,white
    255, 0, 0, 0, 255, 0, 0, 0, 255, 255, 255, 0, 255, 0, 255, 0, 255, 255, 255, 255, 255,	//42 dpi indicator colors
    0                               //63 fill 0
};

uint8_t byt_pack_data_basic[64] = {
    0x0A,
    0x9C,                           //1 checksum
    0x01,                           //2 main CMD
    0x00,                           //3 sub CMD
    0x01,                           //4 total pack num
    0x00,                           //5 current pack (starting from 0)
    17,                             //6 valid data length
    0x00,                           //7 pack refernce
    0x07,0x00,                      //8 version: Mouse5V0.07s
    0x0B,0x00,0x00,0x00,0x00,0x04,  //10 pin: 0x0B0000000004 inphic in10 sle mouse
    0x00,                           //16 mode: 0-wired, 1-rf
    0x01,                           //17 RF: connected
    0x64,                           //18 Battery: 100%
    0x11,                           //19 profile: 1 of 1
    0x03,                           //20 Max rate: 1000
    0x01,                           //21 sensor infom: down 3395
    0x07,0x02,                      //22 max dpi: 0x0207 = 519 (dpi 26000)
    0x01,                           //24 macro size: 1 (4096 bytes)
    0,0,0,0,0,0,0,0,                //25 reserved
    0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0
};

extern USBD_HandleTypeDef hUsbDeviceFS;
extern uint8_t dummy_macro_data[];

void multi_click_task(void)
{
	Mouse_Btn_u buttons;

	if(g_button_multi_function_process_in_use == 2){      //multi-click process
		g_byt_macro_step++;
		DEBUG("step %d\r\n", g_byt_macro_step);
        if(g_byt_macro_step < g_byt_macro_step_total){
			buttons = byt_mouse_button_get_keys();
            if(g_byt_macro_step & 0x01){    //odd
				buttons.value &= ~(1 << (g_button_to_do_click));
            }else{                          //even
				buttons.value |= (1 << (g_button_to_do_click));
                if(g_byt_macro_step_total == 10){   //if click times set 5 means endness click
                    g_byt_macro_step -= 2;          //forever
                }
            }
			byt_mouse_button_set_keys(buttons);
            return;
        }else if(g_byt_macro_step == g_byt_macro_step_total){
            scheduler_disable(multi_click_task_id);
            g_button_multi_function_process_in_use = 0;
        }
	}else if(!g_button_multi_function_process_in_use){
		scheduler_disable(multi_click_task_id);
		DEBUG("scheduler end\r\n");
	}
}



static void multi_click_process(uint8_t click_key, uint8_t click_times, uint8_t pinterval)
{
	uint32_t interval;
	Mouse_Btn_u buttons;
	
	if(!click_times) return;
	
	if((click_key < 1) || (click_key > 5)){
        DEBUG("button invalid\r\n");
        return;
    }
	
	if(pinterval < BYT_MOUSE_CLICK_TIMING) interval = BYT_MOUSE_CLICK_TIMING;
    else interval = pinterval;
	
	g_button_to_do_click = click_key - 1;
	buttons = byt_mouse_button_get_keys();
	buttons.value |= (1 << (g_button_to_do_click));
	byt_mouse_button_set_keys(buttons);
	
	g_byt_macro_step = 0;
    g_byt_macro_step_total = click_times*2;
	
	g_button_multi_function_process_in_use = 2;
	//kick off scheduler !!!
	
	DEBUG("scheduler start\r\n");
	if(multi_click_task_id == 0xff){
		multi_click_task_id = scheduler_register(multi_click_task, interval/2);
		if(multi_click_task_id == 0xff){
			DEBUG("Multiclick Scheduler fail\r\n");
		}
	}else{
		scheduler_enable(multi_click_task_id, interval/2);
	}
}



static void byt_mouse_dpi(uint8_t* table)
{
	dpi_btn_callback(table[1]);
}

static void byt_mouse_report_rate(uint8_t* table)
{
	switch(table[1])
	{
		case MOUSE_RATE_LOOP:
			if(++mouse_report_rate > 3){
				mouse_report_rate = 0;
			}
		break;
		
		case MOUSE_RATE_PLUS:
			if(mouse_report_rate<3){
				mouse_report_rate++;
			}
		break;
		
		case MOUSE_RATE_MINUS:
			if(mouse_report_rate){
				mouse_report_rate--;
			}
		break;
		
		case MOUSE_RATE_SET:
			if(table[3] <= 3){
				mouse_report_rate = table[3];
			}
		break;
		
		default:

		break;
	}
}

static void keboard_btn_process(uint8_t* table, uint8_t pressed)
{
	//Mouse_Btn_u buttons;
	
	if(device_mode == DEVICE_MODE_USB)
	{
		if(pressed){
			matrix_keyboard_data[0] = table[1];
			matrix_keyboard_data[1] = 0;
			matrix_keyboard_data[2] = table[2];
			matrix_keyboard_data[3] = table[3];
			memset(&matrix_keyboard_data[4], 0, 4);
			mouse_send_keyboard.keyboard_data = matrix_keyboard_data;
			mouse_send_keyboard.keyboard_data_length = KEYBOARD_DATA_LENGTH;
			mouse_send_keyboard.keyboard_data_valid = true;
			USBD_HID_Keyboard_FirstSendReport(&hUsbDeviceFS, matrix_keyboard_data, 8);
		}else{
			memset(matrix_keyboard_data, 0, 8);
			mouse_send_keyboard.keyboard_data = matrix_keyboard_data;
			mouse_send_keyboard.keyboard_data_length = KEYBOARD_DATA_LENGTH;
			mouse_send_keyboard.keyboard_data_valid = true;
			USBD_HID_Keyboard_FirstSendReport(&hUsbDeviceFS, matrix_keyboard_data, 8);
		}
	}
	else if(device_mode == DEVICE_MODE_RF24)
	{
		//buttons = byt_mouse_button_get_keys();
		if(pressed){
			matrix_keyboard_data[0] = table[1];
			matrix_keyboard_data[1] = table[2];
			matrix_keyboard_data[2] = table[3];
			matrix_2p4g_non_mouse_data_flag = MOUSE_SEND_KEYBOARD_DATA;
		}else{
			memset(matrix_keyboard_data, 0, 3);
			matrix_2p4g_non_mouse_data_flag = MOUSE_SEND_KEYBOARD_DATA;
		}
	}
}

static void byt_mouse_send_media(uint8_t* table, uint8_t pressed)
{
	if(device_mode == DEVICE_MODE_USB)
	{
		if(pressed)
		{
			mouse_media_data[0] = 0x03;			//RID Consumer ID
			mouse_media_data[1] = table[2];
			mouse_media_data[2] = table[3];
			USBD_HID_Custom_FirstSendReport(&hUsbDeviceFS, mouse_media_data, 3);
		}
		else
		{
			mouse_media_data[0] = 0x03;			//RID Consumer ID
			mouse_media_data[1] = 0;
			mouse_media_data[2] = 0;
			USBD_HID_Custom_FirstSendReport(&hUsbDeviceFS, mouse_media_data, 3);
		}
	}
	else if(device_mode == DEVICE_MODE_RF24)
	{
		if(pressed)
		{
			mouse_media_data[0] = 0x03;			//RID Consumer ID
			mouse_media_data[1] = table[2];
			mouse_media_data[2] = table[3];
			matrix_2p4g_non_mouse_data_flag = MOUSE_SEND_CONSUMER_DATA;
			//
		}
		else
		{
			mouse_media_data[0] = 0x03;			//RID Consumer ID
			mouse_media_data[1] = 0;
			mouse_media_data[2] = 0;
			matrix_2p4g_non_mouse_data_flag = MOUSE_SEND_CONSUMER_DATA;
			//
		}
	}
}

static void byt_mouse_send_custom_define(uint8_t* table, uint8_t pressed)
{
	if(device_mode == DEVICE_MODE_USB)
	{
		if(pressed)
		{
			actively_data[0] = 0x0A;			//RID Consumer ID
			actively_data[1] = 0xFA;
			actively_data[2] = 0x08;
			actively_data[3] = table[0];
			actively_data[4] = table[1];
			actively_data[5] = table[2];
			actively_data[6] = table[3];
			memset(actively_data, 0, 57);
			USBD_HID_Custom_SendReport(&hUsbDeviceFS, actively_data, 64);
		}
	}
	else if(device_mode == DEVICE_MODE_RF24)
	{
		if(pressed)
		{
			mouse_media_data[0] = 0x04;			//RID Consumer ID
			mouse_media_data[1] = table[2];
			mouse_media_data[2] = table[3];
			matrix_2p4g_non_mouse_data_flag = MOUSE_SEND_COSTOM_DATA;
			//
		}
	}
}

/**
 * @brief       Mouse key Mareix process
 * @param       uint8_t key_id physical key ID
 *              uint8_t pressed 1=pressed 0=released
 * @retval      void
 */
//1 -- pressed, 0 -- released
void byt_mouse_button_matrix_process(uint8_t key_id, uint8_t pressed)
{
	uint8_t* table_pts;
	uint8_t mouse_key;
	Mouse_Btn_u buttons;
	
	extern uint8_t g_byt_macro_play_any_pressed;
	g_byt_macro_play_any_pressed = 1;
	
	table_pts = &byt_pack_data_button[button_table_ptr[key_id]];
	
	if(table_pts[0] == 0 && table_pts[1] == 0 && table_pts[2] == 0 && table_pts[3] == 0) return;
	
	switch(table_pts[0])
	{
		case BUTTON_MATRIX_BUTTON:
			mouse_key = table_pts[1];	//key_id code
			if((mouse_key < 1) || (mouse_key > 5)){
				DEBUG("button invalid\r\n");
				return;
			}
			g_button_to_do_click = mouse_key-1;
			if(table_pts[2] == 1){						//Single click
				buttons = byt_mouse_button_get_keys();
				if(pressed){
					buttons.value |= (1 << (g_button_to_do_click));
				}
				else{
					buttons.value &= ~(1 << (g_button_to_do_click));
				}
				byt_mouse_button_set_keys(buttons);
			}else if(table_pts[2] == 2){				//double click
				if(!g_button_multi_function_process_in_use){
					if(pressed){
						multi_click_process(mouse_key, 2, table_pts[3]);
					}
				}
			}else if(table_pts[2] == 3){				//triple click
				if(!g_button_multi_function_process_in_use){
					if(pressed){
						multi_click_process(mouse_key, 3, table_pts[3]);
					}
				}
			}else if(table_pts[2] == 0xFF){
				if(!g_button_multi_function_process_in_use){
					if(pressed){
						multi_click_process(mouse_key, 5, table_pts[3]);
					}
				}else if(g_button_multi_function_process_in_use == 2){  //button released, stop click
					if(!pressed){
						buttons.value &= ~(1 << (g_button_to_do_click));
						g_button_multi_function_process_in_use = 0;
					}
				}
			}
		break;
			
		case BUTTON_MATRIX_DPI:
			if(!pressed){			//release active
				byt_mouse_dpi(table_pts);
			}
		break;
			
		case BUTTON_MATRIX_KEYBOARD:
			if(!g_button_multi_function_process_in_use)
			{
				keboard_btn_process(table_pts, pressed);
			}
		break;
			
		case BUTTON_MATRIX_MACRO:
			if(pressed){
				//DEBUG("MACRO1 ");
				if(!g_button_multi_function_process_in_use)
				{
					//DEBUG("2 ");
					byt_mouse_send_macro(table_pts, pressed);
				}
			}
			else
			{
				extern uint8_t g_byt_macro_play_button_released;
				g_byt_macro_play_button_released = 1;
			}
		break;
			
		case BUTTON_MATRIX_SNIPE:
			if(table_pts[1] != byt_mouse_get_current_dpi())
			{
				if(pressed)
				{
					set_mouse_sensor_dpi(table_pts[1]);
				}
				else
				{
					set_mouse_sensor_dpi(byt_mouse_get_current_dpi());
				}
			}
		break;
		
		case BUTTON_MATRIX_MEDIA:
			if(!g_button_multi_function_process_in_use)
			{
				byt_mouse_send_media(table_pts, pressed);
			}
		break;
			
		case BUTTON_MATRIX_RATE:
			if(pressed)
			{
				byt_mouse_report_rate(table_pts);
			}
		break;
		
		case BUTTON_MATRIX_CUSTOM:
			if(!g_button_multi_function_process_in_use)
			{
				byt_mouse_send_custom_define(table_pts, pressed);
			}
		break;
			
		default:

		break;
	}
}


//wired mouse send data to driver
void byt_sle_mouse_pack_data(uint8_t** data, uint8_t* length, uint8_t pack_ind)
{
	static uint8_t mouse_general_reply_data[64];
	
	if(pack_ind == BUTTON_DATA){

        //calc checksum
        byt_pack_data_button[1] = 0;
        for(int i=2; i<64; i++) byt_pack_data_button[1] += byt_pack_data_button[i];

        *data = (uint8_t*) byt_pack_data_button;
        *length = sizeof(byt_pack_data_button);
	}else if(pack_ind == SENSOR_DATA){
		sle_pack_data_sensor[1] = 0;
		for(int i=2; i<64; i++) sle_pack_data_sensor[1] += sle_pack_data_sensor[i];

        *data = (uint8_t*) sle_pack_data_sensor;
        *length = sizeof(sle_pack_data_sensor);
	}else if(pack_ind == BASIC_DATA){
		byt_pack_data_basic[15] = 0x04;
        byt_pack_data_basic[16] = byt_mouse_wired;
        byt_pack_data_basic[20] = 3;                //max report rate 3-1000 @ wired

        //calc checksum
        byt_pack_data_basic[1] = 0;
        for(int i=2; i<64; i++) byt_pack_data_basic[1] += byt_pack_data_basic[i];

        *data = (uint8_t*) byt_pack_data_basic;
        *length = sizeof(byt_pack_data_basic);
	}else if(pack_ind == MACRO_DATA){
		mouse_general_reply_data[0] = 0x0A;
		mouse_general_reply_data[2] = 0x31;
		mouse_general_reply_data[3] = 0;
		mouse_general_reply_data[4] = 1;
		mouse_general_reply_data[5] = 0;
		mouse_general_reply_data[6] = 56;
		mouse_general_reply_data[7] = 0;
		memcpy(&mouse_general_reply_data[8], dummy_macro_data, 56);

        //calc checksum
        mouse_general_reply_data[1] = 0;
        for(int i=2; i<64; i++) mouse_general_reply_data[1] += mouse_general_reply_data[i];

        *data = (uint8_t*) mouse_general_reply_data;
        *length = sizeof(mouse_general_reply_data);
    }else{
        *data = NULL;
        *length = 0;
    }
}



//wired mouse report data
void usb_get_report_cbk(uint8_t **data, uint16_t *length, uint8_t *device_index, uint8_t pack_ind)
{
    byt_sle_mouse_pack_data(&byt_data_pack, &pack_data_length, pack_ind);

    *data = (uint8_t *) byt_data_pack;
    *length = pack_data_length;
    *device_index = CUSTOM_DATA_EP;
}

//received settings from driver 
bool byt_mouse_data_button_update(uint8_t* button_data)
{
    memcpy(&byt_pack_data_button[2], button_data, 62);
    //nv button update here
    g_mouse_data_button_changed = true;
	return true;
}

//received sonsor data from PC via rf or wired
bool byt_mouse_data_sensor_update(uint8_t* sensor_data)
{
	memcpy(dummy_macro_data, sensor_data, 56);
	
	g_mouse_dpi_changed = true;                         //for LED indicator
	byt_Mouse_dpi.changed = true;                       //for sensor update
	
	return true;
}
