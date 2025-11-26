/*!
 * \file      rf_2_4g.h
 *
 * \brief     The head file of rf_2_4g.c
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
#ifndef __RF_2_4G_H__
#define __RF_2_4G_H__

#ifdef __cplusplus
extern "C"
{
#endif

/*-----------------------------------------------------------------------------------
                                       INCLUDE HEADE FILES
 ------------------------------------------------------------------------------------*/
#include "rf_config.h"
#include "xc6xxx.h"
#include "xc_rf_24g_register.h"
/*------------------------------------------------------------------------------------
                                        Macros
-------------------------------------------------------------------------------------*/
/* RF Command Code */
#define R_REG                         0x00
#define W_REG                         0x20
#define R_RX_PL_WID                   0x60
#define R_RX_PLOAD                    0x61
#define W_TX_PLOAD                    0xA0
#define W_TX_PLOAD_NOACK              0xB0
#define W_ACK_PLOAD                   0xA8
#define FLUSH_TX                      0xE1
#define FLUSH_RX                      0xE2
#define REUSE_TX_PL                   0xE3
    
#define CMD_NOP                       0xFF
#define CMD_DONE                      0x100
/* FIFO status */
#define STAT_TX_REUSE                 (0x1 << 6)
#define STAT_TX_FULL                  (0x1 << 5)
#define STAT_TX_EMPTY                 (0x1 << 4)
#define STAT_RX_FULL                  (0x02)
#define STAT_RX_EMPTY                 (0x01)
/* STATUS Interrupt status */ 
#define MASK_RX_DR                    (0x1 << 6)
#define MASK_TX_DS                    (0x1 << 5)
#define MASK_MAX_RT                   (0x1 << 4)
#define MASK_ALL_INTER                (MASK_RX_DR | MASK_TX_DS| MASK_MAX_RT)

#define CRC_1BIT                      1U
#define CRC_2BIT                      2U

#define DR_1M                         0x02
#define DR_2M                         0x0A
#define DR_250K                       0x22   
#define DR_125K                       0x2A   

#define TX_MODE                       0
#define RX_MODE                       1


#define CE_CTL_HIGH      XC_RF_2_4G->CFG_TOP |= 0x4000
#define CE_CTL_LOW       XC_RF_2_4G->CFG_TOP &= ~0x4000

#define DELAY_CNT        0U

#define RATE_1M          0x02
#define RATE_2M          0x0A
#define RATE_250K        0x22
#define RATE_125K        0x2A


#define LOGI(...)        printf(__VA_ARGS__)
#ifdef RF_DEMO
#define FAIL             0U
#define SUCCESS          1U
#define ASSERT           while(1)
#endif

#define RF_SEND_CMD_CNT  6U
#define RF_RECV_CMD_CNT  4U

#define BUFF_LEN        XINCX_2_4G_PIPE0_LEN

/* RF Tx Status Typedef */
typedef enum
{
    TX_DATA_OK = 0,
    TX_DATA_INVALID = 1,
    TX_RETRANS_MAX = 2
}eRF_Tx_Status;

typedef struct
{
    uint8_t buff[BUFF_LEN];
    uint32_t cnt;
    uint32_t temp;
    uint8_t data_length;
} rf_data_typedef_t;

/*------------------------------------------------------------------------------------
	                                 Global Variables
 -------------------------------------------------------------------------------------*/
extern uint8_t recv_len;
extern uint8_t recv_buf[BUFF_LEN];
extern bool rf24g_send_timer_flag;
extern bool rf24g_handler_flag;
/*------------------------------------------------------------------------------------
                                    Exported Functions
-------------------------------------------------------------------------------------*/
void nop_cnt(uint32_t cnt);
uint8_t reverseBits(uint8_t input);
uint8_t bleWhitenStart(uint16_t Fre);
void ble_whiten(uint8_t *data, uint8_t len, uint8_t whitenCoeff);
void ble_crc(uint8_t *data, uint8_t len, uint8_t *dst);
void rf_rc_calib(void);
void reset_rf2_4g(void);
void freq_ctune(uint8_t val);
void rf24g_modem_init(void);
void rf24g_config(void);
void rf24g_init(void);
void set_rf_dynpd(uint8_t dynpd);
void set_rf_power(uint8_t tx_pwr);
void rf_set_channel(uint16_t channel);
void set_rf_txaddr(uint32_t addr_l, uint32_t addr_h);
void set_rf_pipe0_rxaddr(uint32_t addr_l, uint32_t addr_h);
void set_rf_tx_addr_width(uint8_t bytes);
void set_rf_DR(uint8_t rate);
void set_rf_feature(uint8_t long_pld, uint8_t fec, uint8_t whiten, uint8_t dpl, uint8_t ack_pay, uint8_t dyn_ack);
void set_rf_compatility_featue(uint8_t guard_cfg, uint8_t long_pld_type, uint8_t preamble_num,
                               uint8_t preamble_type, uint8_t crc_scope_header, uint8_t crc_scope_addr);
uint8_t set_rf_preamble(uint32_t preamble_word);
void set_rf_guard_woard(uint16_t guard_word);
void set_rf_mode(uint8_t mode);
void set_rf_crc(uint8_t enable, uint8_t crc_bit);
void set_rf_pipe_rx_payLen(uint8_t p0_len, uint8_t p1_len, uint8_t p2_len, uint8_t p3_len, uint8_t p4_len,
                           uint8_t p5_len);
void set_rf_retr(uint8_t cnt, uint8_t delay);
void set_rf_enaa(uint8_t pipe0_enaa, uint8_t pipe1_enaa, uint8_t pipe2_enaa, uint8_t pipe3_enaa, uint8_t pipe4_enaa,
                 uint8_t pipe5_enaa);
void rf_wr_cmd(uint8_t cmd);
void rf_24g_callback(uint8_t* buff, uint16_t len);
void rf_2M_config(void);

uint8_t rf_tx_packet(uint8_t *data, uint8_t len);
uint8_t rf_rx_packet(uint8_t *buff);
eRF_Tx_Status rf_tx_event(uint8_t *buff, uint8_t len);
uint8_t rf_rx_event(uint8_t *buff);
void rf_ana24_set(void);
void set_rf_channel(uint16_t channel);

#define INFO_BUFF(buff, len) rf_buff_info(buff, len)
#ifdef __cplusplus
}
#endif

#endif /* __RF_2_4G__ */
