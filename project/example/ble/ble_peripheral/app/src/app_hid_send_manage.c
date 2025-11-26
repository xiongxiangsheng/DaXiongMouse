/*!
 * \file      app_hid_send_manage.c
 *
 * \brief     Target hid send manage implementation
 *
 * \copyright Revised BSD License, see section \ref LICENSE.
 *
 * \code
 *
 *            _  __ _       ________    _     
 *           | |/ /(_)___  / ____/ /_  (_)___ 
 *           |   // / __ \/ /   / __ \/ / __ \
 *          /   |/ / / / / /___/ / / / / /_/ /
 *         /_/|_/_/_/ /_/\____/_/ /_/_/ .___/ 
 *                                   /_/      
 *           (C) 2022-2025 XinChip
 *
 * \endcode
 *
 * \author     ( XinChip ) Alex-J
 *
 * \author     ( XinChip )
 */

/*-----------------------------------------------------------------------------------
	                               INCLUDE HEADE FILES
 ------------------------------------------------------------------------------------*/
#include "stdint.h"
#include "string.h"
#include "app_hid_send_manage.h"
#include "app_sys_config.h"

/*------------------------------------------------------------------------------------
	                                    Macros
 -------------------------------------------------------------------------------------*/
#define HID_SEND_BUFF_MAX		40


#define HID_SEND_ADD_MAX(msg)			(msg >= HID_SEND_BUFF_MAX) ? (HID_SEND_BUFF_MAX) : (msg+1)
#define HID_SEND_REDUCE_MIN(msg)		(msg) ? (msg - 1) : 0
#define HID_SEND_LOOP_MAX_MIN(msg)		(msg >= HID_SEND_BUFF_MAX) ? (0) : (msg)




hid_send_buff_t hid_send[HID_SEND_BUFF_MAX];
/*------------------------------------------------------------------------------------
	                                 Global Variables
 -------------------------------------------------------------------------------------*/
volatile uint16_t hid_send_in_count = 0;
volatile uint16_t hid_send_out_index = 0;

extern uint8_t report_notify[MAX_HID_REPORT];
extern uint8_t keyboard_ble_send_flag;
extern uint8_t rf_switch_mode;


/*------------------------------------------------------------------------------------
	                                  Func Prototype
 -------------------------------------------------------------------------------------*/
 
/*------------------------------------------------------------------------------------
	                                    Functions
 -------------------------------------------------------------------------------------*/


/**
 * @brief Send HID Report: Input
 */
void hids_device_send_input_report(uint8_t att_idx, uint8_t *data, uint8_t len)
{  
#if KEYBOARD_MODE_2_4G_EN	
	if(MODE_2_4G == rf_switch_mode)
	{
	   memset((void*)g_2_4.system.keyboard, 0, sizeof(g_2_4.system.keyboard));
		for(int i=0;i<8;i++)
		    g_2_4.system.keyboard[i] = data[i];
		
		g_2_4.key_touch_send_flg = 1;
//		printf("\nkey:");
//		for(int i=0;i<8;i++)
//		{
//		    printf("%02x ", g_2_4.system.keyboard[i]);
//		}
//		printf("\n");
		return;
	}	
#endif
	
	app_hid_send_add_cache_region(data, len,  att_idx);
	
    keyboard_ble_send_flag = 1;
		
		ke_timer_clear(keyboard_run_to_idle_timer_id, TASK_APP);
		ke_timer_set(keyboard_run_to_idle_timer_id, TASK_APP, 1000*10);//10S inter idle status
}


/**
 * @brief Send HID Touch Report
 */////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void hids_device_send_touch_report(uint8_t att_idx, uint8_t *data, uint8_t len)
{
#if KEYBOARD_MODE_2_4G_EN
	if(MODE_2_4G == rf_switch_mode)
	{
	   memset((void*)g_2_4.system.mouse, 0, sizeof(g_2_4.system.mouse));
		for(int i=0;i<5;i++)
		    g_2_4.system.mouse[i] = data[i];
		
		g_2_4.key_touch_send_flg = 1;
		return;
	}	
#endif	
	
	app_hid_send_add_cache_region(data, len,  att_idx);

}


/**
 * @brief Send HID Report: Consumer
 */
void hids_device_send_consumer_report(uint8_t att_idx, uint8_t *data, uint8_t len)
{
#if KEYBOARD_MODE_2_4G_EN
	if(MODE_2_4G == rf_switch_mode)
	{
		for(int i=0;i<2;i++)
		    g_2_4.system.media[i] = data[i];
		
		g_2_4.key_touch_send_flg = 1;
		return;
	}
#endif	
	
	app_hid_send_add_cache_region(data, len,  att_idx);
	
    keyboard_ble_send_flag = 1;
//    printf("consumer Handle: %d\r\n",instance->hid_consumer_input_value_handle);
	  ke_timer_clear(keyboard_run_to_idle_timer_id, TASK_APP);
		ke_timer_set(keyboard_run_to_idle_timer_id, TASK_APP, 1000*10);//10S inter idle status
}
 
 
 
 
 
 
 
 
/**
 * @brief       app_hid_send_add_cache_region
 * @details     add msg cache region
 * @param       void 
 * @retval      void 	
 */
void app_hid_send_add_cache_region(uint8_t *data, uint8_t len, uint8_t att_idx)
{
	struct app_env_tag *app_env = get_app_env();
	
	if (hid_send_in_count >= HID_SEND_BUFF_MAX || !app_env->hid_succeed_connect)
	{
//		printf("hid send fail : in_count %d\n",hid_send_in_count);
		return;
	}
		
	for(uint8_t i = 0; i < HID_SEND_BUFF_MAX ; i++)
	{
		if (hid_send[i].sta == 0)
		{
			hid_send[i].sta 				= 1;
			hid_send[i].hid_send_handle 	= att_idx;
			hid_send[i].hid_data_len 		= len;
			memcpy(hid_send[i].hid_data_buff,data,len);
			hid_send_in_count++;
			break;
		}
	}
}

/**
 * @brief       app_scan_send_hid_cache_region
 * @details     send hid cache region
 * @param       void 
 * @retval      void 	
 */
void app_scan_send_hid_cache_region(void)
{
	struct app_env_tag *app_env = get_app_env();
	
	if (!hid_send_in_count)
	{
		hid_send_out_index = 0;
		return;
	}
    
    if(app_env->slave_connected &&  app_env->hid_notify_cmp)
	{
		for(uint8_t i = 0; i < HID_SEND_BUFF_MAX ; i++)
		{
			if (hid_send[hid_send_out_index].sta)
			{
				slave_send_hid_data(hid_send[hid_send_out_index].hid_data_buff, hid_send[hid_send_out_index].hid_data_len,  hid_send[hid_send_out_index].hid_send_handle);
				app_env->hid_notify_cmp = false;
				hid_send[hid_send_out_index].sta = 0;
				hid_send_out_index = HID_SEND_ADD_MAX(hid_send_out_index);
				hid_send_out_index = HID_SEND_LOOP_MAX_MIN(hid_send_out_index);
				hid_send_in_count = HID_SEND_REDUCE_MIN(hid_send_in_count);
				break;
			}
			hid_send_out_index = HID_SEND_ADD_MAX(hid_send_out_index);
			hid_send_out_index = HID_SEND_LOOP_MAX_MIN(hid_send_out_index);
		}
	}
	else
	{
		if (!app_env->slave_connected && hid_send_in_count)
		{
			app_hid_send_cache_region_clr();
		}
	}
}

/**
 * @brief       app_hid_send_cache_region_clr
 * @details     clear hid send cache region
 * @param       void 
 * @retval      void 	
 */
void app_hid_send_cache_region_clr(void)
{
	memset(hid_send,0x00,sizeof(hid_send));
	hid_send_in_count = 0;
	hid_send_out_index = 0;
}
