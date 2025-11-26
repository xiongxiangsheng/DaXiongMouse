#ifndef _USER_2_4_G_H_
#define _USER_2_4_G_H_

#include "stdint.h"



#define XC_24G_TX_ADDR_L_VAL       0xE7E7E7E6
#define XC_24G_TX_ADDR_H_VAL       0xE7
#define XC_24G_RX_ADDR_L_VAL       XC_24G_TX_ADDR_L_VAL
#define XC_24G_RX_ADDR_H_VAL       XC_24G_TX_ADDR_H_VAL

#define BUFF_24G_LENGTH 32



// wifi ??????????
// 1 -- 2412Mhz
// 2 -- 2417Mhz
// 3 -- 2422Mhz
// 4 -- 2427Mhz
// 5 -- 2432Mhz
// 6 -- 2437Mhz
// 7 -- 2442Mhz
// 8 -- 2447Mhz
// 9 -- 2452Mhz
// 10 -- 2457Mhz
// 11 -- 2462Mhz
// 12 -- 2467Mhz
// 13 -- 2472Mhz

#define FRE_CH_NUM 3

#define RX_CHANNEL 52 // 9???
#define TX_CHANNEL 27 // 4???

#define ID1_ADDR 0x10

#define MOUSE_HID_REPORT_ID       0x24
#define KEYBOARD_CAPSLOCK_VAL     0x39

#define RUN_MODE_TIMEOUT      625  // 8ms * 625 = 5000ms

#define s2tick(s) 		((s)*125ul)   //8ms * 125 = S

#define NACK_CNT_OUT   3

typedef enum {
    PAIR_MODE=0,
    NORMAL_MODE,
    BREAK_MODE,
    SLEEP_MODE,
} search_mode_e;

typedef enum {
    RUN_MODE,
    IDEL_MODE,
} work_mode_e;

typedef enum {
    ERR_STA    = -1,
    ACK_STA    = 0,
    NACK_STA   = 1
} tx_state_e;


typedef struct	_key_t
{
    volatile unsigned char keyboard[8];
    volatile unsigned char media[2];
    volatile unsigned char mouse[5];
} key_t;

typedef struct g_2_4_struct {
    volatile unsigned char mouse_key;
    volatile unsigned char RX0_Address[5];
    volatile unsigned char md_0_flag,timer0_flag,TmpMode;
    volatile unsigned char eeprom_exist_flag,power_on_flag,low_power_flag;
    volatile unsigned char fc_mode,Tp_Mode,Get_TpMode;
    volatile unsigned short lvd_adc_dat;
    volatile unsigned long maincount,sleep_count,sleep_count1;
    volatile unsigned char rf_channel,search_mode,update_flash,small_mode,btn;
    volatile unsigned char shoushi, shoushi_cnt;
    volatile unsigned char touch_res;
    volatile unsigned char Gescount;
    volatile unsigned char Ges_Modifier;
    volatile unsigned char max_trans_ct;
    volatile unsigned char rf_send_cnt, rf_fc_send_cnt;
    volatile unsigned char rf_fc_send_flg;
    volatile unsigned char key_touch_send_flg;
    volatile unsigned char disable_touch_flg;
    volatile unsigned char Fre_ch[3];
    volatile unsigned char touch_buf[30];
    volatile unsigned char send_buf[30];
    volatile unsigned char nFre;
    volatile unsigned char public_address[5];
    volatile unsigned char rf_channel_updated;
    volatile unsigned char intv_sleep;
    volatile unsigned char work_mode;
    key_t system;
    //alex revise
    volatile unsigned char func_key_index;
    volatile short         rf_tx_state;
		volatile unsigned char nack_cnt;
    key_t cur_key_val;

} g_2_4_t;


extern g_2_4_t g_2_4;
extern uint8_t rf_switch_mode ;

void g_2_4_piar_save_flash(void);
void save_flash_and_reboot(void);
void ble_2_4_switch_save_flash(uint8_t switch_mode);
void load_id_addr(void);
void g_2_4_sleep(void);
void rx_ack_data(void);
void  init_ram(void);
void sleep_proc(void);

void touch_key_check_2_4g(void);
void touch_keyboard_send_data_check_2_4g(void);
void touch_keyboard_process_2_4g(void);

void test_key_proc(void);
void test_switch_2_4g_ble(void);
void user_2_4_g_task(void);



#endif

