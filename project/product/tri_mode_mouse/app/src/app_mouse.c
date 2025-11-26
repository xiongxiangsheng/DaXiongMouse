/*!
 * \file      app_mouse_event.c
 *
 * \brief     Target event of mouse application implementation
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
#include "app_mouse.h"
#include "xc_drv_spi.h"
#include "xc6xxx_rf_2_4g.h"
#include "rf_config.h"
#include "app_task.h"
// #include "rwip.h"

/*------------------------------------------------------------------------------------
                                Global Variables
 -------------------------------------------------------------------------------------*/
Mouse_Data_t app_mouse_data = { 0 };

static Mouse_Btn_u bp_mouse_btn = { 0 };	//button last value record xxs expl

volatile uint32_t sleep_cnt = 0;

volatile uint8_t timer_flag = false;
uint8_t sleep_flag = 0;
lwrb_t mouse_sensor_data;
volatile uint8_t mouse_sensor_buff[256+1];

#define MAX_GPIO_NUM 32

void (* gpio_intr_cb[MAX_GPIO_NUM]) (uint8_t io) = { NULL };
/*------------------------------------------------------------------------------------
                                    Func Prototype
 -------------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------------
                                    Functions
 -------------------------------------------------------------------------------------*/


/**
 * @brief       Mouse get pointer datas
 * @param       uint8_t *pbuf
 * @retval      void
 */
void GetPointerData(uint8_t *pbuf)
{
    static int32_t move_cnt = 0;
    static uint8_t step_x_y = 0;
    static int8_t x = 0, y = 0;
    static uint16_t cnt = 0;
    const uint8_t cursor_step = 2;
    const uint8_t cursor_width = 200;

    move_cnt++;
    if (move_cnt > cursor_width) {
        step_x_y++;
        step_x_y = step_x_y % 4;
        move_cnt = 0;
    }
    switch (step_x_y) {
    case 0: {
        y = 0;
        x = cursor_step;

    } break;

    case 1: {
        x = 0;
        y = cursor_step;

    } break;

    case 2: {

        y = 0;
        x = (int8_t)(-cursor_step);

    } break;

    case 3: {
        x = 0;
        y = (int8_t)(-cursor_step);

    } break;
    }
    cnt++;
    pbuf[0] = 0; // 1;
    if (cnt > 1000) {
        pbuf[0] = 16; // 17;
        cnt     = 0;
    }

    pbuf[1] = x;
    pbuf[2] = y;
    pbuf[3] = 0;
}

void app_mouse_init(void)
{
    uint32_t us = APP_MOUSE_EVENT_TIME;
    Timer_InitCfg_t timer_cfg;

    timer_cfg.timer_src_clk = TIMER_CLK_SRC_32K;
    timer_cfg.timer_div_clk = TIMER_DIV_CLK_32000Hz;
    timer_cfg.timer_mode = TIMER_MODE_CYCLE;

    mouse_button_init( );
    mouse_sensor_init(SENSOR_1500_CPI);

    xc_timer_init(TIMER1_IDX, &timer_cfg);
    xc_timer_set_value(TIMER1_IDX, us);
	
	xc_timer_init(TIMER3_IDX, &timer_cfg);
    xc_timer_set_value(TIMER3_IDX, us);

    lwrb_init(&mouse_sensor_data, (void*)mouse_sensor_buff, sizeof(mouse_sensor_buff));
} 

uint8_t app_mouse_data_event(Mouse_Data_t *m_data)
{
    uint8_t ret=0;
	//xxs will add driver data chack
	//if got, return 1;
	//else continuous
	//mouse data check
    //mouse_oprt_button_check(&m_data->button);		//xxs rem
	byt_mouse_oprt_button_check(&m_data->button);	//xxs add
    ret=mouse_wheel_check(&m_data->wheel);
    ret|=mouse_sensor_motion_check(&m_data->sensor);
    return ret||m_data->button.value;
}

//*m_data mouse original data buffer, here arrnage it than store to *packet (rf data format)
uint8_t app_mouse_trigger_event(Mouse_Data_t *m_data, uint8_t *packet)
{
    uint8_t trigger = false;

    if(m_data->button.value != bp_mouse_btn.value) {
        packet[0] = m_data->button.value;
        trigger = true;
        bp_mouse_btn = m_data->button;
    } else if(m_data->button.value != 0) {
        packet[0] = m_data->button.value;
        bp_mouse_btn = m_data->button;
    }

    if(m_data->wheel.trigger != 0) {
        packet[3] = m_data->wheel.value;
        trigger = true;
        m_data->wheel.trigger = 0;
    } else {
        packet[3] = 0;
    }

    if((m_data->sensor.motion_sta & 0x80) == 0x80 && 
        m_data->sensor.motion_sta != 0xff) {
        packet[1] = (uint8_t)m_data->sensor.delta_x_val;
        packet[2] = (uint8_t)m_data->sensor.delta_y_val;
        trigger = true;
        m_data->sensor.motion_sta = 0xff;
    } else {
        packet[1] = 0;
        packet[2] = 0;
    }
    return trigger;
}
#ifdef ENABLE_DEBUG_IO
extern void debug_io_level_set(uint8_t pin, GPIO_PinState val);
#endif

void app_mouse_data_callback_event(void)
{
#if MOUSE_SIMULATING_DATA
    uint8_t buff[MOUSE_DATA_SIZE] = {0};
    GetPointerData(buff);
    lwrb_write(&mouse_sensor_data, buff, MOUSE_DATA_SIZE);
#else
    uint8_t buff[MOUSE_DATA_SIZE]={0};
    extern lwrb_t mouse_sensor_data;
	extern uint8_t matrix_keyboard_data[];			//xxs add <
	extern uint8_t mouse_media_data[];
	extern low_latency_cmd_data_t g_mouse_rf_macro_data;
	extern uint8_t matrix_2p4g_non_mouse_data_flag;	//xxs add >
    #if defined(ENABLE_DEBUG_IO)
    debug_io_level_set(GPIO_8, GPIO_PIN_SET);
    #endif
	if(matrix_2p4g_non_mouse_data_flag == MOUSE_SEND_KEYBOARD_DATA){	//xxs add<
		matrix_2p4g_non_mouse_data_flag = 0;
		buff[0] = MOUSE_KEYBOARD_ID;			//keyboard data id
		buff[1] = matrix_keyboard_data[0];		//modify
		buff[2] = matrix_keyboard_data[1];		//key1
		buff[3] = matrix_keyboard_data[2];		//key2
		lwrb_write(&mouse_sensor_data, buff, MOUSE_DATA_SIZE);
	}else if(matrix_2p4g_non_mouse_data_flag == MOUSE_SEND_CONSUMER_DATA){
		matrix_2p4g_non_mouse_data_flag = 0;
		buff[0] = MOUSE_CONSUMER_ID;		//consumer data id
		buff[1] = mouse_media_data[0];		//0
		buff[2] = mouse_media_data[1];		//media High
		buff[3] = mouse_media_data[2];		//media low
		lwrb_write(&mouse_sensor_data, buff, MOUSE_DATA_SIZE);
	}else if(matrix_2p4g_non_mouse_data_flag == MOUSE_SEND_MACRO_DATA){
		matrix_2p4g_non_mouse_data_flag = 0;
		buff[0] = MOUSE_MACRO_DATA_ID;		//macro data id
		buff[1] = g_mouse_rf_macro_data.byte0;		//macro key id
		buff[2] = g_mouse_rf_macro_data.byte1;		//modify key
		buff[3] = g_mouse_rf_macro_data.byte2;		//HID key
		lwrb_write(&mouse_sensor_data, buff, MOUSE_DATA_SIZE);
	}else{											//xxs add >
		app_mouse_data_event(&app_mouse_data);	
		if(app_mouse_trigger_event(&app_mouse_data, buff))
		{
			lwrb_write(&mouse_sensor_data, buff, MOUSE_DATA_SIZE);
		}
	}												//xxs add
    #if defined(ENABLE_DEBUG_IO)
    debug_io_level_set(GPIO_8, GPIO_PIN_RESET);
    #endif
#endif
}

void app_mouse_mode_set(uint8_t *dev_mode)
{
    uint8_t err = nvds_del(NVDS_TAG_MOUSE_MODE);
    LOGI("err1 =%d \r\n", err);
    if (nvds_put(NVDS_TAG_MOUSE_MODE, NVDS_LEN_MOUSE_MODE,
                 (uint8_t *)dev_mode) != NVDS_OK)
    {
        // An error has occurred during access to the NVDS
        //ASSERT_ERR(0);
         LOGI("put mode fail\r\n");
    }
}

void app_mouse_mode_get(uint8_t *dev_mode)
{
    uDevice_Mode mode;
    uint8_t length=1;

    if (nvds_get(NVDS_TAG_MOUSE_MODE, &length, (uint8_t *)&mode) != NVDS_OK)
    {
       mode = DEVICE_MODE_RF24;
    }
    DEBUG("Read Mouse Mode: %d\r\n", mode);

    if(mode >= DEVICE_MODE_ALL) {
       mode = DEVICE_MODE_RF24;
    }

    if(xc_gpio_read_pin(MOUSE_USB_DETECT_PIN)){
        DEBUG("USB Detect Level: %d\r\n", xc_gpio_read_pin(MOUSE_USB_DETECT_PIN));
        mode = DEVICE_MODE_USB;
    }

    *dev_mode = mode;
}

