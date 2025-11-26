/*!
 * \file      usb_main.c
 *
 * \brief     Target main of usb application implementation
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
#include "usb_main.h"
#include "usb_device.h"
#include "usbd_hid_mouse.h"
#include "usbd_hid_keyboard.h"		//xxs add
#include "app_mouse.h"
#include "rwip.h"
#include "co_list.h"
#include "usb_device.h"
#include "lwrb.h"

/*------------------------------------------------------------------------------------
                                Global Variables
 -------------------------------------------------------------------------------------*/
uint8_t usb_ep1_send_buff[8];
volatile uint8_t usb_ep1_loop_flag = true;

const uint8_t rate_table[4] = {7, 3, 1, 0};
/*------------------------------------------------------------------------------------
                                    Functions
 -------------------------------------------------------------------------------------*/
extern void app_uart_init(void);

#if defined(ENABLE_DEBUG_IO)
void debug_io_output_set(uint8_t pin) 
{

    GPIO_InitCfg_t gpio_cfg = {0};
    if(pin == GPIO_11 || pin == GPIO_12 || pin == GPIO_13){
        gpio_cfg.Mux            = GPIO_Mux1;
    }else{
        gpio_cfg.Mux            = GPIO_Mux0;
    }
    
    gpio_cfg.Pull           = GPIO_NOPULL;
    gpio_cfg.Int            = NOT_INT;
    gpio_cfg.FunSel         = GPIO_Dx;

    gpio_cfg.Pin            = pin;
    gpio_cfg.Dir            = GPIO_DIR_OUTPUT;
    xc_gpio_init(&gpio_cfg);

}

void debug_io_level_set(uint8_t pin, GPIO_PinState val) 
{
    xc_gpio_write_pin(pin, val);
}
#endif
void usb_ep1_loop_flag_set(uint8_t val)
{
    usb_ep1_loop_flag = val;
}

uint8_t usb_ep1_loop_flag_get(void)
{
    return usb_ep1_loop_flag;
}


void clock_48M_init(void)
{
    CLOCK_InitCfg_t clock_cfg;

    clock_cfg.hfclk_src = CLOCK_HFCLK_SRC_XTAL;
    clock_cfg.hfclk_in  = CLOCK_HFCLK_IN_48M;

    clock_cfg.lfclk_src = CLOCK_LFCLK_SRC_RC;

    if(clock_cfg.lfclk_src == CLOCK_LFCLK_SRC_XTAL) {
        clock_cfg.lfclk_in  = CLOCK_LFCLK_IN_32768;
    } else if(clock_cfg.lfclk_src == CLOCK_LFCLK_SRC_RC) {
        clock_cfg.lfclk_in  = CLOCK_LFCLK_IN_32K;
    }

    xc_clock_init_cfg(&clock_cfg);
}

#if defined(ENABLE_TIMER_SENSOR_ACQ)
void sensor_timer_init()
{
    uint32_t us = 985;
    Timer_InitCfg_t timer_cfg;

    timer_cfg.timer_src_clk = TIMER_CLK_SRC_32K;
    timer_cfg.timer_div_clk = TIMER_DIV_CLK_32000Hz;
    timer_cfg.timer_mode = TIMER_MODE_CYCLE;

    xc_timer_init(TIMER2_IDX, &timer_cfg);
    xc_timer_set_value(TIMER2_IDX, us);
    xc_timer_start(TIMER2_IDX);
}
#endif

#ifdef APP_USB_MOUSE_SEND_DATA
void app_usb_mouse_send_data_start(USBD_HandleTypeDef *pdev)
{
#if MOUSE_SIMULATING_DATA
    uint8_t mouse_data[4] = {0};
    GetPointerData(mouse_data);
    USBD_LL_Transmit(pdev, HID_MOUSE_EPIN_ADDR, mouse_data, HID_MOUSE_EPIN_SIZE);
#else
    // #if defined(ENABLE_DEBUG_IO)
    // debug_io_level_set(GPIO_3, GPIO_PIN_SET);
    // #endif
    if((lwrb_get_full(&mouse_sensor_data)!=0) && (lwrb_get_full(&mouse_sensor_data)%4)==0)
    {
        // #if defined(ENABLE_DEBUG_IO)
        // debug_io_level_set(GPIO_3, GPIO_PIN_SET);
        // debug_io_level_set(GPIO_3, GPIO_PIN_RESET);
        // #endif
        lwrb_read(&mouse_sensor_data, usb_ep1_send_buff, 4);
        (void)USBD_LL_Transmit(pdev, HID_MOUSE_EPIN_ADDR, usb_ep1_send_buff, HID_MOUSE_EPIN_SIZE);
    }
    else
    {
        #if defined(ENABLE_DEBUG_IO)
        debug_io_level_set(GPIO_6, GPIO_PIN_SET);
        debug_io_level_set(GPIO_6, GPIO_PIN_RESET);
        #endif
        usb_ep1_loop_flag_set(true);
    }
    // #if defined(ENABLE_DEBUG_IO)
    // debug_io_level_set(GPIO_3, GPIO_PIN_RESET);
    // #endif
#endif
}
#endif

uint8_t USBD_HID_Mouse_FirstSendReport(USBD_HandleTypeDef *pdev, uint8_t *report, uint16_t len)
{
#ifdef USE_USBD_COMPOSITE
    uint8_t class_id;
    uint8_t ep_id = HID_MOUSE_EPIN_ADDR & 0xF;
    extern uint8_t USBD_CMPSIT_GetClassID_ByAdd(USBD_HandleTypeDef *pdev, uint8_t ep_add, uint8_t ep_type);
    class_id = USBD_CMPSIT_GetClassID_ByAdd(pdev, HID_MOUSE_EPIN_ADDR, USBD_EP_TYPE_INTR);
    USBD_HID_Mouse_HandleTypeDef *hhid = (USBD_HID_Mouse_HandleTypeDef *)pdev->pClassDataCmsit[class_id];

    if (hhid == NULL)
    {
        return (uint8_t)USBD_FAIL;
    }

    PCD_HandleTypeDef *pcd = (PCD_HandleTypeDef *)(pdev->pData);
    uint32_t USBx_BASE = (uint32_t)(PCD_HandleTypeDef *)pcd->Instance;

    if (pdev->dev_state == USBD_STATE_CONFIGURED)
    {
        if (hhid->state == MOUSE_HID_IDLE)
        {
            if (USBx_INEP(ep_id)->DIEPINT & (1 << 4))
            {
                USBx_INEP(ep_id)->DIEPINT |= (1 << 4);
                hhid->state = MOUSE_HID_BUSY;
                __disable_irq();
                (void)USBD_LL_Transmit(pdev, HID_MOUSE_EPIN_ADDR, report, len);
                __enable_irq();
                return USBD_OK;
            }
        }
    }

    return (uint8_t)USBD_FAIL;
#else
    // uint8_t class_id;
    uint8_t ep_id = HID_EPIN_ADDR & 0xF;

    USBD_HID_HandleTypeDef *hhid = (USBD_HID_HandleTypeDef *)pdev->pClassData;

    if (hhid == NULL)
    {
        return (uint8_t)USBD_FAIL;
    }

    PCD_HandleTypeDef *pcd = (PCD_HandleTypeDef *)(pdev->pData);
    uint32_t USBx_BASE = (uint32_t)(PCD_HandleTypeDef *)pcd->Instance;
    if (pdev->dev_state == USBD_STATE_CONFIGURED)
    {
        if (hhid->state == HID_IDLE)
        {
            if (USBx_INEP(ep_id)->DIEPINT & (1 << 4))
            {
                USBx_INEP(ep_id)->DIEPINT |= (1 << 4);
                hhid->state = HID_BUSY;
                (void)USBD_LL_Transmit(pdev, HID_EPIN_ADDR, report, len);
            }
        }
    }
    return (uint8_t)USBD_OK;
#endif
}



uint8_t usb_ep1_loop_send_data()
{
    USBD_HandleTypeDef *pdev = &hUsbDeviceFS;

    if(pdev->dev_state != USBD_STATE_CONFIGURED){
        lwrb_reset(&mouse_sensor_data);
        return 0;
    }

    if(device_mode != DEVICE_MODE_USB){
        device_mode = DEVICE_MODE_USB;
    }
    
    if(usb_ep1_loop_flag_get()){
#if MOUSE_SIMULATING_DATA
        uint8_t ret;
        ret = USBD_HID_Mouse_FirstSendReport(&hUsbDeviceFS, usb_ep1_send_buff, HID_MOUSE_EPIN_SIZE);
        if(ret == USBD_OK){
            usb_ep1_loop_flag_set(false);
        }
#else
        if((lwrb_get_full(&mouse_sensor_data)!=0) && (lwrb_get_full(&mouse_sensor_data)%MOUSE_DATA_SIZE)==0){

            uint8_t class_id;
            uint8_t ep_id = HID_MOUSE_EPIN_ADDR & 0xF;
//			uint8_t ep_id2 = HID_KEYBOARD_EPIN_ADDR & 0x0F;					//xxs add
            extern uint8_t USBD_CMPSIT_GetClassID_ByAdd(USBD_HandleTypeDef *pdev, uint8_t ep_add, uint8_t ep_type);
            class_id = USBD_CMPSIT_GetClassID_ByAdd(pdev, HID_MOUSE_EPIN_ADDR, USBD_EP_TYPE_INTR);
            USBD_HID_Mouse_HandleTypeDef *hhid = (USBD_HID_Mouse_HandleTypeDef *)pdev->pClassDataCmsit[class_id];

            if (hhid == NULL)
            {
                return (uint8_t)USBD_FAIL;
            }

            PCD_HandleTypeDef *pcd = (PCD_HandleTypeDef *)(pdev->pData);
            uint32_t USBx_BASE = (uint32_t)(PCD_HandleTypeDef *)pcd->Instance;

            if (pdev->dev_state == USBD_STATE_CONFIGURED)
            {
                if (hhid->state == MOUSE_HID_IDLE)
                {
                    if (USBx_INEP(ep_id)->DIEPINT & (1 << 4))
                    {
                        USBx_INEP(ep_id)->DIEPINT |= (1 << 4);
                        hhid->state = MOUSE_HID_BUSY;
                        
                        usb_ep1_loop_flag_set(false);
                        lwrb_read(&mouse_sensor_data, usb_ep1_send_buff, MOUSE_DATA_SIZE);
                        #if defined(ENABLE_DEBUG_IO)
                        debug_io_level_set(GPIO_2, GPIO_PIN_SET);
                        debug_io_level_set(GPIO_2, GPIO_PIN_RESET);
                        #endif
                        __disable_irq();
                        (void)USBD_LL_Transmit(pdev, HID_MOUSE_EPIN_ADDR, usb_ep1_send_buff, HID_MOUSE_EPIN_SIZE);
                        __enable_irq();
                    }
                }
            }
        }
#endif
    }
    return (uint8_t)USBD_OK;
}

uint8_t USBD_HID_Mouse_Sof(USBD_HandleTypeDef *pdev)
{
	static uint8_t report_count = 0;

#if !defined(ENABLE_TIMER_SENSOR_ACQ)
	extern uint8_t sle_pack_data_sensor[];
	uint8_t g_report_time = rate_table[sle_pack_data_sensor[9]];
	
	if (report_count < g_report_time) {
        report_count++;
        return (uint8_t)USBD_OK;
    }
    report_count = 0;
	
    extern void app_mouse_data_callback_event(void);
    app_mouse_data_callback_event();
#endif
    return (uint8_t)USBD_OK;
}

void timer2_callback(void *context) 
{
#if defined(ENABLE_TIMER_SENSOR_ACQ)
    app_mouse_data_callback_event();
#endif
}

void usb_main(void)
{
#if defined(ENABLE_DEBUG_IO)
    debug_io_output_set(GPIO_2);
    debug_io_output_set(GPIO_3);
    debug_io_output_set(GPIO_6);
    debug_io_output_set(GPIO_8);
#endif
    USB_DEVICE_Init( );
    app_uart_init();
    DEBUG("__USB_MOUSE_MODE__\r\n");
    xc_timer_start(TIMER1_IDX);
#if defined(ENABLE_TIMER_SENSOR_ACQ)
    sensor_timer_init();
#endif

    led_driver_set_led(MODE_LED_BT2, LED_ON);
    led_driver_set_led(CHARGE_LED_G, LED_ON);
    
    NVIC_SetPriority(TIMER2_IRQn, 1);
    NVIC_SetPriority(USB_IRQn,    0);
    NVIC_SetPriority(TIMER1_IRQn, 1);
    NVIC_SetPriority(GPIO_IRQn,   1);
	
	xc_timer_start(TIMER3_IDX);
	DEBUG("Timer3 start\r\n");
	
	byt_mouse_usb_receive_task_register();
    while(1)
    {
        usb_ep1_loop_send_data();
        xc_wdt_reload();
		scheduler_run();
    }
}
