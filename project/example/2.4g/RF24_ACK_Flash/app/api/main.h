/*!
 * \file      main.h
 *
 * \brief     The head file of main.c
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
#ifndef __MAIN_H__
#define __MAIN_H__

#ifdef __cplusplus
extern "C" {
#endif
 
/*-----------------------------------------------------------------------------------
	                               INCLUDE HEADE FILES
 ------------------------------------------------------------------------------------*/
#include "xc6xxx.h"
#include "xc6xxx_rf_2_4g.h"
#include "rf_config.h"
    
/*------------------------------------------------------------------------------------
	                                     Macros
 -------------------------------------------------------------------------------------*/
#define DEBUG_LOG    
 
#define RECV_TIMERMS_OUT 1000 
#define SEND_TIMERMS_CNT 50
//#define XC_SEND_NUM      1000U

#define RF_TX_TIMERx     TIMER0_IDX
#define RF_RX_TIMERx     TIMER0_IDX


#define RF_CONFIRMED_VALUE 5

#define RF_SPI_BASR_ADDR   0x3f000 //A multiple of 4096
/*------------------------------------------------------------------------------------
	                                    TypeDef
 -------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------
	                                 Global Variables
 -------------------------------------------------------------------------------------*/
extern uint8_t recv_len;
extern uint8_t recv_buf[XINCX_2_4G_PIPE0_LEN];
extern bool rf_send_timer_flag;
extern bool rf24g_handler_flag;
/*------------------------------------------------------------------------------------
	                                Exported Functions
 -------------------------------------------------------------------------------------*/

uint32_t rf_2_4g_tx_manage(rf_data_typedef_t *rf_data);
uint32_t rf_2_4g_rx_manage(rf_data_typedef_t *rf_data);
void rf_2_4g_dump_log(void);
uint8_t rf_2_4g_data_config(uint8_t *buff, uint8_t len);

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H__ */  

