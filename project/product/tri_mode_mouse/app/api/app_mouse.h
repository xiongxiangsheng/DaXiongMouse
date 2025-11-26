/*!
 * \file      app_mouse_event.h
 *
 * \brief     he header of app_mouse_event.h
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

#ifndef _APP_MOUSE_H_
#define _APP_MOUSE_H_

/*-----------------------------------------------------------------------------------
                                    INCLUDE HEADE FILES
 ------------------------------------------------------------------------------------*/
#include <stdint.h>

#include "mouse_button.h"
#include "mouse_sensor.h"
#include "byt_pc_driver.h"
#include "byt_key_matrix.h"
#include "byt_mouse_macro.h"
#include "byt_mouse_adc.h"
#include "Scheduler.h"

#include "xc_drv_timer.h"
#include "xc_drv_qdec.h"
#include "lwrb.h"

/*------------------------------------------------------------------------------------
                                        Macros
 -------------------------------------------------------------------------------------*/
#define APP_MOUSE_EVENT_TIME            995 //960U //1000U //980U //xxs modi
#define MOUSE_SIMULATING_DATA           0
#define MOUSE_DATA_SIZE                 4
//#define APP_MOUSE_MODE_SAVE_ADDR        0x1FC00
// #define ENABLE_TIMER_SENSOR_ACQ
#define BYYING_CODE  
// #define ENABLE_DEBUG_IO 
/*------------------------------------------------------------------------------------
                                        Typedef
 -------------------------------------------------------------------------------------*/
typedef struct
{
    Mouse_Btn_u button;
    Mouse_Wheel_t wheel;
    Mouse_Sensor_t sensor;
} Mouse_Data_t;

extern Mouse_Data_t app_mouse_data;
extern volatile uint8_t timer_flag;
extern lwrb_t mouse_sensor_data;
/*------------------------------------------------------------------------------------
                                    Exported Functions
 -------------------------------------------------------------------------------------*/
void app_mouse_init(void);
uint8_t app_mouse_trigger_event(Mouse_Data_t *m_data, uint8_t *packet);

void app_mouse_rf_2_4g_init(void);
void app_mouse_mode_set(uint8_t *dev_mode);
void app_mouse_mode_get(uint8_t *dev_mode);

void timer_callback_event(void);
uint8_t app_mouse_data_event(Mouse_Data_t *m_data);
void GetPointerData(uint8_t *pbuf);
void app_mouse_data_callback_event(void);

#endif  /* _APP_MOUSE_H_ */
