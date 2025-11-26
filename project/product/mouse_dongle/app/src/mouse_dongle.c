/*!
 * \file      mouse_dongle.c
 *
 * \brief     Target mouse dongle implementation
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
#include "mouse_dongle.h"
#include "usb_device.h"
#include "usbd_hid_mouse.h"
#include "usbd_hid_keyboard.h"
#include "usbd_hid_custom.h"
#include "lwrb.h"
/*------------------------------------------------------------------------------------
                                             Macros
 -------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------
                                         Global Variables
 -------------------------------------------------------------------------------------*/
USBD_HandleTypeDef *pdev = &hUsbDeviceFS;

lwrb_t mouse_sensor_data;
volatile uint8_t mouse_sensor_buff[256+1];
uint8_t usb_ep1_send_buff[HID_MOUSE_EPIN_SIZE];

uint8_t usb_ep2_send_buffer[HID_KEYBOARD_EPIN_SIZE];

uint8_t usb_ep3_send_buffer[HID_CONSUMER_EPIN_SIZE];

uint8_t macro_keyboard_data[8] = {0};

static uint8_t byt_rf_back_flag = 0;
static byt_rf_ack_payload_t rf_ack_payload = {0};

volatile uint8_t usb_ep1_loop_flag = true;
const uint8_t rf_data_channel_group[MAX_FREQ_POINT][MAX_FREQ_GROUP] = 
{
    {81, 82, 83, 84, 85, 86, 87, 88, 89}, 
    {90, 91, 92, 93, 94, 95, 97, 98, 99},
	{61, 62, 63, 64, 65, 66, 67, 68, 69}, 	//xxs add
    {10, 11, 12, 13, 14, 15, 17, 18, 19},
};

uint8_t rf_data_channel[MAX_FREQ_POINT] = {72, 26, 40, 66};	//{99, 99}; xxs modi
uint8_t rf_hopping_times_cnt = 0;
uint8_t rf_pair_status = RF_STATUS_PAIRING;
/*------------------------------------------------------------------------------------
                                            Functions
 -------------------------------------------------------------------------------------*/

void app_hopping_time_init()
{
    uint32_t us = 1000;
    Timer_InitCfg_t timer_cfg;

    timer_cfg.timer_src_clk = TIMER_CLK_SRC_32K;
    timer_cfg.timer_div_clk = TIMER_DIV_CLK_32000Hz;
    timer_cfg.timer_mode = TIMER_MODE_CYCLE;

    xc_timer_init(TIMER1_IDX, &timer_cfg);
    xc_timer_set_value(TIMER1_IDX, us);
    xc_timer_start(TIMER1_IDX);
}

void app_dongle_init(void)
{
    lwrb_init(&mouse_sensor_data, (void*)mouse_sensor_buff, sizeof(mouse_sensor_buff));
    app_hopping_time_init();
}

void rf_24g_channel_set(uint8_t channel)
{
    rf_set_channel((channel+2400));
}

void usb_ep1_loop_flag_set(uint8_t val)
{
    usb_ep1_loop_flag = val;
}

uint8_t usb_ep1_loop_flag_get(void)
{
    return usb_ep1_loop_flag;
}

static void byt_mouse_wired_macro_sned_key(uint8_t macro_act0, uint8_t macro_act3)
{	
	//DEBUG("%02x, %02x\r\n", macro_act0, macro_act3);
	
	if((macro_act0==0) && (macro_act3==0))
	{
		memset(macro_keyboard_data, 0, 8);
		USBD_HID_Keyboard_FirstSendReport(&hUsbDeviceFS, macro_keyboard_data, 8);
	}
	
	if(!(macro_act0 & 0x80)){     			//bit7=0 pressed
		if((macro_act0 & 0x70) == 0x10)		// bit6 bit5 bit4 = 001 modify key
		{
			macro_keyboard_data[0] |= 1 << (macro_act3 & 0x07);
			//send usb data
			USBD_HID_Keyboard_FirstSendReport(&hUsbDeviceFS, macro_keyboard_data, 8);
		}
		else if((macro_act0 & 0x70) == 0x00)	//bit6 bit5 bit4 = 000 HID key
		{
			 for(int i =2; i<8; i++){
				if(macro_keyboard_data[i] == 0){
					macro_keyboard_data[i] = macro_act3;
					//send usb data
					USBD_HID_Keyboard_FirstSendReport(&hUsbDeviceFS, macro_keyboard_data, 8);
					return;
				 }
			}
		}
	}else{															//bit7=1 released
		if((macro_act0 & 0x70) == 0x10)		// bit6 bit5 bit4 = 001 modify key
		{
			macro_keyboard_data[0] &= ~(1 << (macro_act3 & 0x07));
			//send usb data
			USBD_HID_Keyboard_FirstSendReport(&hUsbDeviceFS, macro_keyboard_data, 8);
		}
		else if((macro_act0 & 0x70) == 0x00)	//bit6 bit5 bit4 = 000 HID key
		{
			for(int i =2; i<8; i++){
				if(macro_keyboard_data[i] == macro_act3){
					macro_keyboard_data[i] = 0;
					//send usb data
					USBD_HID_Keyboard_FirstSendReport(&hUsbDeviceFS, macro_keyboard_data, 8);
					return;
				}
			}
		}
	}
}

uint8_t usb_ep1_loop_send_data()
{
    if(pdev->dev_state != USBD_STATE_CONFIGURED){
        lwrb_reset(&mouse_sensor_data);
        return 0;
    }
    if(usb_ep1_loop_flag_get()){

        if((lwrb_get_full(&mouse_sensor_data)!=0) && (lwrb_get_full(&mouse_sensor_data)%MOUSE_DATA_SIZE)==0){

            uint8_t class_id;
            uint8_t ep_id = HID_MOUSE_EPIN_ADDR & 0xF;
            extern uint8_t USBD_CMPSIT_GetClassID_ByAdd(USBD_HandleTypeDef *pdev, uint8_t ep_add, uint8_t ep_type);
            class_id = USBD_CMPSIT_GetClassID_ByAdd(pdev, HID_MOUSE_EPIN_ADDR, USBD_EP_TYPE_INTR);
            USBD_HID_Mouse_HandleTypeDef *hhid = (USBD_HID_Mouse_HandleTypeDef *)pdev->pClassDataCmsit[class_id];

            if (hhid == NULL)
            {
                return (uint8_t)USBD_FAIL;
            }

            PCD_HandleTypeDef *pcd = (PCD_HandleTypeDef *)(pdev->pData);
            uint32_t USBx_BASE = (uint32_t)(PCD_HandleTypeDef *)pcd->Instance;

            if (pdev->dev_state == USBD_STATE_CONFIGURED)
            {
                if (hhid->state == MOUSE_HID_IDLE)
                {
                    if (USBx_INEP(ep_id)->DIEPINT & (1 << 4))
                    {
                        
                        lwrb_read(&mouse_sensor_data, usb_ep1_send_buff, MOUSE_DATA_SIZE);
                        //DEBUG("* %d,%d,%d,%d\n",usb_ep1_send_buff[0],usb_ep1_send_buff[1],usb_ep1_send_buff[2],usb_ep1_send_buff[3]);
						if(usb_ep1_send_buff[0] == MOUSE_KEYBOARD_ID)
						{
							usb_ep2_send_buffer[0] = usb_ep1_send_buff[1];
							usb_ep2_send_buffer[1] = 0;
							usb_ep2_send_buffer[2] = usb_ep1_send_buff[2];
							usb_ep2_send_buffer[3] = usb_ep1_send_buff[3];
							memset(&usb_ep2_send_buffer[4], 0, 4);
							USBD_HID_Keyboard_FirstSendReport(pdev, usb_ep2_send_buffer, HID_KEYBOARD_EPIN_SIZE);
							//DEBUG("L");
						}
						else if(usb_ep1_send_buff[0] == MOUSE_CONSUMER_ID)
						{
							usb_ep3_send_buffer[0] = usb_ep1_send_buff[1];
							usb_ep3_send_buffer[1] = usb_ep1_send_buff[2];
							usb_ep3_send_buffer[2] = usb_ep1_send_buff[3];
							USBD_HID_Custom_SendReport(pdev, usb_ep3_send_buffer, HID_CONSUMER_EPIN_SIZE);
						}
						else if(usb_ep1_send_buff[0] == MOUSE_MACRO_DATA_ID)
						{
							if(usb_ep1_send_buff[1] == 0x03)
							{
								byt_mouse_wired_macro_sned_key(usb_ep1_send_buff[2], usb_ep1_send_buff[3]);
							}
						}
						else if(usb_ep1_send_buff[0] == MOUSE_EMPTY_ID)
						{
							// empty data
						}
						else
						{
							USBx_INEP(ep_id)->DIEPINT |= (1 << 4);
							hhid->state = MOUSE_HID_BUSY;

							usb_ep1_loop_flag_set(false);
							#if defined(ENABLE_DEBUG_IO)
							debug_io_level_set(GPIO_2, 1);
							debug_io_level_set(GPIO_2, 0);
							#endif
							__disable_irq();
							(void)USBD_LL_Transmit(pdev, HID_MOUSE_EPIN_ADDR, usb_ep1_send_buff, HID_MOUSE_EPIN_SIZE);
							__enable_irq();
						}
                    }
                }
            }
        }
    }
    return (uint8_t)USBD_OK;
}

void GetPointerData(uint8_t *pbuf)
{
    static int32_t move_cnt = 0;
    static uint8_t step_x_y = 0;
    static int8_t x = 0, y = 0;
    static uint16_t cnt = 0;
    const uint8_t cursor_step = 2;
    const uint8_t cursor_width = 200;

    move_cnt++;
    if (move_cnt > cursor_width) {
        step_x_y++;
        step_x_y = step_x_y % 4;
        move_cnt = 0;
    }
    switch (step_x_y) {
    case 0: {
        y = 0;
        x = cursor_step;

    } break;

    case 1: {
        x = 0;
        y = cursor_step;

    } break;

    case 2: {

        y = 0;
        x = (int8_t)(-cursor_step);

    } break;

    case 3: {
        x = 0;
        y = (int8_t)(-cursor_step);

    } break;
    }
    cnt++;
    pbuf[0] = 0; // 1;
    if (cnt > 1000) {
        pbuf[0] = 16; // 17;
        cnt     = 0;
    }

    pbuf[1] = x;
    pbuf[2] = y;
    pbuf[3] = 0;
}

void app_usb_mouse_send_data_start()
{
#if MOUSE_SIMULATING_DATA
    uint8_t mouse_data[4] = {0};
    GetPointerData(mouse_data);
    USBD_LL_Transmit(pdev, HID_MOUSE_EPIN_ADDR, mouse_data, HID_MOUSE_EPIN_SIZE);
    
#else
    if((lwrb_get_full(&mouse_sensor_data)!=0) && (lwrb_get_full(&mouse_sensor_data)%4)==0)
    {
        #if defined(ENABLE_DEBUG_IO)
        debug_io_level_set(GPIO_3, 1);
        debug_io_level_set(GPIO_3, 0);
        #endif
        lwrb_read(&mouse_sensor_data, usb_ep1_send_buff, 4);
		if(usb_ep1_send_buff[0] == 0x80)
		{
			usb_ep2_send_buffer[0] = usb_ep1_send_buff[1];
			usb_ep2_send_buffer[1] = 0;
			usb_ep2_send_buffer[2] = usb_ep1_send_buff[2];
			usb_ep2_send_buffer[3] = usb_ep1_send_buff[3];
			memset(&usb_ep2_send_buffer[4], 0, 4);
			USBD_HID_Keyboard_FirstSendReport(pdev, usb_ep2_send_buffer, HID_KEYBOARD_EPIN_SIZE);
			//DEBUG("I");
		}
		else
		{
			(void)USBD_LL_Transmit(pdev, HID_MOUSE_EPIN_ADDR, usb_ep1_send_buff, HID_MOUSE_EPIN_SIZE);
		}
    }
    else
    {
        #if defined(ENABLE_DEBUG_IO)
        debug_io_level_set(GPIO_6, 1);
        debug_io_level_set(GPIO_6, 0);
        #endif
        usb_ep1_loop_flag_set(true);
    }
#endif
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
    DEBUG("RX_ADDR_P0:    0x%02x %08x\r\n", 0xFF & (XC_RF_2_4G->RX_ADDR_P0_H), XC_RF_2_4G->RX_ADDR_P0_L);
    DEBUG("RX_ADDR_P1:    0x%02x %08x\r\n", 0xFF & (XC_RF_2_4G->RX_ADDR_P1_H), XC_RF_2_4G->RX_ADDR_P1_L);
    DEBUG("RX_ADDR_P2TOP5:0x%08x\r\n", XC_RF_2_4G->RX_ADDR_P2TOP5);
    DEBUG("BER_RESULT:    0x%08x%08x\r\n", XC_RF_2_4G->BER_ERR_CNT, XC_RF_2_4G->BER_RECV_CNT);
    DEBUG("AGC_SETTING:   0x%08x\r\n", XC_RF_2_4G->AGC_SETTING);
    DEBUG("PGA_SETTING:   0x%02x %08x\r\n", ((XC_RF_2_4G->TX_ADDR_H) & 0xFF00) >> 8, XC_RF_2_4G->PGA_SETTING);
    DEBUG("TX_ADDR:       0x%02x %08x\r\n", ((XC_RF_2_4G->TX_ADDR_H) & 0xFF), XC_RF_2_4G->TX_ADDR_L);
    DEBUG("RX_PW_PX:      0x%04x %08x\r\n", 0xFFFF & (XC_RF_2_4G->RX_PW_Px_H), XC_RF_2_4G->RX_PW_Px_L);
    DEBUG("STATUS_FIFO:   0x%08x\r\n", XC_RF_2_4G->STATUS_FIFO);
    DEBUG("RSSIREC:       0x%08x\r\n", XC_RF_2_4G->RSSIREC);
    DEBUG("TXPROC_CFG:    0x%08x\r\n", XC_RF_2_4G->TXPROC_CFG);
    DEBUG("RXPROC_CFG:    0x%02x %08x\r\n", 0xFF & (XC_RF_2_4G->RXPROC_CFG_H), XC_RF_2_4G->RXPROC_CFG_L);
    DEBUG("DYNPD:         0x%08x\r\n", XC_RF_2_4G->DYNPD);
    DEBUG("FEATURE:       0x%08x\r\n", XC_RF_2_4G->FEATURE);
    DEBUG("PGA_SETTING_H: 0x%08x\r\n", XC_RF_2_4G->TX_ADDR_H);
    DEBUG("TX_POWER:      0x%08x\r\n", (XC_BT_RF->ana21_reg_l >> 6) & 0x3f);
    DEBUG("ana11_reg_l:   0x%08x\r\n", XC_BT_RF->ana11_reg_l);
    DEBUG("***********************************************\n");
    DEBUG("\r\n");
}


/**
 * @brief       RF ack payload fill in tx fifo
 * @param       uint8_t * - ack_buff
 * @param       uint8_t - buff_len
 * @retval      void
 */
void rf_2_4g_ackpayload_tx_fifo(uint8_t *ack_payload, uint8_t len)
{
    for (uint8_t i = 0; i < RF_SEND_CMD_CNT; i++)
        XC_RF_2_4G->CMD_CFG = CMD_DONE | W_ACK_PLOAD;

    for (uint8_t i = 0; i < len; i++) {
        XC_RF_2_4G->TX_FIFO_DATA = ack_payload[i];
    }
}

void rf_ackpayload_tx_fifo(uint8_t *ack_payload, uint8_t len)
{
	for (uint8_t i = 0; i < len; i++) {
        XC_RF_2_4G->TX_FIFO_DATA = ack_payload[i];
    }
}


/**
 ****************************************************************************************
 * @brief
 *
 * @param[in]
 * @param[in]
 ****************************************************************************************
 */
void app_rf_init(void)
{
    /* rf 2.4g initialization configuration */
    rf24g_init();

    /* Set testing frequency points */
    rf_set_channel(XINCX_2_4G_CHANNEL);

#if (XINCX_RF_TRANS_RATE == RATE_2M)
    /* Set 2M mode register configuration */
    /* Don't move this function interface */
    rf_2M_config();
#endif //(XINCX_RF_TRANS_RATE == RATE_2M)

    uint8_t buff[5] = {0x01, 0x02, 0x03, 0x04, 0x05};
    rf_2_4g_ackpayload_tx_fifo(buff, 5);

#if (1 == XINCX_RF_NVIC_MODE)
//    NVIC_EnableIRQ((IRQn_Type)RF24G_IRQn);
#endif

    CE_CTL_HIGH;

#ifdef DEBUG_ENABLE
    /* Register information printing */
    rf24g_dump_log();
#endif // DEBUG_ENABLE
    
    rf_24g_channel_set(rf_data_channel[0]);
}



void rf_24g_is_paired()
{

}

void rf_24g_hopping_timer_callback(void)
{
    uint8_t data_channel_index = 0;
    rf_hopping_times_cnt = (rf_hopping_times_cnt+1)%5;
    if(rf_hopping_times_cnt == 0)
    {
        data_channel_index = (data_channel_index+1)%sizeof(rf_data_channel);
        rf_24g_channel_set(rf_data_channel[data_channel_index]);
    }
}

void rf_24g_hopping_timer_cnt_clear(void)
{
    rf_hopping_times_cnt = 0;
}

void timer1_callback(void *context)
{
	static uint32_t t1_counter = 0;
	
    rf_24g_hopping_timer_callback();
	
	if(++t1_counter >= 10000){		//about 10s
		t1_counter = 0;
		byt_rf_back_flag = 1;
	}
}

void app_rf_24g_data_process(uint8_t *p_data, uint8_t len)
{
    static uint8_t rx_data_sn = 0;

    if(rx_data_sn != p_data[0])
    {
        rx_data_sn = p_data[0];

        lwrb_write(&mouse_sensor_data, &p_data[1], 4);	//'4' will change to 'len'
    }

    rf_24g_hopping_timer_cnt_clear();
}

void app_rf_24g_poll_event(void)
{
	static uint8_t data_cnt = 0;
	
    uint8_t rf_rx_len = 0;
    uint8_t rf_rx_buf[255];

    if ((XC_RF_2_4G->STATUS) & MASK_RX_DR)
    {
        /* Entering standby mode */
        CE_CTL_LOW;
        rf_rx_len = rf_rx_packet(rf_rx_buf);
        
        if (rf_rx_len != 0)
        {
			if(byt_rf_back_flag){
				rf_ack_payload.data[0] = ++data_cnt;
				rf_ack_payload.data[1] = ++data_cnt;
				rf_ack_payload.data[2] = ++data_cnt;
				rf_ack_payload.data[3] = ++data_cnt;
				rf_ack_payload.data[4] = ++data_cnt;
				rf_ack_payload.len = 5;
				rf_2_4g_ackpayload_tx_fifo(rf_ack_payload.data, rf_ack_payload.len);
				//rf_ackpayload_tx_fifo(rf_ack_payload.data, rf_ack_payload.len);
				byt_rf_back_flag = 0;
			}
            app_rf_24g_data_process(rf_rx_buf, rf_rx_len);
        }
		/* Entering the receiver */
		CE_CTL_HIGH;
    }
}

void app_dongle_sched(void)
{
#if MOUSE_SIMULATING_DATA
    USBD_HID_Mouse_HandleTypeDef *hhid = (USBD_HID_Mouse_HandleTypeDef *)pdev->pClassData;
    if (pdev->dev_state == USBD_STATE_CONFIGURED) {
        if (hhid->state == MOUSE_HID_IDLE) {
            uint8_t mouse_data[4] = {0};
            GetPointerData(mouse_data);
            hhid->state = MOUSE_HID_BUSY;

            (void)USBD_LL_Transmit(pdev, HID_MOUSE_EPIN_ADDR, mouse_data, HID_MOUSE_EPIN_SIZE);
            while(1);
        }
    }
#else
    
#endif
}

void app_usb_poll_event(void)
{
    usb_ep1_loop_send_data();
}
