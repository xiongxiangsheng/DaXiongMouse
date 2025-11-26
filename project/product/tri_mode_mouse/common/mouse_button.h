/*!
 * \file      mouse_button.h
 *
 * \brief     The header of mouse_button.c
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

#ifndef _MOUSE_BUTTON_H_
#define _MOUSE_BUTTON_H_

/*-----------------------------------------------------------------------------------
                                    INCLUDE HEADE FILES
 ------------------------------------------------------------------------------------*/
#include <stdio.h>
#include <stdbool.h>
#include "xc_drv_gpio.h"
#include "xc_drv_timer.h"
#include "button.h"
#include "led_driver.h"
/*------------------------------------------------------------------------------------
                                        Macros
 -------------------------------------------------------------------------------------*/

#define MOUSE_KEY_NUM                   5U

#define MOUSE_L_BTN_PIN                 GPIO_8 // Mouse left button
#define MOUSE_R_BTN_PIN                 GPIO_2 // Mouse right button
#define MOUSE_M_BTN_PIN                 GPIO_3 // Mouse middle button

#if (MOUSE_KEY_NUM >= 5)
#define MOUSE_X_BTN1_PIN                GPIO_28 // Mouse Xbutton1
#define MOUSE_X_BTN2_PIN                GPIO_29 // Mouse Xbutton2
#endif                           /* MOUSE_KEY_NUM >= 5 */

#if (MOUSE_KEY_NUM > 5)
#define MOUSE_X_BTN3_PIN                GPIO_16 // Mouse Xbutton3
#define MOUSE_X_BTN4_PIN                GPIO_30 // Mouse Xbutton4
#endif                           /* MOUSE_KEY_NUM > 5 */

#define MOUSE_WHEEL_DATA_A_PIN          GPIO_20
#define MOUSE_WHEEL_DATA_B_PIN          GPIO_21

// #define MOUSE_DPI_BTN_PIN               GPIO_16
#define MOUSE_MODE_PIN                  GPIO_30

#define MOUSE_MOTION_PIN                GPIO_25

#define MOUSE_USB_DETECT_PIN            GPIO_0 // GPIO_5
#define MOUSE_DPI_PIN                   GPIO_6

#define BTN_SCAN_TIMER_IDX              TIMER2_IDX
#define BTN_SCAN_TIMER_VAL              (10 * 1000U) // 10MS
typedef enum
{
    NONE_SOURCE = 0x00,
    MODE_SW_2_NONE = 0x01,
    USB_PLUGIN_SOURCE = 0x02,
    USB_UNPLUG_SOURCE = 0x03,
} mode_change_source_t;
/*------------------------------------------------------------------------------------
                                        Typedef
 -------------------------------------------------------------------------------------*/

typedef union
{
    uint8_t value;
    struct
    {
        uint8_t left    : 1;
        uint8_t right   : 1;
        uint8_t middle  : 1;
        uint8_t x_btn_1 : 1;
        uint8_t x_btn_2 : 1;
        uint8_t x_btn_3 : 1;
        uint8_t x_btn_4 : 1;
		uint8_t m_driver: 1;	//driver data flag xxs add
    } bit;

} Mouse_Btn_u;

typedef struct
{
    uint8_t value;
    uint8_t trigger;
} Mouse_Wheel_t;

typedef enum
{
    DEVICE_MODE_RF24 = 0,
    DEVICE_MODE_USB,
    DEVICE_MODE_BLE,
    DEVICE_MODE_ALL
} uDevice_Mode;

extern volatile uint8_t device_mode;
extern mode_change_source_t mode_change_event;

/*------------------------------------------------------------------------------------
                                    Exported Functions
 -------------------------------------------------------------------------------------*/
void mouse_button_init(void);

uint8_t mouse_motion_check(void);
void dpi_btn_callback(uint8_t spi_mode);
void byt_mouse_oprt_button_check(Mouse_Btn_u *m_btn);
void mouse_oprt_button_check(Mouse_Btn_u *m_btn);
uint8_t mouse_wheel_check(Mouse_Wheel_t *m_wheel);
void mouse_button_schedule(void);
void button_gpio_config(GPIO_INT_TypeDef type_int);

void mouse_gpio_wakeup_config(void);
void mouse_button_usb_detect(void);

void byt_mouse_button_set_keys(Mouse_Btn_u btn);
Mouse_Btn_u byt_mouse_button_get_keys(void);

uint8_t byt_mouse_get_current_dpi(void);
void byt_mouse_set_current_dpi(uint8_t dpi);
#endif /* _MOUSE_BUTTON_H_ */
