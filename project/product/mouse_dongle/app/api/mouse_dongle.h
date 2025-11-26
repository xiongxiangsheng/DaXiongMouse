/*!
 * \file      mouse_dongle.h
 *
 * \brief     The head file of mouse_dongle.c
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MOUSE_DONGLE_H__
#define __MOUSE_DONGLE_H__

#ifdef __cplusplus
extern "C" {
#endif

/*-----------------------------------------------------------------------------------
                                    INCLUDE HEADE FILES
 ------------------------------------------------------------------------------------*/
#include "xc6xxx.h"
#include "xc6xxx_rf_2_4g.h"
/*------------------------------------------------------------------------------------
                                        Macros
 -------------------------------------------------------------------------------------*/
#define MOUSE_SIMULATING_DATA         0

#define MAX_FREQ_GROUP                9
#define MAX_FREQ_POINT                4		//2 xxs modi
#define MOUSE_DATA_SIZE               4

#define MOUSE_KEYBOARD_ID	0x80
#define MOUSE_CONSUMER_ID	0x81
#define MOUSE_MACRO_DATA_ID	0x82
#define MOUSE_CUSTOM_ID     0x84
#define MOUSE_EMPTY_ID      0x8f


#define HID_CONSUMER_EPIN_SIZE        3
/*------------------------------------------------------------------------------------
                                       TypeDef
 -------------------------------------------------------------------------------------*/
typedef enum
{
    RF_STATUS_INITIALIZED,
    RF_STATUS_PAIRING,
    RF_STATUS_PAIRED,
}RF_PAIR_TYPE_T;

typedef struct
{
	uint8_t data[8];
	uint8_t len;
} byt_rf_ack_payload_t;

/*------------------------------------------------------------------------------------
                                    Global Variables
 -------------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------------
                                    Exported Functions
 -------------------------------------------------------------------------------------*/
void app_rf_init(void);
void app_dongle_init(void);

void app_rf_24g_poll_event(void);
void app_usb_poll_event(void);
#ifdef __cplusplus
}
#endif

#endif  /* __MOUSE_DONGLE_H__ */

