/*----------------------------------------------------------------------------------------------------
	INCLUDE HEADE FILES
----------------------------------------------------------------------------------------------------*/
#include "app_sys_config.h"


#if KEYBOARD_MODE_2_4G_EN

#include "app_user_2_4g.h"
#include "xc6xxx_rf_2_4g.h"


#define CONFIG_24G_HOPPING_SUPPORT


#if defined(CONFIG_24G_HOPPING_SUPPORT)
#define SEARCH_COUNT 300
#define DEFAULT_RF_CHANNEL    2490 //2480
#define FRE_CH_NUM 	3
#define PROJECT_ID    100
uint8_t xc_buffer[128];
#endif


__RAM_EM g_2_4_t g_2_4;

void rf_received_data_handler(uint8_t *buf,uint16_t len);

const unsigned char hooping[] =
{
    4, 5, 6, 7, 8, 9, 10, 11,
    12, 13, 14, 18, 19, 20, 21, 22,
    23, 24, 25, 26, 27, 28, 29, 30,
    34, 35, 36, 37, 38, 39, 40, 41,
    42, 43, 44, 45, 46, 50, 51, 52,
    53, 54, 55, 56, 57, 58, 59, 60,
    61, 62, 66, 67, 68, 69, 70, 71,
    72, 73, 74, 75, 76, 77, 78, 79
};



 /**
 * Copyright (c) 2022 - 2025, XinChip
 *
 * All rights reserved.
 *
 * Author : 
 *
 */
//__RAM_CODE void go_2_4_g_rx(uint16_t ch)
//{
////  uint8_t tv=*STATUS_FIFO;
////  if(((tv&0x2)&&(tv&0x0C)))
////  {
////   reset_2_4g_modem();
////   init_24G(RX_MODE);
////  }
////  else
////  {
//    XC_RF_2_4G->CMD_CFG = (FLUSH_RX);
//    set_rf_mode(RX_MODE);  
////  }
//  rf_set_channel(ch);
//}

//__RAM_CODE void go_2_4_g_tx(uint16_t ch)
//{
//	XC_RF_2_4G->CMD_CFG = (FLUSH_TX);
//    set_rf_mode(TX_MODE);  
//	rf_set_channel(ch);
//}



void CheckDataUpdate(void)
{
    int tmp;
    for (tmp = 0; tmp < 8; tmp++)
    {
        g_2_4.send_buf[tmp] = g_2_4.system.keyboard[tmp];
    }
    g_2_4.send_buf[8] = g_2_4.system.media[0];
    g_2_4.send_buf[9] = g_2_4.system.media[1];

    for (tmp = 0; tmp < 5; tmp++)
    {
        g_2_4.send_buf[10+tmp] = g_2_4.system.mouse[tmp];
    }
}

// alex revise
int start_24g_rf_communication(void);


uint8_t key_press = false;
uint8_t pre_key_stat = false;

void MakeFreCh(void)
{
    unsigned char i;
    unsigned char tmp = sizeof(hooping);
    g_2_4.Fre_ch[0] = g_2_4.rf_channel;
    for (i = 1; i < FRE_CH_NUM; i++)
    {
        g_2_4.Fre_ch[i] = (g_2_4.Fre_ch[i - 1] + tmp / FRE_CH_NUM) % tmp;
    }

#if(DEBUG_ON == 1)
    uart_printf("\nFre_ch:%d,%d,%d\n",g_2_4.Fre_ch[0],g_2_4.Fre_ch[1],g_2_4.Fre_ch[2]);
#endif
}

void switch_rf_ch(void)
{
    g_2_4.nFre++;
    if (g_2_4.nFre > (FRE_CH_NUM - 1))
    {
        g_2_4.nFre = 0;
    }
    g_2_4.rf_channel = g_2_4.Fre_ch[g_2_4.nFre];
    //uart_printf("swt ch=24%02d\n", g_2_4.rf_channel);
    CE_CTL_LOW;
    //set_mode(RX_MODE);
	XC_RF_2_4G->CMD_CFG = (FLUSH_TX);
    /* Set testing frequency points */
    rf_set_channel(g_2_4.rf_channel + 2400);
    CE_CTL_HIGH;
}

void save_id_addr(void)
{
    ;
}

void  rx_data(void)
{
////    uint8_t sta;
////	uint8_t rx_buf[32] = { 0 };
////	uint8_t len = rf_rx_event(rx_buf);
////	
////	if (len)
////	{
////		CE_CTL_LOW;
////		g_2_4.search_mode = NORMAL_MODE;
////		uart_printf("recv_len %d\n", len);
////		
////		if ((len == 7) && (rx_buf[0] == 0xa5) && (rx_buf[1] == 0xc3)) {
////			if (g_2_4.search_mode == NORMAL_MODE) {
////				g_2_4.RX0_Address[0] = rx_buf[2];
////				g_2_4.RX0_Address[1] = rx_buf[3];
////				g_2_4.RX0_Address[2] = rx_buf[4];
////				g_2_4.RX0_Address[3] = rx_buf[5];
////				g_2_4.RX0_Address[4] = PROJECT_ID;
////				g_2_4.rf_channel = rx_buf[6];

////				MakeFreCh( );
////				g_2_4_piar_save_flash();
////			}
////		}
////		CE_CTL_HIGH;
////	}


    uint8_t sta;

//    CE_CTL_LOW;
    sta = XC_RF_2_4G->STATUS;

    while(sta & 0x70) {
        if(sta & MASK_RX_DR) {
            CE_CTL_LOW;
            XC_RF_2_4G->CMD_CFG = (R_RX_PL_WID);
            uint8_t len = XC_RF_2_4G->RX_FIFO_LEN & 0xff;
            uint8_t rx_buf[7] = { 0 };

            g_2_4.search_mode = NORMAL_MODE;
            uart_printf("recv_len %d\n", len);
            if(len == 7) {
                for(uint8_t i=0; i<4; i++)
                    XC_RF_2_4G->CMD_CFG = (R_RX_PLOAD);

                rx_buf[0] = XC_RF_2_4G->RX_FIFO_DATA;
                rx_buf[1] = XC_RF_2_4G->RX_FIFO_DATA;
                rx_buf[2] = XC_RF_2_4G->RX_FIFO_DATA;
                rx_buf[3] = XC_RF_2_4G->RX_FIFO_DATA;
                rx_buf[4] = XC_RF_2_4G->RX_FIFO_DATA;
                rx_buf[5] = XC_RF_2_4G->RX_FIFO_DATA;
                rx_buf[6] = XC_RF_2_4G->RX_FIFO_DATA;
            }
            XC_RF_2_4G->CMD_CFG = (FLUSH_RX);
            XC_RF_2_4G->STATUS = MASK_RX_DR;

//            for(uint8_t i=0; i<len; i++) {
//                uart_printf("%02x ", rx_buf[i]);
//            }
//            uart_printf("\r\n");
            if ((len == 7) && (rx_buf[0] == 0xa5) && (rx_buf[1] == 0xc3)) {
                if (g_2_4.search_mode == NORMAL_MODE) {
                    g_2_4.RX0_Address[0] = rx_buf[2];
                    g_2_4.RX0_Address[1] = rx_buf[3];
                    g_2_4.RX0_Address[2] = rx_buf[4];
                    g_2_4.RX0_Address[3] = rx_buf[5];
                    g_2_4.RX0_Address[4] = PROJECT_ID;
                    g_2_4.rf_channel = rx_buf[6];

                    MakeFreCh( );
                    g_2_4_piar_save_flash();
                }
                break;
            }
        }

        if(sta & MASK_TX_DS) {
            XC_RF_2_4G->STATUS = MASK_TX_DS;
        }
        if(sta & MASK_MAX_RT) {
            XC_RF_2_4G->CMD_CFG = (FLUSH_TX);
            XC_RF_2_4G->STATUS = MASK_MAX_RT;
        }
        if(sta & 0x01) {
            XC_RF_2_4G->CMD_CFG = (FLUSH_TX);
        }
        sta = XC_RF_2_4G->STATUS;
    }




    if ((g_2_4.maincount & 0x3f) == 0x00)
    {
//		//uart_printf("maincount\n");
//        XC_RF_2_4G->CMD_CFG = (FLUSH_TX);
//        set_rf_mode(RX_MODE);;
//        XC_RF_2_4G->CMD_CFG = (FLUSH_RX);
//        rf_set_channel(DEFAULT_RF_CHANNEL);
//        CE_CTL_HIGH;
    }

    CE_CTL_HIGH;
}

/**
 * @brief       Rf 2.4g dump log
 * @param       void
 *
 * @retval      void
 */
//#define DEBUG_LOG
#ifdef DEBUG_LOG
void rf_dump_log(void)
{
    LOGI("***************** 2.4G Param ******************\n");
    LOGI("CFG_TOP:       0x%x\r\n", XC_RF_2_4G->CFG_TOP);
    LOGI("EN_AA:         0x%x\r\n", XC_RF_2_4G->EN_AA);
    LOGI("EN_RXADDR:     0x%x\r\n", XC_RF_2_4G->EN_RXADDR);
    LOGI("SETUP_AW:	     0x%x\r\n", XC_RF_2_4G->SETUP_AW);
    LOGI("SETUP_RETR:    0x%x\r\n", XC_RF_2_4G->SETUP_RETR);
    LOGI("RF_CH:         0x%x\r\n", XC_RF_2_4G->RF_CH);
    LOGI("SETUP_RF:      0x%x\r\n", XC_RF_2_4G->SETUP_RF);
    LOGI("STATUS:        0x%x\r\n", XC_RF_2_4G->STATUS);
    LOGI("OBSERVE_TX:    0x%x\r\n", XC_RF_2_4G->OBSERVE_TX);
    LOGI("RSSI:          0x%x\r\n", XC_RF_2_4G->RSSI);
    LOGI("RX_ADDR_P0:    0x%x %x\r\n", 0xFF & (XC_RF_2_4G->RX_ADDR_P0_H),
         XC_RF_2_4G->RX_ADDR_P0_L);
    LOGI("RX_ADDR_P1:    0x%x %x\r\n", 0xFF & (XC_RF_2_4G->RX_ADDR_P1_H),
         XC_RF_2_4G->RX_ADDR_P1_L);
    LOGI("RX_ADDR_P2TOP5:0x%x\r\n", XC_RF_2_4G->RX_ADDR_P2TOP5);
    LOGI("BER_RESULT:	 0x%x%x\r\n", XC_RF_2_4G->BER_ERR_CNT,
         XC_RF_2_4G->BER_RECV_CNT);
    LOGI("AGC_SETTING:   0x%x\r\n", XC_RF_2_4G->AGC_SETTING);
    LOGI("PGA_SETTING:   0x%x %x\r\n",
         ((XC_RF_2_4G->TX_ADDR_H) & 0xFF00) >> 8, XC_RF_2_4G->PGA_SETTING);
    LOGI("TX_ADDR:	     0x%x %x\r\n", ((XC_RF_2_4G->TX_ADDR_H) & 0xFF),
         XC_RF_2_4G->TX_ADDR_L);
    LOGI("RX_PW_PX:	     0x%x %x\r\n",
         0xFFFF & (XC_RF_2_4G->RX_PW_Px_H), XC_RF_2_4G->RX_PW_Px_L);
    LOGI("STATUS_FIFO:   0x%x\r\n", XC_RF_2_4G->STATUS_FIFO);
    LOGI("RSSIREC:	     0x%x\r\n", XC_RF_2_4G->RSSIREC);
    LOGI("TXPROC_CFG:    0x%x\r\n", XC_RF_2_4G->TXPROC_CFG);
    LOGI("RXPROC_CFG:    0x%x %x\r\n", 0xFF & (XC_RF_2_4G->RXPROC_CFG_H),
         XC_RF_2_4G->RXPROC_CFG_L);
    LOGI("DYNPD:  	     0x%x\r\n", XC_RF_2_4G->DYNPD);
    LOGI("FEATURE:	     0x%x\r\n", XC_RF_2_4G->FEATURE);
    LOGI("PGA_SETTING_H: 0x%x\r\n", XC_RF_2_4G->TX_ADDR_H);
    LOGI("TX_POWER       0x%x\r\n", (XC_BT_RF->ana21_reg_l >> 6) & 0x3f);
    LOGI("ana11_reg_l:   0x%x\r\n", XC_BT_RF->ana11_reg_l);
    LOGI("***********************************************\n");
    LOGI("\r\n");
}
#endif



/**
 * @brief       2.4G模式的 触摸、按键扫描
 * @param       void
 *
 * @retval      void
 */
void touch_key_check_2_4g(void)
{
	uint32_t read_reg = 0;
	static uint32_t ticks_24g = 0;
	
	if ( !app_check_ticks(ticks_24g,8000) )
	{
		return;
	}
	ticks_24g = app_get_ticks();
	
#if TOUCHPAD_ENABLE

	if(touchPadOFFFlag)
	{
		if(!xc_gpio_read_pin(CST128_INT))
		{
			touchPadFlag = 1;
			read_reg = syd9557m_get_ndata(touchPadDataBuff,6);
			dataTransToMouse(touchPadDataBuff);
		}
	}

	if(0 == touchPadFlag)
	{
		read_reg = matrix_scan_key(&matrix);
	}
	touchPadFlag = 0;
	if(read_reg)
	{
		matrix_scan_again(&matrix);
		matrix_key_handle(&matrix);
		build_keycode(&matrix);
	}
	send_keycode(&matrix);
#else

	if(matrix_scan_key(&matrix))
	{
		matrix_scan_again(&matrix);
		matrix_key_handle(&matrix);
		build_keycode(&matrix);
	}
	send_keycode(&matrix);

#endif
}


/**
 * @brief       2.4g模式的数据发送
 * @param       void
 *
 * @retval      void
 */
void touch_keyboard_send_data_check_2_4g(void)
{
	if((g_2_4.key_touch_send_flg)||(g_2_4.rf_fc_send_flg))
	{
		//uart_printf("test wait FRE_CH_NUM: %d\n",FRE_CH_NUM);
		g_2_4.rf_tx_state = ERR_STA;
		for(uint8_t i=0; i<FRE_CH_NUM; i++) 
		{
			CheckDataUpdate();
			//g_2_4.rf_tx_state = rf_tx_event((uint8_t *)&(g_2_4.send_buf),15);
			rf_tx_packet((uint8_t *)&(g_2_4.send_buf),15);
			do
			{
				if ((XC_RF_2_4G->STATUS & MASK_TX_DS) == MASK_TX_DS)
				{
					//uart_printf("XC_TX_DS\n");
					XC_RF_2_4G->STATUS |= MASK_ALL_INTER;
					g_2_4.rf_tx_state = ACK_STA;
					break;
				}
				else if ((XC_RF_2_4G->STATUS & MASK_MAX_RT) == MASK_MAX_RT)
				{
					//uart_printf("XC_MAX_RT\n");
					XC_RF_2_4G->STATUS |= MASK_MAX_RT;
					XC_RF_2_4G->CMD_CFG = CMD_DONE | R_RX_PLOAD;
					g_2_4.rf_tx_state = NACK_STA;
					break;
				}
			} while (1);

			if(g_2_4.rf_tx_state == ACK_STA) {
				g_2_4.rf_fc_send_cnt = 0;
				g_2_4.rf_fc_send_flg = 0;
				if(g_2_4.key_touch_send_flg)
				{
					g_2_4.key_touch_send_flg = 0;
					g_2_4.sleep_count = 0;
				}
				break;
			} 
			else if(g_2_4.rf_tx_state == NACK_STA) {
				if(++g_2_4.nack_cnt >= NACK_CNT_OUT)
				{
					g_2_4.nack_cnt = 0;
					switch_rf_ch( );
				}
			}
		}
		g_2_4.rf_fc_send_cnt = 0;

	}
}


/**
 * @brief       2.4g模式的事件处理
 * @param       void
 *
 * @retval      void
 */
void touch_keyboard_process_2_4g(void)
{

	if(g_2_4.func_key_index == 1 && g_2_4.search_mode != PAIR_MODE) {
		start_24g_rf_communication();
		g_2_4.search_mode = PAIR_MODE;
	}

	if(BREAK_MODE == g_2_4.search_mode) {

	} 
	else if(PAIR_MODE == g_2_4.search_mode) {
		rx_data();
		if(g_2_4.search_mode == NORMAL_MODE)
		{
			g_2_4.func_key_index = 0;
			//uart_printf("CH2 Normal:%d \r\n",g_2_4.func_key_index);
			//uart_printf("netrxid=%x %x %x %x %x -- %x\r\n", g_2_4.RX0_Address[0], g_2_4.RX0_Address[1], g_2_4.RX0_Address[2],
			//       g_2_4.RX0_Address[3], g_2_4.RX0_Address[4], g_2_4.rf_channel);
			uint32_t addr_l = g_2_4.RX0_Address[0] |
							  g_2_4.RX0_Address[1] << 8 |
							  g_2_4.RX0_Address[2] << 16 |
							  g_2_4.RX0_Address[3] << 24;
			uint8_t addr_h = g_2_4.RX0_Address[4];

			CE_CTL_LOW;
			set_rf_txaddr(addr_l, addr_h);      //tx addr 5byte
			set_rf_pipe0_rxaddr(addr_l, addr_h);//rx pipe0 addr 5byte
			set_rf_tx_addr_width(5);            //set trx addrlen  is 5byte
			rf_set_channel(2400 + g_2_4.rf_channel);
			set_rf_mode(TX_MODE);
			CE_CTL_HIGH;
		}
	}
	else if(NORMAL_MODE == g_2_4.search_mode) {

		touch_keyboard_send_data_check_2_4g();
	}
	
}




int start_24g_rf_communication(void)
{
//	static uint8_t buffer[BUFF_24G_LENGTH] = {0};
    uint8_t public_address[5] = {PROJECT_ID, ~PROJECT_ID, PROJECT_ID, ~PROJECT_ID, PROJECT_ID};
    uint32_t addr_l = public_address[0] |
                      public_address[1] << 8 |
                      public_address[2] << 16 |
                      public_address[3] << 24;
    uint8_t addr_h = public_address[4];
    CE_CTL_LOW;
    set_rf_txaddr(addr_l, addr_h);      //tx addr 5byte
    set_rf_pipe0_rxaddr(addr_l, addr_h);//rx pipe0 addr 5byte
    set_rf_tx_addr_width(5);            //set trx addrlen  is 5byte
    set_rf_mode(RX_MODE);
    rf_set_channel(DEFAULT_RF_CHANNEL);

    CE_CTL_HIGH;
    uart_printf("cfp,1\r\n");
	uart_printf("rx addr: 0x%x%x\n",addr_h,addr_l);
	
    return 0;
}

int rf_loop(void)
{
    for(int i=0; i<FRE_CH_NUM; i++)
        switch_rf_ch();

    if (g_2_4.max_trans_ct++ > 50)
        g_2_4.search_mode = 4;

    return 0;
}


void load_id_addr(void)
{

    for(int i=0; i<4; i++)
    {
        g_2_4.RX0_Address[i] = flash_buff.g_2_4_addr[i] ;
    }
    g_2_4.RX0_Address[4] = PROJECT_ID;
    g_2_4.rf_channel = flash_buff.rf_channel;
    if (g_2_4.rf_channel >= 80)
    {
        g_2_4.rf_channel = 40;
    }
#if(1 == DEBUG_ON)
    uart_printf("rx0 addr=");
    for(int i=0; i<5; i++) uart_printf("%02x ",g_2_4.RX0_Address[i]);
    uart_printf("\n");
#endif
    MakeFreCh();

    uint32_t addr_l = g_2_4.RX0_Address[0] |
                      g_2_4.RX0_Address[1] << 8 |
                      g_2_4.RX0_Address[2] << 16 |
                      g_2_4.RX0_Address[3] << 24;
    uint8_t addr_h = g_2_4.RX0_Address[4];

    CE_CTL_LOW;
    set_rf_txaddr(addr_l, addr_h);      //tx addr 5byte
    set_rf_pipe0_rxaddr(addr_l, addr_h);//rx pipe0 addr 5byte
    set_rf_tx_addr_width(5);            //set trx addrlen  is 5byte
    rf_set_channel(2400 + g_2_4.rf_channel);
    set_rf_mode(TX_MODE);


}







void g_2_4_piar_save_flash(void)
{
    for(int i=0; i<4; i++)
    {
        flash_buff.g_2_4_addr[i] = g_2_4.RX0_Address[i] ;
    }
    flash_buff.rf_channel = g_2_4.rf_channel ;
#if(DEBUG_ON == 1)
    uart_printf("piar_save addr:");
    for(int i=0; i<4; i++) uart_printf("%02x ",flash_buff.g_2_4_addr[i]);
    uart_printf(" channel=%d\n",flash_buff.rf_channel);
#endif
    save_flash_and_reboot();
}




void rx_ack_data(void)
{
    uint8_t iter = 1;
    if(g_2_4.work_mode == IDEL_MODE) iter = 15; // Sleeping 15*8 ms

    if(!g_2_4.func_key_index) {
        g_2_4.rf_fc_send_cnt += iter ;
        if(g_2_4.rf_fc_send_cnt >= 15) {
            g_2_4.rf_fc_send_cnt = 0;
            g_2_4.rf_fc_send_flg = 1;
        }

        if(g_2_4.max_trans_ct < 250) {
            g_2_4.max_trans_ct += iter;
        }

        if(g_2_4.max_trans_ct > 150) {
            ///g_2_4.search_mode = BREAK_MODE;
        }
    }

    g_2_4.maincount += iter;
    g_2_4.sleep_count += iter;
	//uart_printf("g_2_4.maincount\n");
}

void sleep_proc(void)
{
    if((g_2_4.search_mode != PAIR_MODE)&&(g_2_4.rf_tx_state == ACK_STA)&&(0 == g_2_4.rf_fc_send_flg))
        g_2_4.intv_sleep = 1;
    else
        g_2_4.intv_sleep = 0;


    if((g_2_4.sleep_count>RUN_MODE_TIMEOUT)&&(g_2_4.work_mode == RUN_MODE))  // switch to  IDEL_MODE
    {
        g_2_4.work_mode = IDEL_MODE;
		
		app_aotimer_init(AOTIMER0_IDX, ( 15*256+7 )* 1000);
		
		g_2_4.rf_fc_send_cnt = 0;
        g_2_4.rf_fc_send_flg = 1;
		g_2_4.intv_sleep = 0;
    }

    if((g_2_4.sleep_count<RUN_MODE_TIMEOUT)&&(g_2_4.work_mode == IDEL_MODE)) // switch to  RUN_MODE
    {
        g_2_4.work_mode = RUN_MODE;
		
		app_aotimer_init(AOTIMER0_IDX, ( 256+7 )* 1000);
        //Init_Timer(0,256+7);  //8ms
    }

    if(g_2_4.func_key_index)
    {
        if(g_2_4.sleep_count > s2tick(180))  // 180 second
        {
            g_2_4.search_mode = SLEEP_MODE;
        }
    }
    else if (g_2_4.search_mode == BREAK_MODE)
    {
        if(g_2_4.sleep_count > s2tick(10))  // 10 second
        {
            g_2_4.search_mode = SLEEP_MODE;
        }
    }
    else
    {
        if(g_2_4.sleep_count > s2tick(600))  // 600 second
        {
            g_2_4.search_mode = SLEEP_MODE;
            uart_printf("do sleep\n");
        }
    }

    if(g_2_4.search_mode == SLEEP_MODE)
    {
        //void deepsleep_gpio_wkup(void);
        deepsleep_gpio_wkup();

        xc_aotimer_stop(AOTIMER0_IDX);
        SysTick->CTRL = 0;               //close systick
        for(uint8_t IRQn_Num = 0; IRQn_Num <= 0x1F; IRQn_Num++)//close All Interrupt
        {
            NVIC_DisableIRQ((IRQn_Type)IRQn_Num);
        }
        g_2_4_sleep();

        //system reset  by the watchdog
        wdt_reset_system();
		//system reset  by the watchdog
    }
}


void  init_ram(void)
{
    g_2_4.sleep_count = 0;
    g_2_4.work_mode = RUN_MODE;
    g_2_4.search_mode = NORMAL_MODE;
    g_2_4.func_key_index = 0;
    g_2_4.nack_cnt = 0;
}

__RAM_CODE void g_2_4_sleep(void)
{


//    *GPADC_RF_CTL &= ~(1<<0);
//    *GPADC_RF_CTL |=  1;

//    // set bit
//#define setbit(x,y) ((x) |= (1<<(y)))
//#define clrbit(x,y) ((x) &= ~(1<<(y)))

//#define SPI_CTL setbit(*(uint32_t volatile*)(0x40000000+0x130),0)
//#define AHB_CTL clrbit(*(uint32_t volatile*)(0x40000000+0x130),0)


//    for(int i=0; i<matrix.col_qty; i++) //输入上拉
//    {
//        fix_gpio_direction_input(matrix.col_table[i],0);
//        __write_hw_reg32((GPIO_DEBOUNCE0 + ((matrix.col_table[i])>>4)), ((0x10000)<<((matrix.col_table[i])&0x0F)));//关闭去毛刺
//    }
//    for(int i=0; i<0x455; i++);

//    __write_hw_reg32(CPR_SLP_CTL, 0x00);
//    __write_hw_reg32(CPR_SYS_TIME, ((5<<12) | 64));
//    //__write_hw_reg32(CFG_TOP,0);
////    *CFG_TOP = *CFG_TOP &(~(1<<1));
//    //__write_hw_reg32(CPR_SLP_PD_MASK,0);
////for(int i=0; i<0x4550; i++);
//    //uart_printf("CFG_TOP:%x\n",*CFG_TOP); //while(1);
//    //wfi sleep
//    ble_soft_sleep(111);
//    __enable_irq();  //__DSB();__ISB();
////    *CFG_TOP = *CFG_TOP |(1<<1);
}




/**
 * @brief       Rf 2.4g Initialization
 * @param       void
 *
 * @retval      void
 */
void touch_keyboard_rf24g_init(void)
{
    /* Rf modem init*/
    rf24g_modem_init();
    
    /* Set up 2.4G RF modem*/
    rf24g_config();
    
    /* Set up crystal oscillator capacitor array */
    freq_ctune(XINCX_2_4G_CRY_CPT_ARRAY);
    
    /* Set up dynamic load */ 
    set_rf_dynpd(XINCX_2_4G_DYNPD);
    
    /* Set retransmission delay and retransmission frequency */
    set_rf_retr(XINCX_2_4G_RETRANS_CNT, XINCX_2_4G_RETRANS_DELAY);
    /* Set address width */
    set_rf_tx_addr_width(XINCX_RF_TX_ADDR_WIDTH);
    /* Set PTX address */
    set_rf_txaddr(XC_24G_TX_ADDR_L_VAL, XC_24G_TX_ADDR_H_VAL);
    /* Set PRX address */
    set_rf_pipe0_rxaddr(XC_24G_RX_ADDR_L_VAL, XC_24G_RX_ADDR_H_VAL);
    /* Set transfer rate */
    set_rf_DR(XINCX_RF_TRANS_RATE);
    /* Set CRC */
    set_rf_crc(XINCX_RF_CRC_ENABLE, XINCX_2_4G_CRC_BIT);
    /* Set data frame format */
    set_rf_feature(XINCX_2_4G_LONG_PLD, XINCX_2_4G_FEC, XINCX_2_4G_WHITEN,
                   XINCX_2_4G_DPL, XINCX_2_4G_ACK_PAY, XINCX_2_4G_DYN_ACK);
    /* Set Payload */
    set_rf_pipe_rx_payLen(BUFF_24G_LENGTH, BUFF_24G_LENGTH, BUFF_24G_LENGTH, BUFF_24G_LENGTH, BUFF_24G_LENGTH,
                          BUFF_24G_LENGTH);
						  
    set_rf_compatility_featue(XINCX_2_4G_GUARD_CFG, XINCX_2_4G_LONG_PLD_TYPE, XINCX_2_4G_PREAMBLE_TYPE,
                              XINCX_2_4G_PREAMBLE_NUM, XINCX_2_4G_CRC_SCOPE_HEADER, XINCX_2_4G_CRC_SCOPE_ADDR);
    /* Set the leading code */
    set_rf_preamble(XINCX_2_4G_PREAMBLE);
    /* Set guard field */
    set_rf_guard_woard(XINCX_2_4G_GUARD);
    /* RC filtering calibration */
    /*Set ack pipe*/
    set_rf_enaa(XINCX_2_4G_PIPE0_ENAA, XINCX_2_4G_PIPE1_ENAA, XINCX_2_4G_PIPE2_ENAA, XINCX_2_4G_PIPE3_ENAA,
                XINCX_2_4G_PIPE4_ENAA, XINCX_2_4G_PIPE5_ENAA);
				
    /* Set mode */
    set_rf_mode(XINCX_RF_MODE);
    /* Set transmission power */
    set_rf_power(0x10);//set_rf_power(XINCX_POWER);
    /* RC filtering calibration */
    rf_rc_calib();

	
	XC_RF_2_4G->PGA_SETTING = 0x2a343e48;
    XC_RF_2_4G->TX_ADDR_H = (XC_RF_2_4G->TX_ADDR_H & ~(0xff << 8))|(0x20<<8);
}








void user_2_4_g_task(void)
{
	DEBUG("%s\n",__func__);
    extern volatile uint8_t  timer0_happen_flag;
    app_aotimer_init(AOTIMER0_IDX, ( 256+7 )* 1000);
	
//	xc_gpio_mux_ctl(GPIO_26,GPIO_Mux0);
//    xc_gpio_fun_sel(GPIO_26,GPIO_Dx);
//	xc_gpio_direction_config(GPIO_26,GPIO_DIR_INPUT);
//	xc_gpio_pull_config(GPIO_26,GPIO_PULLUP);

#if TOUCHPAD_ENABLE
    touchPad_PowerOn();
#endif
    /* rf 2.4g initialization configuration */
    touch_keyboard_rf24g_init();
	
    init_ram();
    load_id_addr();
	
#if (XINCX_RF_TRANS_RATE == RATE_2M)
    /* Set 2M mode register configuration */
    /* Don't move this function interface */
    rf_2M_config();
#endif //(XINCX_RF_TRANS_RATE == RATE_2M)
	CE_CTL_LOW;
    /* Set testing frequency points */
	rf_set_channel(2400+ g_2_4.rf_channel);
	//rf_set_channel(DEFAULT_RF_CHANNEL);
	uart_printf("g_2_4.rf_channel : %d\n",2400+ g_2_4.rf_channel);
//    NVIC_EnableIRQ(RF24G_IRQn);

	if (flash_buff.rf_channel == 0xff)
	{
		uart_printf("pairing\n");
		set_rf_mode(1);
		rf_set_channel(DEFAULT_RF_CHANNEL);
		g_2_4.func_key_index = 1;
	}
	//g_2_4.search_mode = !PAIR_MODE;

	#ifdef DEBUG_LOG
	rf_dump_log();
	#endif

    CE_CTL_HIGH;

	
    memset((void *)g_2_4.system.keyboard, 0, sizeof(g_2_4.system.keyboard));
    memset((void *)g_2_4.system.media, 0, sizeof(g_2_4.system.media));
    memset((void *)g_2_4.system.mouse, 0, sizeof(g_2_4.system.mouse));
    //g_2_4.cur_key_val.mouse[0] = MOUSE_HID_REPORT_ID;


    while(1)
    {
        if(timer0_happen_flag)
        {
            timer0_happen_flag = 0;
//			uart_printf("g_2_4.search_mode: %d\n",g_2_4.search_mode);
//			test_case();
//            test_key_proc();
            //test_switch_2_4g_ble();

            if(g_2_4.func_key_index == 0) //NO KEY PRESS
                rx_ack_data();

            //xc_wdog_feed();
        }

        sleep_proc();
        if(g_2_4.intv_sleep)
            g_2_4_sleep();// __WFI();

		//触摸、按键扫描
		touch_key_check_2_4g();
		//配对、数据发送处理
		touch_keyboard_process_2_4g();
		
    }
}




//================================================TEST FUNCTIONG================================================


//void test_key_proc(void)
//{
//    if (0 == xc_gpio_read_pin(26)) {
//        if(g_2_4.search_mode != PAIR_MODE) {
//            uart_printf("pair key press \r\n");
//            g_2_4.func_key_index = 1;
//        }
//    }

////    if(0 == xc_gpio_read_pin(5)) {
//////        uart_printf("key press \r\n");
////        key_press = true;
////    } else {
////        key_press = false;
////    }
//}


//void test_switch_2_4g_ble(void)
//{
//    void ble_2_4_switch_save_flash(uint8_t switch_mode);
//    //static uint8_t test_loop = 0;
//    static uint8_t key_press = 0;
//    g_2_4.key_touch_send_flg = 0;
//    if(0 == xc_gpio_read_pin(5))
//    {
//        if((0 == key_press))
//        {
//            key_press = 1;
//            if(MODE_2_4G == rf_switch_mode)
//            {
//                rf_switch_mode = MODE_BLE;
//            }
//            else
//            {
//                rf_switch_mode = MODE_2_4G;
//            }

//            ble_2_4_switch_save_flash(rf_switch_mode);

//        }
//    }
//    else
//    {
//        key_press = 0;
//    }
//}



//void test_case(void)
//{
//    static uint8_t test_loop = 0;
//    static uint8_t key_press = 0;
//    uint8_t test_key_value[8] = {0};
//    uint8_t test_mouse_value[5] = {0};
//    g_2_4.key_touch_send_flg = 0;
//    if(0 == xc_gpio_read_pin(5))
//    {
//        if((0 == key_press))
//        {
//            key_press = 1;
//            //test_mouse_value[2]= 40; //-x
//            test_mouse_value[3] = 40;//-x
//            test_mouse_value[4] = 40; //y
//            hids_device_send_touch_report(MOUSE_INPUT_REPORT_VAL, test_mouse_value, sizeof(test_mouse_value));
//            uart_printf("key_press\n");
//        }
//    }
//    else
//    {
//        key_press = 0;
//    }

//    if(test_loop++>= 100)
//    {
//        test_loop = 0;
//        test_key_value[2]= 0;
//        hids_device_send_input_report(KEYBOARD_INPUT_REPORT_VAL, test_key_value, sizeof(test_key_value));
//        // uart_printf("loop\n");
//    }
//}

#if 0
void rf_first_communication_rsp(uint8_t *buf,uint16_t len)
{
    uint32_t addr_l = 0;
    uint8_t addr_h = 0;

    uart_printf("cfp,rf rsp\r\n");
    if ((len == BUFF_24G_LENGTH) &&
            (buf[0] == 0xa5) &&
            (buf[1] == 0xc3)) {
        g_2_4.RX0_Address[0] = buf[2];
        g_2_4.RX0_Address[1] = buf[3];
        g_2_4.RX0_Address[2] = buf[4];
        g_2_4.RX0_Address[3] = buf[5];
        g_2_4.RX0_Address[4] = PROJECT_ID;
        g_2_4.rf_channel = buf[6];


        g_2_4.rf_channel_updated = 1;
        MakeFreCh();
        g_2_4.search_mode = NORMAL_MODE;
        //save_id_addr();
        g_2_4_piar_save_flash();
    }
}

void rf_received_data_handler(uint8_t *buf,uint16_t len)
{
    rf_first_communication_rsp(buf,len);
}
#endif

#endif //KEYBOARD_MODE_2_4G_EN


