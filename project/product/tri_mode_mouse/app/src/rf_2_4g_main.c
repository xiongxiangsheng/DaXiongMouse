/*!
 * \file      rf_2_4g_main.c
 *
 * \brief     Target main of rf2.4g application implementation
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

/*-----------------------------------------------------------------------------------
                                INCLUDE HEADE FILES
 ------------------------------------------------------------------------------------*/
#include "rf_2_4g_main.h"
#include "xc6xxx.h"
#include "xc6xxx_rf_2_4g.h"
#include "rwip.h"
#include "usb_main.h"
#include "xc_drv_fmc_spi.h"
#include "sleep.h"
#include "usb_main.h"
#include "byt_mouse_adc.h"

/*------------------------------------------------------------------------------------
                                    Global Variables
 -------------------------------------------------------------------------------------*/
eMouse_RF24_Mode mouse_rf2_4g_mode = MOUSE_RF24_SEND_DATA; //MOUSE_RF24_HAND_SHAKE;
uint8_t rf_data_channel[MAX_FREQ_POINT] = {72, 26, 40, 66};	//{99, }; xxs modi
const uint8_t rf_data_channel_group[MAX_FREQ_POINT][MAX_FREQ_GROUP] = 
{
    {81, 82, 83, 84, 85, 86, 87, 88, 89},
    {90, 91, 92, 93, 94, 95, 97, 98, 99},
	{61, 62, 63, 64, 65, 66, 67, 68, 69}, 	//xxs add
    {10, 11, 12, 13, 14, 15, 17, 18, 19},
};
volatile uint8_t btn_sche_cnt = 0;

volatile uint32_t scheduler_tick = 0;
volatile uint32_t delayMs1=0, delayMs2=0, delayMs3=0, delayMs4=0, delayMs5=0;
/*------------------------------------------------------------------------------------
                                    Func Prototype
 -------------------------------------------------------------------------------------*/
void rf_2_4g_sleep(void);

/*------------------------------------------------------------------------------------
                                    Functions
 -------------------------------------------------------------------------------------*/
uint32_t millis(void)
{
    return scheduler_tick;
}

void system_deepsleep_cfg()
{
    #if (USE_XIP!=1)
    cprao_aon_puctrl1_set(0xf);
    #endif 
    cprao_aon_sys_time_set((RST_READY_TIME<<12) | (OSC32_STABLE_TIME));
    xc_pwr_pd_deepsleep_set(); 
    delay_us(100);    
    xc_pwr_sleepsrc_mask_set(0x1e001e);
    xc_pwr_osc_off();
}

void system_deepsleep_init()
{
    uint32_t wake_it_src;
    #if (USE_XIP == 1) 
    xc_fmc_spi_init_oprt();
    #endif
    xc_mouse_gpio_sleep_config();  

    wake_it_src = GPIO_IRQn_WAKE| RTC_IRQn_WAKE ;
    xc_pwr_wake_it_set(wake_it_src);	
}

void rf_24g_channel_set(uint8_t channel)
{
    rf_set_channel((channel+2400));
}

void rf24g_dump_log(void)
{
    DEBUG("***************** 2.4G Param ******************\r\n");
    DEBUG("CFG_TOP:       0x%08x\r\n", XC_RF_2_4G->CFG_TOP);
    DEBUG("EN_AA:         0x%08x\r\n", XC_RF_2_4G->EN_AA);
    DEBUG("EN_RXADDR:     0x%08x\r\n", XC_RF_2_4G->EN_RXADDR);
    DEBUG("SETUP_AW:      0x%08x\r\n", XC_RF_2_4G->SETUP_AW);
    DEBUG("SETUP_RETR:    0x%08x\r\n", XC_RF_2_4G->SETUP_RETR);
    DEBUG("RF_CH:         0x%08x\r\n", XC_RF_2_4G->RF_CH);
    DEBUG("SETUP_RF:      0x%08x\r\n", XC_RF_2_4G->SETUP_RF);
    DEBUG("STATUS:        0x%08x\r\n", XC_RF_2_4G->STATUS);
    DEBUG("OBSERVE_TX:    0x%08x\r\n", XC_RF_2_4G->OBSERVE_TX);
    DEBUG("RSSI:          0x%08x\r\n", XC_RF_2_4G->RSSI);
    DEBUG("RX_ADDR_P0:    0x%02x %08x\r\n", 0xFF & (XC_RF_2_4G->RX_ADDR_P0_H),
            XC_RF_2_4G->RX_ADDR_P0_L);
    DEBUG("RX_ADDR_P1:    0x%02x %08x\r\n", 0xFF & (XC_RF_2_4G->RX_ADDR_P1_H),
            XC_RF_2_4G->RX_ADDR_P1_L);
    DEBUG("RX_ADDR_P2TOP5:0x%08x\r\n", XC_RF_2_4G->RX_ADDR_P2TOP5);
    DEBUG("BER_RESULT:    0x%08x%08x\r\n", XC_RF_2_4G->BER_ERR_CNT,
            XC_RF_2_4G->BER_RECV_CNT);
    DEBUG("AGC_SETTING:   0x%08x\r\n", XC_RF_2_4G->AGC_SETTING);
    DEBUG("PGA_SETTING:   0x%02x %08x\r\n",
            ((XC_RF_2_4G->TX_ADDR_H) & 0xFF00) >> 8, XC_RF_2_4G->PGA_SETTING);
    DEBUG("TX_ADDR:       0x%02x %08x\r\n", ((XC_RF_2_4G->TX_ADDR_H) & 0xFF),
            XC_RF_2_4G->TX_ADDR_L);
    DEBUG("RX_PW_PX:      0x%04x %08x\r\n", 0xFFFF & (XC_RF_2_4G->RX_PW_Px_H),
            XC_RF_2_4G->RX_PW_Px_L);
    DEBUG("STATUS_FIFO:   0x%08x\r\n", XC_RF_2_4G->STATUS_FIFO);
    DEBUG("RSSIREC:       0x%08x\r\n", XC_RF_2_4G->RSSIREC);
    DEBUG("TXPROC_CFG:    0x%08x\r\n", XC_RF_2_4G->TXPROC_CFG);
    DEBUG("RXPROC_CFG:    0x%02x %08x\r\n", 0xFF & (XC_RF_2_4G->RXPROC_CFG_H),
            XC_RF_2_4G->RXPROC_CFG_L);
    DEBUG("DYNPD:         0x%08x\r\n", XC_RF_2_4G->DYNPD);
    DEBUG("FEATURE:       0x%08x\r\n", XC_RF_2_4G->FEATURE);
    DEBUG("PGA_SETTING_H: 0x%08x\r\n", XC_RF_2_4G->TX_ADDR_H);
    DEBUG("TX_POWER:      0x%08x\r\n", (XC_BT_RF->ana21_reg_l >> 6) & 0x3f);
    DEBUG("ana11_reg_l:   0x%08x\r\n", XC_BT_RF->ana11_reg_l);
    DEBUG("***********************************************\r\n");
    DEBUG("\r\n");
}

void app_rf_24g_init(void)
{
    rf24g_init( );

#if (XINCX_RF_TRANS_RATE == RATE_2M)
    /* Set 2M mode register configuration */
    /* Don't move this function interface */
    rf_2M_config();
#endif //(XINCX_RF_TRANS_RATE == RATE_2M)
    set_rf_channel(XINCX_2_4G_CHANNEL);
    rf_24g_channel_set(rf_data_channel[0]);
    rf24g_dump_log( );
}

/**
 * @brief       RF ack recv event
 * @param       uint8_t * - ack_buff
 * @param       uint8_t - buff_len
 * @retval      void
 */
uint8_t rf_recv_ackpayload_event(uint8_t *tx_recv_ack_buff)
{
    uint8_t ack_len     = XC_RF_2_4G->RX_FIFO_LEN & 0xff;
    if (ack_len) {
        rf_wr_cmd(R_RX_PLOAD);

        for (uint8_t i = 0; i < ack_len; i++) {
            tx_recv_ack_buff[i] = XC_RF_2_4G->RX_FIFO_DATA;
        }
    }

    rf_wr_cmd(FLUSH_RX);
    XC_RF_2_4G->STATUS  = MASK_RX_DR;

    return ack_len;
}

void rf_24g_poll_event(void)
{
    static uint8_t rf_tx_data[32];
    static uint8_t rf_rx_data[32];
    uint8_t ack_status = TX_DATA_INVALID;
    static uint8_t rf_tx_len = 5;
    static uint8_t rf_rx_len;
    static uint16_t rf_tx_repeat_cnt = 0;
    static uint8_t channel_hopping_idx = 0;
    static uint8_t rf_tx_over = true;
    static uint8_t sn_idx = 0;

    if(rf_tx_over == true) {
        if((lwrb_get_full(&mouse_sensor_data)!=0) && (lwrb_get_full(&mouse_sensor_data)%MOUSE_DATA_SIZE)==0) {
            rf_tx_over = false;
            rf_tx_repeat_cnt = MAX_FREQ_POINT*5;
        }
    }

    if(rf_tx_over == false) {
        rf_tx_data[0] = sn_idx++;
        lwrb_read(&mouse_sensor_data, &rf_tx_data[1], rf_tx_len);
        
		XC_RF_2_4G->CFG_TOP &= ~(1<<1);
        XC_RF_2_4G->CFG_TOP |= (1<<1);
        ack_status = rf_tx_event(rf_tx_data, rf_tx_len);
//        DEBUG("*%d,%d,%d,%d,%d\r\n",rf_tx_data[0],rf_tx_data[1],rf_tx_data[2],rf_tx_data[3],rf_tx_data[4]);
        if(ack_status == TX_DATA_OK)
        {
            rf_rx_len = rf_recv_ackpayload_event(rf_rx_data);
            XC_RF_2_4G->STATUS = MASK_ALL_INTER;
            rf_tx_repeat_cnt = 0;
            if(rf_rx_len){
                // todo RF receive data in rf_rx_data[] wait for process xxs expl Rx
				DEBUG("*%d,%d,%d,%d,%d\r\n",rf_rx_data[0],rf_rx_data[1],rf_rx_data[2],rf_rx_data[3],rf_rx_data[4]);
            }
            rf_tx_over = true;
        }
        else
        {
			//DEBUG(".");
            if(rf_tx_repeat_cnt)	//xxs expl FH
            {
                channel_hopping_idx = (channel_hopping_idx+1)%MAX_FREQ_POINT;
                rf_24g_channel_set(rf_data_channel[channel_hopping_idx]);
                rf_tx_repeat_cnt--;
            }
            else
            {
                rf_tx_over = true;
                DEBUG("no ack:%02x\r\n", rf_tx_data[0]);
            }
        }
    }
}

void timer1_callback(void *context)
{
	static uint8_t report_count = 0;
	
	if((btn_sche_cnt == 0)&&(device_mode != DEVICE_MODE_BLE)) {
		mouse_button_schedule( );
	}

	if(btn_sche_cnt < 20) {
		btn_sche_cnt++;
	} else {
		btn_sche_cnt = 0;
	}
	
	extern const uint8_t rate_table[];
	extern uint8_t sle_pack_data_sensor[];
	uint8_t g_report_time = rate_table[sle_pack_data_sensor[9]];
	
	if (report_count < g_report_time) {
        report_count++;
        return;
    }
	report_count = 0;
	timer_flag = true;
    //timer_callback_event( );
}

void timer3_callback(void *context)
{
	scheduler_tick++;
	if(delayMs1) delayMs1--;
	if(delayMs2) delayMs2--;
	if(delayMs3) delayMs3--;
	if(delayMs4) delayMs4--;
	if(delayMs5) delayMs5--;
}

void rf_24g_main(void)
{
    DEBUG("__RF2_4G_MOUSE_MODE__\r\n");
    app_rf_24g_init( );
    xc_timer_start(TIMER1_IDX);
    DEBUG("__RF2_4G_MOUSE_START__\r\n");

    mode_led_driver_init();
    charge_led_driver_init();
    led_driver_set_led(MODE_LED_2P4G, LED_ON);
    set_mouse_sensor_dpi(MOUSE_DPI_LEVER);
	
	extern uint8_t mouse_adc_task_id;
	mouse_adc_task_id = scheduler_register(byt_mouse_adc_task, 300000);
	if(mouse_adc_task_id == 0xff)
	{
		DEBUG("adc Scheduler fail\r\n");
	}
	
	xc_timer_start(TIMER3_IDX);
	DEBUG("Timer3 start\r\n");
	
    while(1) 
    {
        xc_wdt_reload();
        if(timer_flag == true) {
            app_mouse_data_callback_event();
            timer_flag = false;
        }

        switch(mouse_rf2_4g_mode) {
            case MOUSE_RF24_HAND_SHAKE: {
                mouse_rf2_4g_mode = MOUSE_RF24_SEND_DATA;
            }
            break;

            case MOUSE_RF24_SEND_DATA: {
                rf_24g_poll_event();
            }
            break;

            case MOUSE_RF24_DEEP_SLEEP: {
                
                sensor_wakeup_io_config();
                delay_us(45);
                mouse_sensor_pwr_down();

                printf("MOUSE_RF24_DEEP_SLEEP\r\n");	

                system_deepsleep_init();
                // PWRKEY Initialization is required after deep sleep wakeup
                xc_pwr_pwrkey_init();
                xc_pwr_pwrkey_deepsleep_wake_config(MOUSE_L_BTN_PIN, DEEP_SLEEP_GPIO_WAKE_LOW_LEVEL);
                xc_pwr_pwrkey_deepsleep_wake_config(MOUSE_R_BTN_PIN, DEEP_SLEEP_GPIO_WAKE_LOW_LEVEL);
                xc_pwr_pwrkey_deepsleep_wake_config(MOUSE_M_BTN_PIN, DEEP_SLEEP_GPIO_WAKE_LOW_LEVEL);
                xc_pwr_pwrkey_deepsleep_wake_config(MOUSE_USB_DETECT_PIN, DEEP_SLEEP_GPIO_WAKE_HIGH_LEVEL);  
                system_deepsleep_cfg();
                sensor_sleep_io_config();

                xc_deep_sleep();
            }
            break;

            default:
            break;
        }
		scheduler_run();
    }
}


__RAM_CODE void rf_2_4g_sleep(void)
{
    cprao_aon_reg1__timer_ao_sleep_clksw__setf(1);
    xc_pwr_opa_volr_off();
    xc_pwr_revddldo_off();
    xc_pwr_pd_lightsleep_set();

    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __disable_irq();
	xc_pwr_sleepsrc_mask_set(0x1e000e);
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __WFI();

    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    xc_pwr_sleepsrc_mask_set(0x1e001e);  
//    xc_pwr_rom_on();
    
    sensor_wakeup_io_config( );
//    xc_gpio_write_pin(GPIO_3, GPIO_PIN_RESET);
    __enable_irq();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();

//    xc_pwr_modem_on();

//    xc_adc_wakeup();
    
}
