/*!
 * \file      rf_2_4g_main.h
 *
 * \brief     he header of rf_2_4g_main.h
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

#ifndef _RF_2_4G_MAIN_H_
#define _RF_2_4G_MAIN_H_

/*-----------------------------------------------------------------------------------
                                    INCLUDE HEADE FILES
 ------------------------------------------------------------------------------------*/
#include <stdint.h>
#include "app_mouse.h"
#include "rf_config.h"

#define MAX_FREQ_GROUP 9
#define MAX_FREQ_POINT 4
/*------------------------------------------------------------------------------------
                                        Typedef
 -------------------------------------------------------------------------------------*/

typedef enum 
{
    MOUSE_RF24_HAND_SHAKE = 0,
    MOUSE_RF24_SEND_DATA,
    MOUSE_RF24_DEEP_SLEEP
} eMouse_RF24_Mode;

/*------------------------------------------------------------------------------------
                                    Exported Functions
 -------------------------------------------------------------------------------------*/
void rf_24g_main(void);
uint32_t millis(void);

#endif  /* _RF_2_4G_MAIN_H_ */
