/*!
 * \file      mouse_button.c
 *
 * \brief     Target button of mouse driver implementation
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
#include "mouse_button.h"
#include "xc_drv_wdt.h"
#include "app_mouse.h"
// #include "rwip.h"

/*------------------------------------------------------------------------------------
                                Local Variables
 -------------------------------------------------------------------------------------*/
// static uint8_t old_wheel_sta;
// static uint8_t last_wheel_sta;
// static uint8_t cur_wheel_sta;

/*------------------------------------------------------------------------------------
                                Global Variables
 -------------------------------------------------------------------------------------*/
// __RAM_EM Button_t m_usb_detect;
// __RAM_EM Button_t m_usb_mode_switch;
Button m_usb_detect;
Button m_mode_switch;
Button m_dpi_btn;			//default DPI+

/* In order to performance moude button matrix, we have to let all button detect work
 * in the same process way */
Button m_key1_btn;			//default Left		//xxs add <
Button m_key2_btn;			//default Right
Button m_key3_btn;			//default Middle
#if (MOUSE_KEY_NUM >= 5)
Button m_key4_btn;			//defaulr Forward
Button m_key5_btn;			//default Backward
#endif
#if (MOUSE_KEY_NUM > 5)
Button m_key6_btn;			//Default snipe
Button m_key7_btn;			//Default DPI-
#endif											//xxs add >

//Function button
#define USB_DETECT_BUTTON_ID		1
#define MODE_SWITCH_BUTTON_ID		2
#define DPI_BUTTON_ID				3
#define RATE_BUTTON_ID				9	//Report rate
#define SNIPE_BUTTON_ID				10	//snipe

//HID button
#define KET1_BUTTON_ID				4	//xxs add <
#define KET2_BUTTON_ID				5
#define KET3_BUTTON_ID				6
#define KET4_BUTTON_ID				7
#define KET5_BUTTON_ID				8   //xxs add >


uint8_t btn_scan_timer_flag = false;


Mouse_Btn_u mouse_oprt_btn = {.value = 0};
Mouse_Btn_u tmp_mouse_oprt_btn = {.value = 0};

volatile uint8_t device_mode; //DEVICE_MODE_USB;//DEVICE_MODE_RF24;
static volatile Mouse_Btn_u mouse_keys = {.value = 0};

mode_change_source_t mode_change_event = NONE_SOURCE;

static uint8_t current_dpi;

/*------------------------------------------------------------------------------------
                                Func Prototype
 -------------------------------------------------------------------------------------*/
void usb_mode_switch_callback(Button* btn);


///////////////////////////////////////////////////////////////////////////////
uint8_t byt_mouse_get_current_dpi(void)
{
	return current_dpi;
}

void byt_mouse_set_current_dpi(uint8_t dpi)
{
	current_dpi = dpi;
}

void byt_mouse_button_set_keys(Mouse_Btn_u btn)
{
	mouse_keys = btn;
}

Mouse_Btn_u byt_mouse_button_get_keys(void)
{
	return mouse_keys;
}

void mouse_gpio_wakeup_config(void)
{
    GPIO_InitCfg_t GPIO_InitCfg = {0};

    GPIO_InitCfg.Mux = GPIO_Mux0;
    GPIO_InitCfg.FunSel = GPIO_Dx;
    GPIO_InitCfg.Pull = GPIO_PULLUP;
    GPIO_InitCfg.Dir = GPIO_DIR_INPUT;
    GPIO_InitCfg.Int = FAIL_EDGE_INT;

    GPIO_InitCfg.Pin = MOUSE_L_BTN_PIN;
    xc_gpio_init(&GPIO_InitCfg);

    GPIO_InitCfg.Pin = MOUSE_R_BTN_PIN;
    xc_gpio_init(&GPIO_InitCfg);

    GPIO_InitCfg.Pin = MOUSE_M_BTN_PIN;
    xc_gpio_init(&GPIO_InitCfg);

#if (MOUSE_KEY_NUM >= 5)
    GPIO_InitCfg.Pin = MOUSE_X_BTN1_PIN;
    xc_gpio_init(&GPIO_InitCfg);

    GPIO_InitCfg.Pin = MOUSE_X_BTN2_PIN;
    xc_gpio_init(&GPIO_InitCfg);
#endif /* MOUSE_KEY_NUM >= 5 */

#if (MOUSE_KEY_NUM > 5)
    GPIO_InitCfg.Pin = MOUSE_X_BTN3_PIN;
    xc_gpio_init(&GPIO_InitCfg);

    // GPIO_InitCfg.Pin = MOUSE_X_BTN4_PIN;
    // xc_gpio_init(&GPIO_InitCfg);
#endif /* MOUSE_KEY_NUM > 5 */

    GPIO_InitCfg.Pin = MOUSE_MODE_PIN;
    xc_gpio_init(&GPIO_InitCfg);

    GPIO_InitCfg.Pin = MOUSE_MOTION_PIN;
    xc_gpio_init(&GPIO_InitCfg);

#if 0
    GPIO_InitCfg.Pull = GPIO_PULLDOWN;
    GPIO_InitCfg.Int = RIS_EDGE_INT;
    GPIO_InitCfg.Pin = MOUSE_WHEEL_DATA_A_PIN;
    xc_gpio_init(&GPIO_InitCfg);

    GPIO_InitCfg.Pin = MOUSE_WHEEL_DATA_B_PIN;
    xc_gpio_init(&GPIO_InitCfg);
#endif

    GPIO_InitCfg.Mux = GPIO_Mux0;
    GPIO_InitCfg.FunSel = GPIO_Dx;
    GPIO_InitCfg.Pull = GPIO_PULLDOWN;
    GPIO_InitCfg.Dir = GPIO_DIR_INPUT;
    GPIO_InitCfg.Pin = MOUSE_USB_DETECT_PIN;
    xc_gpio_init(&GPIO_InitCfg);

    NVIC_EnableIRQ(GPIO_IRQn);
    NVIC_SetPriority((IRQn_Type)GPIO_IRQn, 2);
}

/*------------------------------------------------------------------------------------
                                    Functions
 -------------------------------------------------------------------------------------*/

void button_gpio_config(GPIO_INT_TypeDef type_int)
{
    GPIO_InitCfg_t GPIO_InitCfg = {0};
#ifndef ENABLE_DEBUG_IO
    GPIO_InitCfg.Mux = GPIO_Mux0;
    GPIO_InitCfg.FunSel = GPIO_Dx;
    GPIO_InitCfg.Pull = GPIO_PULLUP;
    GPIO_InitCfg.Dir = GPIO_DIR_INPUT;
    GPIO_InitCfg.Int = type_int;

    GPIO_InitCfg.Pin = MOUSE_L_BTN_PIN;
    xc_gpio_init(&GPIO_InitCfg);

    GPIO_InitCfg.Pin = MOUSE_R_BTN_PIN;
    xc_gpio_init(&GPIO_InitCfg);

    GPIO_InitCfg.Pin = MOUSE_M_BTN_PIN;
    xc_gpio_init(&GPIO_InitCfg);
#endif
#if (MOUSE_KEY_NUM >= 5)
    GPIO_InitCfg.Pin = MOUSE_X_BTN1_PIN;
    xc_gpio_init(&GPIO_InitCfg);

    GPIO_InitCfg.Pin = MOUSE_X_BTN2_PIN;
    xc_gpio_init(&GPIO_InitCfg);
#endif /* MOUSE_KEY_NUM >= 5 */

#if (MOUSE_KEY_NUM > 5)
    GPIO_InitCfg.Pin = MOUSE_X_BTN3_PIN;
    xc_gpio_init(&GPIO_InitCfg);

    // GPIO_InitCfg.Pin = MOUSE_X_BTN4_PIN;
    // xc_gpio_init(&GPIO_InitCfg);
#endif /* MOUSE_KEY_NUM > 5 */

    GPIO_InitCfg.Pin = MOUSE_MODE_PIN;
    xc_gpio_init(&GPIO_InitCfg);

    GPIO_InitCfg.Pin = MOUSE_MOTION_PIN;
    xc_gpio_init(&GPIO_InitCfg);
		GPIO_InitCfg.Pull   = GPIO_PULLUP;

#if 1
    GPIO_InitCfg.Mux = GPIO_Mux2;

    GPIO_InitCfg.Pin = MOUSE_WHEEL_DATA_A_PIN;
    xc_gpio_init(&GPIO_InitCfg);

    GPIO_InitCfg.Pin = MOUSE_WHEEL_DATA_B_PIN;
    xc_gpio_init(&GPIO_InitCfg);
#endif
#ifdef BYYING_CODE
#ifndef ENABLE_DEBUG_IO
    GPIO_InitCfg.Mux = GPIO_Mux0;
    GPIO_InitCfg.Pin = MOUSE_DPI_PIN;
    xc_gpio_init(&GPIO_InitCfg);
#endif
#endif
#ifndef BYYING_CODE
    GPIO_InitCfg.Mux = GPIO_Mux0;
    GPIO_InitCfg.FunSel = GPIO_Dx;
    GPIO_InitCfg.Pull = GPIO_PULLDOWN;
    GPIO_InitCfg.Dir = GPIO_DIR_INPUT;
    GPIO_InitCfg.Pin = MOUSE_USB_DETECT_PIN;
    xc_gpio_init(&GPIO_InitCfg);
#endif
    NVIC_EnableIRQ(GPIO_IRQn);
}
void usb_detect_gpio_init(void)
{
    GPIO_InitCfg_t GPIO_InitCfg = {0};
    GPIO_InitCfg.Mux = GPIO_Mux0;
    GPIO_InitCfg.FunSel = GPIO_Dx;
    GPIO_InitCfg.Pull = GPIO_PULLDOWN;
    GPIO_InitCfg.Dir = GPIO_DIR_INPUT;
    GPIO_InitCfg.Pin = MOUSE_USB_DETECT_PIN;
    xc_gpio_init(&GPIO_InitCfg);
}


void mouse_reboot(void)
{
    WDT_InitCfg_t wdt_cfg;
    NVIC_EnableIRQ(WDT_IRQn);

    wdt_cfg.WorkMode = WDT_WORK_MODE0;
    wdt_cfg.ReloadValue = WDT_ReloadValue_0xFFFF;
    wdt_cfg.PclkSel = WDT_WORK_32M;
    xc_wdt_init(&wdt_cfg);
    xc_wdt_start();
    while(1);
}

uint8_t read_button_gpio(uint8_t button_id)
{
    switch (button_id) {
        case USB_DETECT_BUTTON_ID:
            return xc_gpio_read_pin(MOUSE_USB_DETECT_PIN);

        case MODE_SWITCH_BUTTON_ID:
            return xc_gpio_read_pin(MOUSE_MODE_PIN);

        case DPI_BUTTON_ID:
            return xc_gpio_read_pin(MOUSE_DPI_PIN);
		
		case KET1_BUTTON_ID:							//xxs add <
			return xc_gpio_read_pin(MOUSE_L_BTN_PIN);
		
		case KET2_BUTTON_ID:
			return xc_gpio_read_pin(MOUSE_R_BTN_PIN);
		
		case KET3_BUTTON_ID:
			return xc_gpio_read_pin(MOUSE_M_BTN_PIN);
		
		case KET4_BUTTON_ID:
			return xc_gpio_read_pin(MOUSE_X_BTN1_PIN);
		
		case KET5_BUTTON_ID:
			return xc_gpio_read_pin(MOUSE_X_BTN2_PIN);	//xxs add >
		
        default:
            return 0;
    }
}

void usb_detect_connect_callback(Button *btn)
{
    if (device_mode != DEVICE_MODE_USB)
    {
        DEBUG("USB Connect\r\n");
        DEBUG("mouse_reboot\r\n");
        mouse_reboot();
    }
}

void usb_detect_disconnect_callback(Button *btn)
{
    if (device_mode == DEVICE_MODE_USB)
    {
        DEBUG("USB Disconnect\r\n");
        mouse_reboot();
    }
}

void usb_mode_switch_callback(Button* btn)
{
    DEBUG("usb_mode_switch_callback mdoe=%d\r\n", device_mode);
    if (device_mode == DEVICE_MODE_RF24)
    {
        //__disable_irq();
        device_mode = DEVICE_MODE_BLE;
        DEBUG("device_mode = DEVICE_MODE_BLE\r\n"); //*************
        app_mouse_mode_set((uint8_t*)&device_mode);
        DEBUG("reboot\r\n");
        delay_ms(2); // for can not reboot success
        mouse_reboot();
    }
    else if (device_mode == DEVICE_MODE_BLE)
    {
        //__disable_irq();
        device_mode = DEVICE_MODE_RF24;
        DEBUG("device_mode = DEVICE_MODE_RF24\r\n"); //*************
        app_mouse_mode_set((uint8_t*)&device_mode);
        DEBUG("reboot\r\n");
        delay_ms(2);
        mouse_reboot();
    }
}
#ifdef BYYING_CODE
void dpi_btn_callback(uint8_t spi_mode)
{	
    uint8_t dpi_lever = MOUSE_DPI_LEVER;
    //DEBUG("dpi_btn_callback, m=%d\r\n", spi_mode);
	if(spi_mode == MOUSE_DPI_MODE_LOOP)
	{
		dpi_lever++;
		if(dpi_lever >= DPI_NUM) {
			dpi_lever = 0;
		}
	}
	else if(spi_mode == MOUSE_DPI_MODE_ADD)
	{
		if(dpi_lever < (DPI_NUM-1)) {
			dpi_lever++;
		}
	}
	else if(spi_mode == MOUSE_DPI_MODE_MINUS)
	{
		if(dpi_lever) {
			dpi_lever--;
		}
	}
	else
	{
		return;
	}
    set_mouse_sensor_dpi(dpi_lever);
}

void byt_mouse_rate_callback(Button *btn)
{
	uint8_t report_rate;
	
	extern uint8_t sle_pack_data_sensor[];
	report_rate = sle_pack_data_sensor[9];
	
	report_rate++;
	if(report_rate > 3) report_rate = 0;
	DEBUG("rate=%d\r\n", report_rate);
	sle_pack_data_sensor[9] = report_rate;
	
	byt_mouse_led_color colour = {255, 0, 0};
	byt_set_dpi_led_flash(colour, report_rate+1, 2);
}

//Button released
void key_btn_up_callback(Button *btn)		//xxs add
{
	//DEBUG("key %d released\r\n", btn->button_id);
#if(1)
	if((btn->button_id >= 3) && (btn->button_id <= 8)){		//include dpi btn
		byt_mouse_button_matrix_process(btn->button_id, 0);
	}
#else
	switch(btn->button_id)
	{
		case KET1_BUTTON_ID:
			//left
			mouse_keys.bit.left = 0;

		break;
		
		case KET2_BUTTON_ID:
			//right
			mouse_keys.bit.right = 0;
		break;
		
		case KET3_BUTTON_ID:
			//mid
			mouse_keys.bit.middle = 0;
		break;
		
		case KET4_BUTTON_ID:
			//k4
			mouse_keys.bit.x_btn_1 = 0;
		break;
		
		case KET5_BUTTON_ID:
			//k5
			mouse_keys.bit.x_btn_2 = 0;
		break;
		
        default:
        break;
	}
#endif
}

//Button pressed
void key_btn_down_callback(Button *btn)		//xxs add
{
	//DEBUG("key %d pressed\r\n", btn->button_id);
#if(1)
	
	if((btn->button_id >= 3) && (btn->button_id <= 8)){
		byt_mouse_button_matrix_process(btn->button_id, 1);
	}
#else
	switch(btn->button_id)
	{
		case KET1_BUTTON_ID:
			//left
			mouse_keys.bit.left = 1;
		
		break;
		
		case KET2_BUTTON_ID:
			//right
			mouse_keys.bit.right = 1;
		break;
		
		case KET3_BUTTON_ID:
			//mid
			mouse_keys.bit.middle = 1;
		break;
		
		case KET4_BUTTON_ID:
			//k4
			mouse_keys.bit.x_btn_1 = 1;
		break;
		
		case KET5_BUTTON_ID:
			//k5
			mouse_keys.bit.x_btn_2 = 1;
		break;
		
        default:
        break;
	}
#endif
}

#endif
void mouse_button_init(void)
{
    button_gpio_config(NOT_INT);
    DEBUG("gpio30 %d\r\n", xc_gpio_read_pin(GPIO_30));
    button_init(&m_mode_switch, read_button_gpio, 0, MODE_SWITCH_BUTTON_ID);
    button_attach(&m_mode_switch, BTN_SINGLE_CLICK, usb_mode_switch_callback);
    button_start(&m_mode_switch);
#ifdef BYYING_CODE
#ifndef ENABLE_DEBUG_IO
	button_init(&m_key1_btn, read_button_gpio, 0, KET1_BUTTON_ID);	//xxs add <
	button_attach(&m_key1_btn, BTN_PRESS_UP, key_btn_up_callback);
	button_attach(&m_key1_btn, BTN_PRESS_DOWN, key_btn_down_callback);
	
	button_init(&m_key2_btn, read_button_gpio, 0, KET2_BUTTON_ID);
	button_attach(&m_key2_btn, BTN_PRESS_UP, key_btn_up_callback);
	button_attach(&m_key2_btn, BTN_PRESS_DOWN, key_btn_down_callback);
	
	button_init(&m_key3_btn, read_button_gpio, 0, KET3_BUTTON_ID);
	button_attach(&m_key3_btn, BTN_PRESS_UP, key_btn_up_callback);
	button_attach(&m_key3_btn, BTN_PRESS_DOWN, key_btn_down_callback);
	
	button_init(&m_key4_btn, read_button_gpio, 0, KET4_BUTTON_ID);
	button_attach(&m_key4_btn, BTN_PRESS_UP, key_btn_up_callback);
	button_attach(&m_key4_btn, BTN_PRESS_DOWN, key_btn_down_callback);
	
	button_init(&m_key5_btn, read_button_gpio, 0, KET5_BUTTON_ID);
	button_attach(&m_key5_btn, BTN_LONG_PRESS_START, byt_mouse_rate_callback);
	button_attach(&m_key5_btn, BTN_PRESS_UP, key_btn_up_callback);
	button_attach(&m_key5_btn, BTN_PRESS_DOWN, key_btn_down_callback); //xxs add >
	
    button_init(&m_dpi_btn, read_button_gpio, 0, DPI_BUTTON_ID);
    //button_attach(&m_dpi_btn, BTN_PRESS_UP, dpi_btn_callback);
	button_attach(&m_dpi_btn, BTN_PRESS_UP, key_btn_up_callback);		//xxs modified
	button_attach(&m_dpi_btn, BTN_PRESS_DOWN, key_btn_down_callback);	//xxs add
	
    button_start(&m_dpi_btn);
	button_start(&m_key1_btn);										//xxs add <
	button_start(&m_key2_btn);
	button_start(&m_key3_btn);
	button_start(&m_key4_btn);
	button_start(&m_key5_btn);										//xxs add >
#endif
#endif
}

void mouse_button_usb_detect(void)
{
    usb_detect_gpio_init();
    
    button_init(&m_usb_detect, read_button_gpio, 1, USB_DETECT_BUTTON_ID);
    button_attach(&m_usb_detect, BTN_PRESS_DOWN, usb_detect_connect_callback);
    button_attach(&m_usb_detect, BTN_PRESS_UP  , usb_detect_disconnect_callback);
    button_start(&m_usb_detect);
}

uint8_t mouse_motion_check(void)
{
    return (uint8_t)xc_gpio_read_pin(MOUSE_MOTION_PIN);
}

void mouse_oprt_button_check(Mouse_Btn_u *m_btn)
{
#if !defined(ENABLE_DEBUG_IO)
    m_btn->bit.left = !xc_gpio_read_pin(MOUSE_L_BTN_PIN);
    m_btn->bit.right = !xc_gpio_read_pin(MOUSE_R_BTN_PIN);
    m_btn->bit.middle = !xc_gpio_read_pin(MOUSE_M_BTN_PIN);
#endif
#if (MOUSE_KEY_NUM >= 5)
    m_btn->bit.x_btn_1 = !xc_gpio_read_pin(MOUSE_X_BTN1_PIN);
    m_btn->bit.x_btn_2 = !xc_gpio_read_pin(MOUSE_X_BTN2_PIN);
#endif /* MOUSE_KEY_NUM >= 5 */
#if (MOUSE_KEY_NUM > 5)
    m_btn->bit.x_btn_3 = !xc_gpio_read_pin(MOUSE_X_BTN3_PIN);
    m_btn->bit.x_btn_4 = !xc_gpio_read_pin(MOUSE_X_BTN4_PIN);
#endif /* MOUSE_KEY_NUM > 5 */
}

void byt_mouse_oprt_button_check(Mouse_Btn_u *m_btn)
{
	*m_btn = mouse_keys;
}

uint8_t mouse_wheel_check(Mouse_Wheel_t *m_wheel)
{
    // static int16_t acc_r_val=0;
    static int16_t acc_val = 0;
    // static int16_t db_r_val=0;
    // static int16_t db_val=0;

    uint8_t ret = 0;

    uint8_t qdec_int_mask = qdec_int_msk_get();
    uint8_t qdec_int = qdec_int_get();
    uint8_t qdec_int_sta = (qdec_int & qdec_int_mask);

    qdec_int_set(qdec_int);

    if (SAMPLE_END_MSK_BIT == (qdec_int_sta & SAMPLE_END_MSK_BIT))
    {
        acc_val = (int16_t)qdec_acc_get();
        // db_val  =  (int16_t)qdec_db_get( );
        // DEBUG("acc_val=0x%x, acc_r_val=0x%x\r\n", acc_val, acc_r_val);
        // DEBUG("db_val=0x%x, db_r_val=0x%x\r\n", db_val, db_r_val);
        if (acc_val != 0)
        {
            if ((acc_val > 0))
            {
                m_wheel->value = 0x01;
            }
            else
            {
                m_wheel->value = 0xff;
            }
            m_wheel->trigger = 1;
            ret = 1;
        }
        qdec_ctl__soft_clr__setf(1);
        // acc_r_val =  qdec_acc_r_get();
        // db_r_val  =  qdec_db_r_get();

        // DEBUG("acc_val=0x%x, acc_r_val=0x%x\r\n", acc_val, acc_r_val);
        // DEBUG("db_val=0x%x, db_r_val=0x%x\r\n", db_val, db_r_val);
        // DEBUG("\r\n");
    }

    return ret;
}

void mouse_button_schedule(void)
{
    button_ticks();
}

