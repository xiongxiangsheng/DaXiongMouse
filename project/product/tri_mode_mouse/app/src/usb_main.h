/*!
 * \file      usb_main.h
 *
 * \brief     he header of usb_main.h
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

#ifndef _USB_MAIN_H_
#define _USB_MAIN_H_

/*-----------------------------------------------------------------------------------
                                    INCLUDE HEADE FILES
 ------------------------------------------------------------------------------------*/
#include <stdint.h>



/*------------------------------------------------------------------------------------
                                    Exported Functions
 -------------------------------------------------------------------------------------*/
void usb_main(void);
void GetPointerData(uint8_t *pbuf);
#endif  /* _USB_MAIN_H_ */
