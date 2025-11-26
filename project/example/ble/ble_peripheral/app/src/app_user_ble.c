/**
 ****************************************************************************************
 *
 * @file arch_main.c
 *
 * @brief Main loop of the application.
 *
 * Copyright (C) RivieraWaves 2009-2015
 *
 *
 ****************************************************************************************
 */


/*
 * INCLUDES
 ****************************************************************************************
 */
 
#include "rwip_config.h" // RW SW configuration
#include "xc_drv_pwr.h"
#if (USE_ROM_FLASH)
//#include "xc6xxx_fmc_spi.h"
#endif // (USE_ROM_FLASH)
#include "app_task.h"
#include "rom_port.h"

#if (BLE_TEST_MODE_SUPPORT)
#include "uart.h"      // UART initialization
#endif // (BLE_TEST_MODE_SUPPORT)

#if (BLE_EMB_PRESENT || BT_EMB_PRESENT)
#include "rf.h"        // RF initialization
#endif // BLE_EMB_PRESENT || BT_EMB_PRESENT

#if (PLF_NVDS)
#include "nvds.h"         // NVDS definitions
#endif // PLF_NVDS

//#include "ota_m4.h"
#include "app_sys_config.h"
#include "app_user_ble.h"
#include "app_battery_det.h"



/*
 * GLOBAL VARIABLE DEFINITIONS
 ****************************************************************************************
 */

/*
 * MAIN FUNCTION
 ****************************************************************************************
 */

/**
 ****************************************************************************************
 * @brief RW main function.
 *
 * This function is called right after the booting process has completed.
 *
 * @return status   exit status
 ****************************************************************************************
 */






extern void sleep_schedule();
extern void rom_lld_disable_latency(uint8_t conidx);
extern void rom_lld_enable_latency(uint8_t conidx);






extern uint8_t power_on_LED;
extern uint8_t rf_switch_mode;
extern uint8_t keyboard_key_flag;
//keyboard mode
extern uint8_t keyboard_mode;
extern uint8_t keyboard_ble_send_flag;
extern char g_conn_stat;
extern volatile uint8_t ChannelSwitchIndex;
extern uint8_t bd_mac_addr[6];
extern uint8_t Lowpower_Update_State;
extern uint8_t lowpower_update_count;

uint8_t sleep_wakup_flag = 0;
uint8_t latency_monit = 0;

extern uint8_t ota_flag;



///////////////////////////////////
bool deep_sleep_timer_start_flag=0;
bool con_param_updata_flag=0;
//uint8_t last_keyboard_ble_send_flag=0;
bool disable_sleep_flag=0;
uint8_t key_press_status=0;
bool key_release_timer_start_flag=0;
extern uint8_t calculate_bat_level;


//////////////////////////////////







extern void bluetooth_init(void);





static int app_keyboard_run_to_idle_handler(ke_msg_id_t const msgid,
                                     void const *param,
                                     ke_task_id_t const dest_id,
                                     ke_task_id_t const src_id)
{
    keyboard_mode = KEYBOARD_IDEL;
	  con_param_updata_flag=0;
	
    return (KE_MSG_CONSUMED);
}

static int app_keyboard_deepsleep_handler(ke_msg_id_t const msgid,
                                     void const *param,
                                     ke_task_id_t const dest_id,
                                     ke_task_id_t const src_id)
{
	  printf("DEEP_SLEEP\n");
	  deep_sleep_timer_start_flag=0;
		deepsleep_gpio_wkup();

    return (KE_MSG_CONSUMED);
}

static int app_keyboard_key_release_handler(ke_msg_id_t const msgid,
                                     void const *param,
                                     ke_task_id_t const dest_id,
                                     ke_task_id_t const src_id)
{
    disable_sleep_flag=0;
	  
	  ke_timer_clear(keyboard_key_release_timer_id, TASK_APP);
    return (KE_MSG_CONSUMED);
}

static int app_keyboard_batt_check_handler(ke_msg_id_t const msgid,
                                     void const *param,
                                     ke_task_id_t const dest_id,
                                     ke_task_id_t const src_id)
{
	  static uint8_t update_bat_count=0;
	  
    calculate_bat_level=app_battery_level_get();
	  
		if(bat_level != calculate_bat_level)
		{
			if(++update_bat_count >= 3)//连续3次电量等级和之前的等级不一致更新电量,需要更新电量
			{
				bat_level = calculate_bat_level;
				update_bat_count = 0;
				app_ble_update_bat_level();
			}
		}
		else
		{
			update_bat_count = 0;
		}
		 
	  ke_timer_clear(keyboard_batt_check_timer_id, TASK_APP);
	  ke_timer_set(keyboard_batt_check_timer_id, TASK_APP, 1000*40);//40S check batt value
    return (KE_MSG_CONSUMED);
}

const struct ke_msg_handler keyboard_msg_handler_list[] =
{
    {keyboard_run_to_idle_timer_id,        (ke_msg_func_t)app_keyboard_run_to_idle_handler},
		{keyboard_key_release_timer_id,            (ke_msg_func_t)app_keyboard_key_release_handler},
		{keyboard_batt_check_timer_id,            (ke_msg_func_t)app_keyboard_batt_check_handler},
    {keyboard_deepsleep_timer_id,            (ke_msg_func_t)app_keyboard_deepsleep_handler},
};

const struct app_subtask_handlers app_keyboard_handlers = APP_HANDLERS(keyboard);


void all_key_up(void)
{
    uint8_t key_value [8] = {0};

    memset(key_value,0,sizeof(key_value));
    if(g_conn_stat)
    {
        //hids_device_send_input_report(KEYBOARD_INPUT_REPORT_VAL, key_value, sizeof(key_value));
		    slave_send_hid_data(key_value, sizeof(key_value), KEYBOARD_INPUT_REPORT_VAL);
    }

}



__RAM_CODE void ble_key_process(void)
{
//	  if(key_scan_flag)
		{
//			key_scan_flag=0;
		
			key_press_status=matrix_scan_key(&matrix);
			matrix_scan_again(&matrix);
			matrix_key_handle(&matrix);
			build_keycode(&matrix);
			send_keycode(&matrix);
		}

}


void deep_sleep_check_process(void)
{
	struct app_env_tag * app_env;
	app_env = get_app_env();
		
	if(app_env->hid_succeed_connect)
	{
//		if(last_keyboard_ble_send_flag!=keyboard_ble_send_flag)
//		{
//			con_param_updata_flag=0;
//		}dddd
//		
//		last_keyboard_ble_send_flag=keyboard_ble_send_flag;
		
		if(keyboard_ble_send_flag)
		{
			keyboard_ble_send_flag = 0;
			
			if(keyboard_mode == KEYBOARD_IDEL)
			{
				keyboard_mode = KEYBOARD_RUN;
				con_param_updata_flag=0;
			}
			else if(keyboard_mode == KEYBOARD_RUN)
			{
				
			}
			
			if(con_param_updata_flag==0)
			{
				con_param_updata_flag=1;
				printf("run latency disable\n");
//			  xc_ble_update_param(app_env->slave_conidx, 20, 20,0, KEYBD_TIMEOUT);
				rom_lld_disable_latency(0);
			}
			
			deep_sleep_timer_start_flag=0;
			ke_timer_clear(keyboard_deepsleep_timer_id, TASK_APP);
		}
		else
		{
			if(keyboard_mode == KEYBOARD_IDEL)
			{
				
			}
			else if(keyboard_mode == KEYBOARD_RUN)
			{
//				keyboard_mode = KEYBOARD_IDEL;
			}
			
			if(con_param_updata_flag==0)
			{
				con_param_updata_flag=1;
				printf("idle latency enable\n");
//			  xc_ble_update_param(app_env->slave_conidx, 20, 20,KEYBD_LAT_CNT, KEYBD_TIMEOUT);
				rom_lld_enable_latency(0);
			}
			
			if((deep_sleep_timer_start_flag==0)&&(keyboard_mode == KEYBOARD_IDEL))
			{
				deep_sleep_timer_start_flag=1;
//				DEBUG("IDLE DEEP_SLEEP TIMER START\n");
				ke_timer_clear(keyboard_deepsleep_timer_id, TASK_APP);
				ke_timer_set(keyboard_deepsleep_timer_id, TASK_APP, 1000*WORK_TIME);//600S inter deep sleep
			}
		}
  }
	else
	{
		//disconnect
		if(keyboard_mode == KEYBOARD_ADV)
		{	
			if(deep_sleep_timer_start_flag==0)
			{
				deep_sleep_timer_start_flag=1;
//				DEBUG("ADV DEEP_SLEEP TIMER START\n");
				ke_timer_clear(keyboard_deepsleep_timer_id, TASK_APP);
				ke_timer_set(keyboard_deepsleep_timer_id, TASK_APP, 1000*ADV_TIME);//20S inter deep sleep
			}
		}
	}
}


void user_ble_task(void)
{
	DEBUG("%s\n",__func__);

	board_init();
	bluetooth_init();

	NVIC_SetPriority(SysTick_IRQn, 2);
	NVIC_SetPriority(TIMER0_IRQn, 1);	
	NVIC_SetPriority(TIMER2_IRQn, 3);	
	NVIC_SetPriority(GPIO_IRQn, 3);
	NVIC_SetPriority(BLE_IRQn, 0);
	
#if (SLEEP_ENABLE)
    //lvr bor_intr
    cprao_aon_bor_ctr_reg0__bor_ctrl__setf(0x0);
    cprao_aon_bor_ctr_reg0__bor_rstn_mask__setf(1);
    cprao_aon_bor_ctr_reg0__bor_intr_mask__setf(0);
    NVIC_EnableIRQ(MPU_IRQn);
#endif // (SLEEP_ENABLE)
#if ((ADV_EVENT_NOT_RUN_XIP ==1) || (CONN_EVENT_NOT_RUN_XIP == 0) || (CONN_EVENT_NOT_RUN_XIP == 1))
    NVIC_SetPriority(PendSV_IRQn, 0xff);
    NVIC_EnableIRQ(PendSV_IRQn);
#endif // ((ADV_EVENT_NOT_RUN_XIP ==1) || (CONN_EVENT_NOT_RUN_XIP == 0) || (CONN_EVENT_NOT_RUN_XIP == 1))
#if (CONFIG_BT_WAKEUP_VIA_GPIO)
	uint32_t value = ((*(volatile uint32_t *)(0x53022044)));
	value |= 1<<12;
	((*(volatile uint32_t *)(0x53022044))) = value;
#endif

#if (SLEEP_ENABLE)
   sleep_init();
#endif // (SLEEP_ENABLE)
#if (BLE_APP_PRESENT)

    NVIC_DisableIRQ(GPIO_IRQn);

    while(1)
    {
			// schedule all pending events
			rwip_schedule();
			xc_ota_schedule();
			
			if (!ota_flag)
			{
				ble_key_process();
				deep_sleep_check_process();
				rwip_schedule();
			  app_scan_send_hid_cache_region();
				rwip_schedule();
//        test_switch_2_4g_ble();
//        xc_wdt_refresh();
				
#if (SLEEP_ENABLE)
				
				  if(key_press_status)
					{
						disable_sleep_flag=1;
						key_release_timer_start_flag=0;
						ke_timer_clear(keyboard_key_release_timer_id, TASK_APP);
					}
					else
					{
						if(key_release_timer_start_flag==0)
						{
							key_release_timer_start_flag=1;
							ke_timer_set(keyboard_key_release_timer_id, TASK_APP, 1000*5);
						}
					}
				
				  //if(disable_sleep_flag==0)
					{
						sleep_schedule();
					}
#endif // (SLEEP_ENABLE)
			}
    }
#endif // (BLE_APP_PRESENT)
}


