/**
 * Copyright (c) @CompanyNameBeiyingTech 2024-2029. All rights reserved. \n
 *
 * Description: Beiying Mouse mouse macro source \n
 * Author: @Xiong Xiang Sheng \n
 * History: V0.10\n
 * 2025-08-11, Create file. \n
 */
//#include "rf_2_4g_main.h"
#include "usbd_def.h"
#include "usbd_hid_keyboard.h"
#include "usbd_hid_mouse.h"
#include "byt_mouse_macro.h"


static uint8_t mouse_macro_task_id = 0xff;

static uint16_t g_byt_macro_step = 0;
static uint16_t g_byt_macro_step_total = 0;

uint8_t g_byt_macro_play_mode = 0;
uint8_t g_byt_macro_play_times = 0;
uint8_t g_byt_macro_play_any_pressed = 0;
uint8_t g_byt_macro_play_button_released = 0;
bool g_mouse_macro_changed = false;

low_latency_cmd_data_t g_mouse_rf_macro_data = {MOUSE_MACRO_DATA_ID, 0, 0, 0, 0};
static byt_mouse_button_macro_data* mouse_macro_act_table1 = NULL;

static uint8_t macro_keyboard_data[8] = {0};    //mouse send keyboard data 

uint8_t dummy_macro_data[1024] = {   		//will change to a pointer point to byt_peripheral.c 'byt_sle_mouse_macro_t byt_mouse_macro'
    0x04, 0x00, 0x2C, 0x00,                 //address 0, macro length 0x2C
    0x0B, 'B', 'e', 'i', ' ', 'Y', 'i', 'n', 'g', ' ', '#', '1',
    0x10, 0x00, 0x32, 0xE1, 0x00, 0x00, 0x64, 0x04, 0x80, 0x00, 0x32, 0x04, 0x90, 0x00, 0x32, 0xE1,
    0x00, 0x00, 0xC8, 0x05, 0x80, 0x00, 0xC8, 0x05, 0x00, 0x01, 0x2C, 0x06, 0x80, 0x01, 0x2C, 0x06,
};

extern USBD_HandleTypeDef hUsbDeviceFS;

extern uint8_t g_button_multi_function_process_in_use;
extern uint8_t matrix_2p4g_non_mouse_data_flag;				//1-keyboard, 2-consumer, 3-macro


static void byt_mouse_wired_macro_sned_key(byt_mouse_button_macro_data* my_data)
{
	if((!my_data->act0) && (!my_data->act3))
	{
		memset(macro_keyboard_data, 0, 8);
		USBD_HID_Keyboard_FirstSendReport(&hUsbDeviceFS, macro_keyboard_data, 8);
	}
	
	if(!(my_data->act0 & 0x80)){     			//bit7=0 pressed
		if((my_data->act0 & 0x70) == 0x10)		// bit6 bit5 bit4 = 001 modify key
		{
			macro_keyboard_data[0] |= 1 << (my_data->act3 & 0x07);
			//send usb data
			USBD_HID_Keyboard_FirstSendReport(&hUsbDeviceFS, macro_keyboard_data, 8);
		}
		else if((my_data->act0 & 0x70) == 0x00)	//bit6 bit5 bit4 = 000 HID key
		{
			 for(int i =2; i<8; i++){
				if(macro_keyboard_data[i] == 0){
					macro_keyboard_data[i] = my_data->act3;
					//send usb data
					USBD_HID_Keyboard_FirstSendReport(&hUsbDeviceFS, macro_keyboard_data, 8);
					return;
				 }
			}
		}
	}else{															//bit7=1 released
		if((my_data->act0 & 0x70) == 0x10)		// bit6 bit5 bit4 = 001 modify key
		{
			macro_keyboard_data[0] &= ~(1 << (my_data->act3 & 0x07));
			//send usb data
			USBD_HID_Keyboard_FirstSendReport(&hUsbDeviceFS, macro_keyboard_data, 8);
		}
		else if((my_data->act0 & 0x70) == 0x00)	//bit6 bit5 bit4 = 000 HID key
		{
			for(int i =2; i<8; i++){
				if(macro_keyboard_data[i] == my_data->act3){
					macro_keyboard_data[i] = 0;
					//send usb data
					USBD_HID_Keyboard_FirstSendReport(&hUsbDeviceFS, macro_keyboard_data, 8);
					return;
				}
			}
		}
	}
}


void mouse_macro_task(void)
{
	uint32_t interval;
	
	if(device_mode == DEVICE_MODE_RF24)					//RF mode data send to dongle
	{
		if(g_button_multi_function_process_in_use == 1){        //macro play process
			if(g_byt_macro_play_mode == 2){             //mode2
				if(g_byt_macro_play_any_pressed){       //finish condition, last send a empty data for release all keys
					g_byt_macro_play_mode = 0;
					g_byt_macro_play_any_pressed = 0;
					g_mouse_rf_macro_data.cmd_id = 0x3F;
					g_mouse_rf_macro_data.byte0 = 3; //sle_button_macro_matrix.byte1;
					g_mouse_rf_macro_data.byte1 = 0;
					g_mouse_rf_macro_data.byte2 = 0;
					g_mouse_rf_macro_data.byte3 = 0;
					interval = 50;
					matrix_2p4g_non_mouse_data_flag = MOUSE_SEND_MACRO_DATA;

					scheduler_enable(mouse_macro_task_id, interval);
					g_button_multi_function_process_in_use = 0;
					return;
				}
			}else if(g_byt_macro_play_mode == 4){       //mode4
				if(g_byt_macro_play_button_released){   //finish condition, last send a empty data for release all keys
					g_byt_macro_play_mode = 0;
					g_byt_macro_play_button_released = 0;
					g_mouse_rf_macro_data.cmd_id = 0x3F;
					g_mouse_rf_macro_data.byte0 = 3; //sle_button_macro_matrix.byte1;
					g_mouse_rf_macro_data.byte1 = 0;
					g_mouse_rf_macro_data.byte2 = 0;
					g_mouse_rf_macro_data.byte3 = 0;
					interval = 50;
					matrix_2p4g_non_mouse_data_flag = MOUSE_SEND_MACRO_DATA;

					scheduler_enable(mouse_macro_task_id, interval);
					g_button_multi_function_process_in_use = 0;
					return;
				}
			}
			g_byt_macro_step++;
			DEBUG("2step %d\r\n", g_byt_macro_step);
			if(g_byt_macro_step < g_byt_macro_step_total){          //send macro data one by one
				g_mouse_rf_macro_data.cmd_id = 0x3F;
				g_mouse_rf_macro_data.byte0 = 3; //sle_button_macro_matrix.byte1;
				g_mouse_rf_macro_data.byte1 = mouse_macro_act_table1[g_byt_macro_step].act0 & 0xF0;
				g_mouse_rf_macro_data.byte2 = mouse_macro_act_table1[g_byt_macro_step].act3;
				g_mouse_rf_macro_data.byte3 = 0;
				interval = ((mouse_macro_act_table1[g_byt_macro_step].act0 & 0x0F) * 0x010000) + ((mouse_macro_act_table1[g_byt_macro_step].act1) * 0x100)
					+ (mouse_macro_act_table1[g_byt_macro_step].act2);
				matrix_2p4g_non_mouse_data_flag = MOUSE_SEND_MACRO_DATA;

				scheduler_enable(mouse_macro_task_id, interval/2);
				return;
			}else if(g_byt_macro_step == g_byt_macro_step_total){      //final send a empty data for release all keys
				g_mouse_rf_macro_data.cmd_id = 0x3F;
				g_mouse_rf_macro_data.byte0 = 3; //sle_button_macro_matrix.byte1;
				g_mouse_rf_macro_data.byte1 = 0;
				g_mouse_rf_macro_data.byte2 = 0;
				g_mouse_rf_macro_data.byte3 = 0;
				interval = 50;
				matrix_2p4g_non_mouse_data_flag = MOUSE_SEND_MACRO_DATA;
				scheduler_enable(mouse_macro_task_id, interval);
				return;
			}
			//a set of macro complete
			if(g_byt_macro_play_mode==1){
				g_byt_macro_play_times--;
				if(g_byt_macro_play_times){     //if total times unfinish, continuous
					g_byt_macro_step = 0;
					g_mouse_rf_macro_data.cmd_id = 0x3F;
					g_mouse_rf_macro_data.byte0 = 0x03;  //sle_button_macro_matrix.byte1;
					g_mouse_rf_macro_data.byte1 = mouse_macro_act_table1[g_byt_macro_step].act0 & 0xF0;
					g_mouse_rf_macro_data.byte2 = mouse_macro_act_table1[g_byt_macro_step].act3;
					g_mouse_rf_macro_data.byte3 = 0;

					interval = ((mouse_macro_act_table1[g_byt_macro_step].act0 & 0x0F) * 0x010000) + ((mouse_macro_act_table1[g_byt_macro_step].act1) * 0x100)
						+ (mouse_macro_act_table1[g_byt_macro_step].act2);
					matrix_2p4g_non_mouse_data_flag = MOUSE_SEND_MACRO_DATA;

					scheduler_enable(mouse_macro_task_id, interval/2);
					return;
				}else{
					scheduler_disable(mouse_macro_task_id);    //total timers  finish, stop
					DEBUG("scheduler end 3\r\n");
					g_byt_macro_play_mode = 0;
					g_button_multi_function_process_in_use = 0;
					return;
				}
			}else if((g_byt_macro_play_mode == 2) || (g_byt_macro_play_mode == 4)){  //if mode2 or mode4 endness continuous
				g_byt_macro_step = 0;
				g_mouse_rf_macro_data.cmd_id = 0x3F;
				g_mouse_rf_macro_data.byte0 = 0x03;  //sle_button_macro_matrix.byte1;
				g_mouse_rf_macro_data.byte1 = mouse_macro_act_table1[g_byt_macro_step].act0 & 0xF0;
				g_mouse_rf_macro_data.byte2 = mouse_macro_act_table1[g_byt_macro_step].act3;
				g_mouse_rf_macro_data.byte3 = 0;

				interval = ((mouse_macro_act_table1[g_byt_macro_step].act0 & 0x0F) * 0x010000) + ((mouse_macro_act_table1[g_byt_macro_step].act1) * 0x100)
					+ (mouse_macro_act_table1[g_byt_macro_step].act2);
				matrix_2p4g_non_mouse_data_flag = MOUSE_SEND_MACRO_DATA;

				scheduler_enable(mouse_macro_task_id, interval/2);
			}
		}
		else if(!g_button_multi_function_process_in_use){
			scheduler_disable(mouse_macro_task_id);
			DEBUG("scheduler end 4\r\n");
		}
	}
	else if(device_mode == DEVICE_MODE_USB)			//wired mode,data send to USB
	{
		if(g_button_multi_function_process_in_use == 1){        //macro play process
			if(g_byt_macro_play_mode == 2){             //mode2
				if(g_byt_macro_play_any_pressed){       //finish condition, last send a empty data for release all keys
					g_byt_macro_play_mode = 0;
					g_byt_macro_play_any_pressed = 0;

					memset(macro_keyboard_data, 0, 8);
					USBD_HID_Keyboard_FirstSendReport(&hUsbDeviceFS, macro_keyboard_data, 8);

					interval = 50;
					scheduler_enable(mouse_macro_task_id, interval);
					g_button_multi_function_process_in_use = 0;
					return;
				}
			}else if(g_byt_macro_play_mode == 4){       //mode4
				if(g_byt_macro_play_button_released){   //finish condition, last send a empty data for release all keys
					g_byt_macro_play_mode = 0;
					g_byt_macro_play_button_released = 0;

					memset(macro_keyboard_data, 0, 8);
					USBD_HID_Keyboard_FirstSendReport(&hUsbDeviceFS, macro_keyboard_data, 8);

					interval = 50;
					scheduler_enable(mouse_macro_task_id, interval);
					g_button_multi_function_process_in_use = 0;
					return;
				}
			}
			g_byt_macro_step++;
			//DEBUG("1step %d\r\n", g_byt_macro_step);
			if(g_byt_macro_step < g_byt_macro_step_total){          //send macro data one by one
				
				byt_mouse_button_macro_data* macro_data;		
				macro_data = &mouse_macro_act_table1[g_byt_macro_step];
				
				interval = ((mouse_macro_act_table1[g_byt_macro_step].act0 & 0x0F) * 0x010000) + ((mouse_macro_act_table1[g_byt_macro_step].act1) * 0x100)
					+ (mouse_macro_act_table1[g_byt_macro_step].act2);

				byt_mouse_wired_macro_sned_key(macro_data);

				scheduler_enable(mouse_macro_task_id, interval/2);
				return;
			}else if(g_byt_macro_step == g_byt_macro_step_total){      //final send a empty data for release all keys
				
				memset(macro_keyboard_data, 0, 8);
					USBD_HID_Keyboard_FirstSendReport(&hUsbDeviceFS, macro_keyboard_data, 8);
				
				interval = 50;

				scheduler_enable(mouse_macro_task_id, interval);
				return;
			}
			//a set of macro complete
			if(g_byt_macro_play_mode==1){
				g_byt_macro_play_times--;
				if(g_byt_macro_play_times){     //if total times unfinish, continuous
					g_byt_macro_step = 0;

					byt_mouse_button_macro_data* macro_data;		
					macro_data = &mouse_macro_act_table1[g_byt_macro_step];
					
					interval = ((mouse_macro_act_table1[g_byt_macro_step].act0 & 0x0F) * 0x010000) + ((mouse_macro_act_table1[g_byt_macro_step].act1) * 0x100)
						+ (mouse_macro_act_table1[g_byt_macro_step].act2);

					byt_mouse_wired_macro_sned_key(macro_data);

					scheduler_enable(mouse_macro_task_id, interval/2);
					return;
				}else{
					scheduler_disable(mouse_macro_task_id);    //total timers  finish, stop
					//DEBUG("scheduler end 1 %d\r\n", mouse_macro_task_id);
					g_byt_macro_play_mode = 0;
					g_button_multi_function_process_in_use = 0;
					return;
				}
			}else if((g_byt_macro_play_mode == 2) || (g_byt_macro_play_mode == 4)){  //if mode2 or mode4 endness continuous
				g_byt_macro_step = 0;

				byt_mouse_button_macro_data* macro_data;		
				macro_data = &mouse_macro_act_table1[g_byt_macro_step];
				
				interval = ((mouse_macro_act_table1[g_byt_macro_step].act0 & 0x0F) * 0x010000) + ((mouse_macro_act_table1[g_byt_macro_step].act1) * 0x100)
					+ (mouse_macro_act_table1[g_byt_macro_step].act2);
				
				byt_mouse_wired_macro_sned_key(macro_data);

				scheduler_enable(mouse_macro_task_id, interval/2);
			}
		}
		else if(!g_button_multi_function_process_in_use){
			scheduler_disable(mouse_macro_task_id);
			//DEBUG("scheduler end 2 %d\r\n", mouse_macro_task_id);
		}
	}
}

static uint16_t byt_get_macro_records_number(void)
{
	//DEBUG("L:%d %d\r\n", dummy_macro_data[0], dummy_macro_data[1]);
    return ((dummy_macro_data[0] + dummy_macro_data[1] * 256)/4);
}

static uint16_t byt_mouse_get_macro_data_length(void)
{
    uint16_t macro_number;
    uint16_t address_table_length;
    uint16_t data_length;
    uint16_t total_length1, total_length;

    address_table_length =  (dummy_macro_data[0] + dummy_macro_data[1] * 256);
    macro_number = address_table_length/4;
    if(!address_table_length){
        return 0;
    }

    data_length = 0;
    if(macro_number){
        for(int i=0; i<macro_number; i++){
            data_length += (dummy_macro_data[i*4 + 2] + dummy_macro_data[i*4 + 3] * 256);
        }
    }
    total_length = address_table_length + data_length;
    macro_number--;
    total_length1 = (dummy_macro_data[macro_number*4 + 0]  + dummy_macro_data[macro_number*4 + 1]*256) 
        + (dummy_macro_data[macro_number*4 + 2]  + dummy_macro_data[macro_number*4 + 3]*256);

    if(total_length == total_length1){
        return total_length;
    }

    return 0;
}

uint16_t byt_mouse_data_macro_print(void)
{
    uint16_t macro_number;
    uint16_t address_table_length;
    uint16_t data_length;
    uint16_t total_length1, total_length;

	total_length = byt_mouse_get_macro_data_length();
	DEBUG("table length:%d\r\n", total_length);
	
    address_table_length =  (dummy_macro_data[0] + dummy_macro_data[1] * 256);
    macro_number = address_table_length/4;
    if(macro_number == 0){
        DEBUG("macro data empty\r\n");
        return 0;
    }

    data_length = 0;
    if(macro_number){
        for(int i=0; i<macro_number; i++){
            data_length += (dummy_macro_data[i*4 + 2] + dummy_macro_data[i*4 + 3] * 256);
        }
    }
    total_length = address_table_length + data_length;
    macro_number--;
    total_length1 = (dummy_macro_data[macro_number*4 + 0]  + dummy_macro_data[macro_number*4 + 1]*256) 
        + (dummy_macro_data[macro_number*4 + 2]  + dummy_macro_data[macro_number*4 + 3]*256);
    
    DEBUG("total length1:%d ", total_length1);

    DEBUG("table length:%d, macro:%d, data length%d, total length:%d\r\n", address_table_length, macro_number+1, data_length, total_length);

    DEBUG("macro data:");
    for(int i=0; i<total_length; i++){
        DEBUG(" %x", dummy_macro_data[i]);
        delay_us(100);
    }
    DEBUG("\r\n");

    return total_length;
}

static void byt_mouse_send_macro_process(uint16_t act_length)
{
	uint32_t interval;

	if(g_button_multi_function_process_in_use == 1){
        return;
    }
	
	if(!act_length) return;
	
	//DEBUG("5 %d ", act_length);
	g_byt_macro_step = 0;
	g_byt_macro_step_total = act_length;    //sizeof(mouse_macro_act_table1)/4;
	
	if(device_mode == DEVICE_MODE_RF24)
	{
		g_mouse_rf_macro_data.cmd_id = MOUSE_MACRO_DATA_ID;
		g_mouse_rf_macro_data.byte0 = 0x03;  //sle_button_macro_matrix.byte1;
		g_mouse_rf_macro_data.byte1 = mouse_macro_act_table1[g_byt_macro_step].act0 & 0xF0;
		g_mouse_rf_macro_data.byte2 = mouse_macro_act_table1[g_byt_macro_step].act3;
		g_mouse_rf_macro_data.byte3 = 0;
		
		interval = ((mouse_macro_act_table1[g_byt_macro_step].act0 & 0x0F) * 0x010000) + ((mouse_macro_act_table1[g_byt_macro_step].act1) * 0x100)
			+ (mouse_macro_act_table1[g_byt_macro_step].act2);
		
		matrix_2p4g_non_mouse_data_flag = MOUSE_SEND_MACRO_DATA;
		g_button_multi_function_process_in_use = 1;
	}
	else if(device_mode == DEVICE_MODE_USB)
	{
		byt_mouse_button_macro_data* macro_data;		
		macro_data = &mouse_macro_act_table1[g_byt_macro_step];
		
		interval = ((mouse_macro_act_table1[g_byt_macro_step].act0 & 0x0F) * 0x010000) + ((mouse_macro_act_table1[g_byt_macro_step].act1) * 0x100)
			+ (mouse_macro_act_table1[g_byt_macro_step].act2);
		
		byt_mouse_wired_macro_sned_key(macro_data);
	}
	
	if(act_length > 1)		//macro step more than 1, setup schedule
	{
		g_button_multi_function_process_in_use = 1;
		if(mouse_macro_task_id == 0xff){
			mouse_macro_task_id = scheduler_register(mouse_macro_task, interval/2);
			//DEBUG("Create %d %d\r\n", mouse_macro_task_id, interval);
			if(mouse_macro_task_id == 0xff){
				DEBUG("macro Scheduler fail\r\n");
			}
		}else{
			scheduler_enable(mouse_macro_task_id, interval/2);
			//DEBUG("scheduler start %d %d\r\n", mouse_macro_task_id, interval);
		}
	}
}

static void byt_mouse_send_macro_pre_process(uint8_t* macro_table)
{
	uint16_t addr_cnt;
    uint16_t addr_offset;
    uint16_t addr_lenth;
    uint16_t addr_name;
	
	//DEBUG("4 %d %d\r\n", macro_table[3] + 1, byt_get_macro_records_number());
	if((macro_table[3] + 1) <= byt_get_macro_records_number())		//macro ID data format start from 0
	{
		addr_cnt = (macro_table[3]) * 4;								//point to macro head, ID start from 0
		addr_offset = dummy_macro_data[addr_cnt++];
		addr_offset += dummy_macro_data[addr_cnt++] * 0x100;    //get offset
		addr_lenth = dummy_macro_data[addr_cnt++];
		addr_lenth += dummy_macro_data[addr_cnt++] * 0x100;     //get macro length
		addr_name = dummy_macro_data[addr_offset] + 1;			//get macro name length, name length exclude self byte
		//DEBUG("data:%d %d %d %d\r\n", addr_cnt, addr_offset, addr_lenth, addr_name);
		mouse_macro_act_table1 = (byt_mouse_button_macro_data*) &dummy_macro_data[addr_offset+addr_name]; //[addr_offset+addr_name];
		byt_mouse_send_macro_process((addr_lenth-addr_name)/4); //(addr_lenth-addr_name)/4);
	}else{
		DEBUG("macro ID index error\r\n");
	}
}

void byt_mouse_send_macro(uint8_t* table, uint8_t pressed)
{
	if(pressed)
	{
		//DEBUG("3 ");
		if(table[1] == MOUSE_MACRO_CYCLES)		//play cycle mode
		{
			g_byt_macro_play_mode = MOUSE_MACRO_CYCLES;
			if(table[2] >= 1)	//play 1 cycle or more
			{
				g_byt_macro_play_times = table[2];
				byt_mouse_send_macro_pre_process(table);
			}
		}
		else if(table[1] == MOUSE_MACRO_TO_ANY_PRESS)
		{
			g_byt_macro_play_mode = MOUSE_MACRO_TO_ANY_PRESS;
			g_byt_macro_play_any_pressed = 0;
			byt_mouse_send_macro_pre_process(table);
		}
		else if(table[1] == MOUSE_MACRO_TO_RELEASE)
		{
			g_byt_macro_play_mode = MOUSE_MACRO_TO_RELEASE;
			g_byt_macro_play_button_released = 0;
			byt_mouse_send_macro_pre_process(table);
		}
	}
	else
	{
		g_byt_macro_play_button_released = 1;
	}
}

bool byt_mouse_data_macro_update(uint8_t* macro_data)
{
	memcpy(dummy_macro_data, macro_data, 62);
	g_mouse_macro_changed = true;
	
	return true;
}
