/**
 ****************************************************************************************
 *
 * @file arch_main.c
 *
 * @brief Main loop of the application.
 *
 * Copyright (C) RivieraWaves 2009-2015
 *
 *
 ****************************************************************************************
 */


/*
 * INCLUDES
 ****************************************************************************************
 */
 
#include "rwip_config.h" // RW SW configuration
#include "xc_drv_pwr.h"
#if (USE_ROM_FLASH)
#include "xc6xxx_fmc_spi.h"
#endif // (USE_ROM_FLASH)
#include "app_task.h"
#include "rom_port.h"

#if (BLE_TEST_MODE_SUPPORT)
#include "uart.h"      // UART initialization
#endif // (BLE_TEST_MODE_SUPPORT)

#if (BLE_EMB_PRESENT || BT_EMB_PRESENT)
#include "rf.h"        // RF initialization
#endif // BLE_EMB_PRESENT || BT_EMB_PRESENT

#if (PLF_NVDS)
#include "nvds.h"         // NVDS definitions
#endif // PLF_NVDS

#include "xc6xxx.h"
#include "core_cm0.h"
#include "app_mouse.h"
#include "mouse_button.h"
#include "app_hid.h"
#include "sleep.h"
#include "reg_blecore.h"
#include "xc_drv_fmc_spi.h"
#include "ke_timer.h"
#include "ota_protocol.h"
#include "xc6xxx_fmc_spi.h"
/**
 ****************************************************************************************
 * @addtogroup DRIVERS
 * @{
 *
 *
 * ****************************************************************************************
 */

/*
 * DEFINES
 ****************************************************************************************
 */
/// NVDS location in FLASH : 0x000E0000 (896KB (1Mo - 128KB))
#define NVDS_FLASH_ADDRESS          (0x0001F800)//((256-2)*1024)

/// NVDS size in RAM : 0x00010000 (128KB)
#define NVDS_FLASH_SIZE             (0x00000800)

/*
 * GLOBAL VARIABLE DEFINITIONS
 ****************************************************************************************
 */

/*
 * MAIN FUNCTION
 ****************************************************************************************
 */

/**
 ****************************************************************************************
 * @brief RW main function.
 *
 * This function is called right after the booting process has completed.
 *
 * @return status   exit status
 ****************************************************************************************
 */

#define clrbit(x,y) ((x) &= ~(1<<(y)))
#define AHB_CTL clrbit(*(uint32_t volatile*)(0x40000000+0x130),0)
#define _TOSTRING(s) #s
#define TOSTRING(s)  _TOSTRING(s)


uint8_t ble_send_buffer[8]={0,0,0,0,0,0,0,0};
uint16_t time_to_sleep=0;

uint8_t sleep_sch_stop=1;
uint8_t app_sleep_mode=APP_IDLE_SLEEP;
extern void rom_lld_disable_latency(uint8_t conidx);
void rom_lld_enable_latency(uint8_t conidx);

uint8_t latency_status=0;


struct chip_param chip_param;
extern void clock_init(void);
extern void qdec_init(void);

 extern uint8_t ota_flag;
void rc32k_testpin_cfg(void)
{
    printf("rc 32k \r\n");
   GPIO_InitCfg_t gpio_cfg = {0};

    gpio_cfg.Mux            = GPIO_Mux0;
    gpio_cfg.Dir            = GPIO_DIR_OUTPUT;
    gpio_cfg.FunSel         = GPIO_Dx;
    gpio_cfg.Int            = NOT_INT;
    gpio_cfg.Pull           = GPIO_PULLDOWN;
	gpio_cfg.Pin            = 4;
	xc_gpio_init(&gpio_cfg);
	
	xc_gpio_write_pin(4,GPIO_PIN_SET);
	xc_gpio_write_pin(4,GPIO_PIN_RESET);
	
	xc_gpio_write_pin(4,GPIO_PIN_SET);
	xc_gpio_write_pin(4,GPIO_PIN_RESET);
	
	xc_gpio_fun_sel(4, GPIO_Dx);
	xc_gpio_mux_ctl(4, GPIO_Mux3); // en test_pin[0]
    *((uint32_t volatile*)0x40000174)  =   26;
}

int flash_param_get(uint32_t flash_cap,struct chip_param *param_get)
{
    uint8_t page_buf[256];
    __disable_irq();
     xc_fmc_spi_flash_read_page(flash_cap-256,page_buf,FLASH_PAGE_SIZE);
    __enable_irq();
    
    //Data Verification
    if( (*(uint32_t*)(&page_buf[0]) != ~*(uint32_t*)(&page_buf[4])) ||(*(uint32_t*)(&page_buf[8]) != ~*(uint32_t*)(&page_buf[12])) ||(*(uint32_t*)(&page_buf[16]) != ~*(uint32_t*)(&page_buf[20])) || \
           (*(uint32_t*)(&page_buf[24]) != ~*(uint32_t*)(&page_buf[28])) )
    {
        return -1;
    }    
    
    param_get->adc_2v4 = page_buf[2]*0x100 + page_buf[3] ;
    param_get->unique_id[0] = page_buf[10];
    param_get->unique_id[1] = page_buf[11];
    param_get->unique_id[2] = page_buf[18];
    param_get->unique_id[3] = page_buf[19];
    param_get->unique_id[4] = page_buf[26];
    param_get->unique_id[5] = page_buf[27];
    
    param_get->rc16m = page_buf[35];
    
    return 0;
}


int otp_param_get(uint32_t flash_cap,struct chip_param *param_get)
{
    uint8_t page_buf[256];
    __disable_irq();
     xc_fmc_spi_otp_read_page(flash_cap,page_buf,FLASH_PAGE_SIZE);
    __enable_irq();

    //Data Verification
    if( (*(uint32_t*)(&page_buf[0]) != ~*(uint32_t*)(&page_buf[4])) ||(*(uint32_t*)(&page_buf[8]) != ~*(uint32_t*)(&page_buf[12])) ||(*(uint32_t*)(&page_buf[16]) != ~*(uint32_t*)(&page_buf[20])) || \
           (*(uint32_t*)(&page_buf[24]) != ~*(uint32_t*)(&page_buf[28])) )
    {
       return -1;
    }    
    
    param_get->adc_2v4 = page_buf[2]*0x100 + page_buf[3] ;
    param_get->unique_id[0] = page_buf[10];
    param_get->unique_id[1] = page_buf[11];
    param_get->unique_id[2] = page_buf[18];
    param_get->unique_id[3] = page_buf[19];
    param_get->unique_id[4] = page_buf[26];
    param_get->unique_id[5] = page_buf[27];
    
    param_get->rc16m = page_buf[35];
    
    return 0;
}

void flash_init()
{
	
	uint8_t flash_flag =0;
    uint32_t flash_cap;
	
    FMC_SPI_Init_Oprt( );
    FMC_SPI_Flash_WakeUp( );
    
    uint32_t mid = 0;
    FMC_SPI_Flash_RDID((uint8_t*)&mid);
    LOGI("Flash RDID: 0x%08x\r\n", mid);
    
    uint8_t ruid[16];
    FMC_SPI_Flash_RUID(ruid);
    LOGI("Flash RUID11: ");
    for(int i = 0;i < 16;i++)
    {
        LOGI("%02x ", ruid[i]);
    }
    LOGI("\r\n");
		
		flash_flag = (mid >> 16) & 0xff;
		
	switch(flash_flag)
    {
        case FLASH_128K_FLAG:
           flash_cap = 1024 * 128;
        break;
        case FLASH_256K_FLAG:
           flash_cap = 1024 * 256;
        break;
        case FLASH_512K_FLAG:
           flash_cap = 1024 * 512;
        break;
        case FLASH_1M_FLAG:
           flash_cap = 1024 * 1024;
        break;
        case FLASH_2M_FLAG:
           flash_cap = 1024 * 2048;
        break;
    }
		chip_param.valid = true;
		if(-1 != flash_param_get(flash_cap,&chip_param))
		{
		   LOGI("flash_param_get ok\r\n");
		}	
		else
		{
		   LOGI("flash_param_get error\r\n");
			
			 if(-1 != otp_param_get(OTP_PROGRAM_PAGE_1,&chip_param))
		   {
		      LOGI("otp_param_get ok\r\n");
		   }	
		   else
		   {
				  chip_param.valid = false;
		      LOGI("otp_param_get error\r\n");
		   }	
		}	
		nvds_space_init(flash_cap);
		nvds_init( NVDS_FLASH_SIZE);
		
    LOGI("param_get adc_2v4=%x, rc16m=%x,unique_id=",chip_param.adc_2v4,chip_param.rc16m);
    for(int i=0;i<6;i++)LOGI("%02x-",chip_param.unique_id[i]); LOGI("\r\n");
}

void app_uart_init(void)
{
    GPIO_InitCfg_t gpio_cfg = {0};

    gpio_cfg.Mux            = GPIO_Mux0;
    gpio_cfg.Pull           = GPIO_PULLUP;
    gpio_cfg.Int            = NOT_INT;
    gpio_cfg.FunSel         = UART0_TX;

    gpio_cfg.Pin            = GPIO_18;
    gpio_cfg.Dir            = GPIO_DIR_OUTPUT;
    xc_gpio_init(&gpio_cfg);

    gpio_cfg.FunSel = UART0_RX;
    gpio_cfg.Pin    = GPIO_19;
    gpio_cfg.Dir    = GPIO_DIR_INPUT;
    xc_gpio_init(&gpio_cfg);

    UART_InitCfg_t uart_cfg      = {0};

    uart_cfg.Parity              = UART_PARITY_DISABLE;
    uart_cfg.StopBits            = UART_STOP_1_BITS;
    uart_cfg.WordLength          = UART_DATA_8_BITS;
    uart_cfg.BaudRate            = UART_BAUDRATE_115200;
    uart_cfg.HardwareFlowControl = UART_HWFC_DISABLE;

    xc_uart_init(UART0_IDX, &uart_cfg);
}

/* Zero the host global variable. */
void rom_env_host_init()
{
    uint32_t *ptr = (uint32_t *)(0x10000800);
    memset(ptr, 0 ,0x10001300-0x10000800);

    rom_env.stack_printf = printf;
    rom_env.stack_printf("%s %d\r\n", __func__, __LINE__);
}

/* Add a protection field to determine if the stack is overflowing. */
void stack_tag()
{
    uint32_t StackPos;
    __IO uint32_t *pStack;
    StackPos = __get_MSP();
    printf("StackPos=0x%x\r\n", StackPos);
    // 0x800 is the size of the stack, which should be changed according to the configuration of the project.
    pStack = (uint32_t *)(StackPos-0x800);
    *pStack = 0xa5a5a5a5;
}

void board_init()
{
    clock_init();
    app_uart_init();
    LOGI("sdk version: %s build time: %s %s\r\n", TOSTRING(SDK_VERSION), __DATE__,__TIME__);
    stack_tag();
    rom_env_host_init();
    #if (SLEEP_ENABLE)
    //xc_rc32k_calib_by_hw();
    // xc_rc32k_calib_by_soft();
    #endif // (SLEEP_ENABLE)

    rom_env_init();
    uint8_t mac_addr[] = {0xac, 0xc3, 0x33, 0x46, 0x55, 0x66};

    memcpy(co_default_bdaddr.addr, mac_addr, 6);
    AHB_CTL;
    /*
     ************************************************************************************
     * Platform initialization
     ************************************************************************************
     */
  
    // Initialize random process
    srand(1);
}

void bluetooth_init()
{
	uint32_t error = RESET_NO_ERROR;
    #if (PLF_NVDS)
    
	  if(chip_param.valid != false)
		{
		    memcpy(co_default_bdaddr.addr, chip_param.unique_id, 6);
		}	
    // Initialize NVDS module
    
    #endif // PLF_NVDS
    /*
     ************************************************************************************
     * RW SW stack initialization
     ************************************************************************************
     */
    NVIC_SetPriority((IRQn_Type)BLE_IRQn,0);
    NVIC_EnableIRQ((IRQn_Type)BLE_IRQn);
    #if (!HCI_TEST_NO_IP)
    // Initialize modem
    modem_init();
    #endif
    // Initialize RF
    #if (BT_EMB_PRESENT || BLE_EMB_PRESENT) 
    rf_init(&rwip_rf);   
    #endif //BT_EMB_PRESENT || BLE_EMB_PRESENT
    // Initialize RW SW stack
    rwip_init(error);

	uint32_t seed;
    rwip_time_t current_time = rwip_time_get();
    seed =  current_time.hs;
    seed += current_time.hus;
    //Init the random seed
    co_random_init(seed);

    #if (BLE_TEST_MODE_SUPPORT)
	enter_test_mode();
    #else // (BLE_TEST_MODE_SUPPORT)
	// Initialize APP
	app_init();
    #endif // (BLE_TEST_MODE_SUPPORT)
    // finally start interrupt handling
    GLOBAL_INT_START();
}


#if ((ADV_EVENT_NOT_RUN_XIP ==1) || (CONN_EVENT_NOT_RUN_XIP == 0) || (CONN_EVENT_NOT_RUN_XIP == 1))
extern uint8_t adv_evt_start ; // adv  event
extern uint8_t evt_start ;     // conn event
extern volatile uint8_t sv_lock;
extern volatile uint8_t sv_txlen;
__RAM_CODE void PendSV_Handler(void)
{
    if(adv_evt_start){        // adv  event
#if (ADV_EVENT_NOT_RUN_XIP ==1)
        while (!sv_lock)
            ;
#endif // (ADV_EVENT_NOT_RUN_XIP ==1)
    }else if(evt_start){      // conn event
#if (CONN_EVENT_NOT_RUN_XIP == 0)
        uint32_t nus  = sv_txlen * 8 + 148;
        uint32_t unit = 32;
        uint32_t temp;

        SysTick->CTRL = 0x00;
        SysTick->LOAD = unit * nus - unit + 1;

        SysTick->VAL  = 0;
        SysTick->CTRL = 0x05;

        do {
            temp = SysTick->CTRL;
            if (sv_lock) {
                break;
            }
        } while ((temp & 0x01) && (!(temp & (1 << 16))));
#endif // (CONN_EVENT_NOT_RUN_XIP == 0)

#if (CONN_EVENT_NOT_RUN_XIP == 1)
        while (!sv_lock)
            ;
#endif // (CONN_EVENT_NOT_RUN_XIP == 1)
    }

}
#endif // ((ADV_EVENT_NOT_RUN_XIP ==1) || (CONN_EVENT_NOT_RUN_XIP == 0) || (CONN_EVENT_NOT_RUN_XIP == 1))
#if (CONFIG_BT_WAKEUP_VIA_GPIO)
void gpio_intr_callback(uint64_t intr_sta)
{
    uint32_t value = ((*(volatile uint32_t *)(0x53022044)));

    value |= 1<<14;
    ((*(volatile uint32_t *)(0x53022044))) = value;
}
#endif



void gpio_intr_callback(uint64_t intr_sta)
{
	//uint32_t value = ((*(volatile uint32_t *)(0x53022044)));
	struct app_env_tag *app_env = get_app_env();

    //value |= 1<<14;
    //((*(volatile uint32_t *)(0x53022044))) = value;
	//bt_extern_io_wakeup();
	if(app_env->slave_connected && latency_status)
	{
	    rom_lld_disable_latency(0);
		latency_status = 0;
	}
	xc_timer_start(TIMER1_IDX);
	timer_flag = true;
	sleep_sch_stop = 1;
//	NVIC_SetPriority((IRQn_Type)TIMER1_IDX,3);
	button_gpio_config(NOT_INT);
	NVIC_DisableIRQ(GPIO_IRQn);
	sensor_wakeup_io_config();
	ke_timer_clear(APP_DEEP_SLEEP_TIMER,TASK_APP);
	DEBUG("ioINT\r\n");
}

uint8_t send_pending_flag=0;
int ble_main(void)
{
	extern uint8_t usb_send_buff[4];
	extern Mouse_Data_t app_mouse_data;
	struct app_env_tag *app_env = get_app_env();
	/* Set the broadcast address of the device. */
	board_init();
	bluetooth_init();

	xc_timer_set_value(TIMER1_IDX, 7500); 
	NVIC_SetPriority((IRQn_Type)TIMER1_IRQn,2);
	xc_timer_start(TIMER1_IDX);
	
	button_gpio_config(FAIL_EDGE_INT);

	NVIC_EnableIRQ(GPIO_IRQn);
	NVIC_SetPriority((IRQn_Type)GPIO_IRQn,2);

	#if ((ADV_EVENT_NOT_RUN_XIP ==1) || (CONN_EVENT_NOT_RUN_XIP == 0) || (CONN_EVENT_NOT_RUN_XIP == 1))
    NVIC_SetPriority(PendSV_IRQn, 0xff);
    NVIC_EnableIRQ(PendSV_IRQn);
    #endif // ((ADV_EVENT_NOT_RUN_XIP ==1) || (CONN_EVENT_NOT_RUN_XIP == 0) || (CONN_EVENT_NOT_RUN_XIP == 1))

  #if (CONFIG_BT_WAKEUP_VIA_GPIO)
	uint32_t value = ((*(volatile uint32_t *)(0x53022044)));
	value |= 1<<12;
	((*(volatile uint32_t *)(0x53022044))) = value;
	#endif

    #if (SLEEP_ENABLE)
    sleep_init();
    #endif // (SLEEP_ENABLE)
//  rc32k_testpin_cfg();
	
	
	//ble_diagcntl_pack(1, 0x7, 1, 0x7, 1, 0x7, 1, 0x7);  //ÅäÖÃÀ¶ÑÀµÄ 0x7 ×éÐÅºÅ
#if (BLE_APP_PRESENT)

	qdec_init( );

	xc_rc32k_soft_calib_enable();
    
    led_driver_set_led(MODE_LED_BT1, LED_ON);
    set_mouse_sensor_dpi(MOUSE_DPI_LEVER);
	// rf_test_pin_init();
	while(1)
	{
		xc_wdt_reload();
		if(timer_flag == true) 
		{
			timer_flag = false;
			mouse_button_schedule( );
			if(app_mouse_data_event(&app_mouse_data))
			{
				time_to_sleep=0;
			}else
			{
				time_to_sleep++;
			}
					
			 
			if(time_to_sleep>1500)//goto latency mode
			{
				xc_timer_stop(TIMER1_IDX);		
				sensor_sleep_io_config();
				xc_mouse_gpio_sleep_config();  
				mouse_gpio_wakeup_config();
				time_to_sleep = 0;
				sleep_sch_stop = 0;
				if(app_env->slave_connected && !latency_status)
				{	
					rom_lld_enable_latency(0);
					latency_status = 1;
				}
				LOGI("Enter deepsleep in 180s\r\n");
				ke_timer_set(APP_DEEP_SLEEP_TIMER,TASK_APP,180000);//2MIN*60*1000 to deep sleep
			}
		
		 }

	// schedule all pending events
		if (app_env->slave_connected && app_env->pair_cmp){				
				if(send_pending_flag)
				{
					if(GATT_NO_ERROR == slave_send_hid_data(ble_send_buffer, sizeof(ble_send_buffer),  MOUSE_INPUT_REPORT_VAL))
					{
							printf("send pending\r\n");
					    send_pending_flag = 0;
					}
				}
				else if(app_env->hid_notify_cmp)
				{
					if(app_mouse_trigger_event(&app_mouse_data, ble_send_buffer)) 
					{  		
						//bt_extern_io_wakeup();				
						uint8_t ret =	slave_send_hid_data(ble_send_buffer, sizeof(ble_send_buffer),  MOUSE_INPUT_REPORT_VAL);					
						app_env->hid_notify_cmp = false;
						if((ret != GATT_NO_ERROR)&&(ble_send_buffer[1] == 0)&&(ble_send_buffer[2] == 0)) //???????,???
						{
								send_pending_flag = 1;
						}
					}
				}
		}	

		rwip_schedule();
		xc_ota_schedule();

#if (SLEEP_ENABLE)
		if(!ota_flag && !sleep_sch_stop) 
		{
			if(app_sleep_mode == APP_IDLE_SLEEP)
			{
					sleep_schedule();
					cpr_ahbclken_grctl__dmas_hclk_en__setf(0x01);
			}else if(app_sleep_mode == APP_DEEP_SLEEP)
			{
				LOGI("deepsleep\r\n");
				sensor_wakeup_io_config();
				delay_us(45);
				mouse_sensor_pwr_down();
				ble_mcu_deepsleep();// wakeup reboot
				while(1);
			}
		}
#endif // (SLEEP_ENABLE)
	}
#endif // (BLE_APP_PRESENT)
}

/// @} DRIVERS
