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
#include "ringbuffer.h"

/*------------------------------------------------------------------------------------
	                                     Macros
 -------------------------------------------------------------------------------------*/
#define MOUSE_DATA_BUFF_LEN            1024U

#define USB_SEND_DATA_NUM              4U
#define USB_SEND_RETURN_NUM           ((XINCX_2_4G_PIPE0_LEN - 1) / USB_SEND_DATA_NUM)
#define PACKET_DATA_LEN                XINCX_2_4G_PIPE0_LEN
/*------------------------------------------------------------------------------------
	                                    TypeDef
 -------------------------------------------------------------------------------------*/
typedef enum {
    DEV_STATUS_INIT = 0,
    DEV_STATUS_RUN,
    DEV_STATUS_SLEEP
} eDevStatus;

/*------------------------------------------------------------------------------------
	                                 Global Variables
 -------------------------------------------------------------------------------------*/
extern uint8_t HID_Load_Finish;

/*------------------------------------------------------------------------------------
	                                Exported Functions
 -------------------------------------------------------------------------------------*/
void mouse_usb_dongle(void);

#ifdef __cplusplus
}
#endif

#endif  /* __MOUSE_DONGLE_H__ */

