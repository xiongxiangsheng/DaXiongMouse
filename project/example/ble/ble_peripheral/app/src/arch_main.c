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
#include "uart.h" // UART initialization
#endif            // (BLE_TEST_MODE_SUPPORT)

#if (BLE_EMB_PRESENT || BT_EMB_PRESENT)
#include "rf.h" // RF initialization
#endif          // BLE_EMB_PRESENT || BT_EMB_PRESENT

#if (PLF_NVDS)
#include "nvds.h" // NVDS definitions
#endif            // PLF_NVDS

#include "xc6xxx.h"
#include "core_cm0.h"
#include "app_hid.h"
#include "app_sys_config.h"
#include "app_battery_det.h"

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
#define NVDS_FLASH_ADDRESS          BLE_NVDS_FLASH_ADDRESS//(0x0003F800)//((256-2)*1024)

/// NVDS size in RAM : 0x00010000 (128KB)
#define NVDS_FLASH_SIZE    (0x00000800)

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

#define clrbit(x, y)       ((x) &= ~(1 << (y)))
#define AHB_CTL            clrbit(*(uint32_t volatile *)(0x40000000 + 0x130), 0)
#define _TOSTRING(s)       #s
#define TOSTRING(s)        _TOSTRING(s)

struct chip_param chip_param;
extern void clock_init(void);
extern uint8_t ota_flag;
 
extern uint8_t rf_switch_mode;

extern uint8_t bd_mac_addr[6];


void rc32k_testpin_cfg(void)
{
    printf("rc 32k \n");
   GPIO_InitCfg_t gpio_cfg = {0};

    gpio_cfg.Mux            = GPIO_Mux0;
    gpio_cfg.Dir            = GPIO_DIR_OUTPUT;
    gpio_cfg.FunSel         = GPIO_Dx;
    gpio_cfg.Int            = NOT_INT;
    gpio_cfg.Pull           = GPIO_PULLDOWN;
	gpio_cfg.Pin            = 4;
	xc_gpio_init(&gpio_cfg);
	
	xc_gpio_write_pin(4,1);
	xc_gpio_write_pin(4,0);
	
	xc_gpio_write_pin(4,1);
	xc_gpio_write_pin(4,0);
	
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
    uint32_t mid = 0;
    uint32_t flash_size;
    uint16_t flash_type;
    xc_fmc_spi_init_oprt();
    xc_fmc_spi_flash_wake_up();

    xc_fmc_spi_flash_rdid((uint8_t *)&mid);
    LOGI("Flash RDID: 0x%08x\n", mid);

    uint8_t ruid[16];
    xc_fmc_spi_flash_ruid(ruid);
    LOGI("Flash RUID11: ");
    for (int i = 0; i < 16; i++) {
        LOGI("%02x ", ruid[i]);
    }
    LOGI("\n");
#if (PLF_NVDS)
    if (false == flash_size_and_type_get(&flash_size, &flash_type)) {
        LOGI("Flash Memory size Get ERROR ! ");
        while (1)
            ;
    }

    nvds_space_init(flash_size);
#endif
    // if chip unique get failed,then use flash RUID
    if (false == xc_unique_identification_read(co_default_bdaddr.addr)) {
        int iter = 0;
        LOGI("The chip does not have unique , then use flash RUID\n");
        memset(co_default_bdaddr.addr, 0, 6);
        for (int i = 0; i < 16; i++) {
            co_default_bdaddr.addr[i % 6] += ruid[i];
        }
    }
		
		co_default_bdaddr.addr[2] = 9;
}

void ble_2_4_switch_save_flash(uint8_t switch_mode)
{
#if KEYBOARD_MODE_2_4G_EN
    if(MODE_2_4G == rf_switch_mode)
    {
        flash_buff.g_2_4_flag = 0x55;
    }
    else
#endif		
    {
        flash_buff.g_2_4_flag = 0xff;
    }
	
    save_flash_and_reboot();
}

void save_flash_and_reboot(void)
{
    //FLASH_SECTOR_ERASE(FLASH_RAMDOM_MAC);  // erase immediately
//    save_flash_buf();
	ble_flash_handle();
    wdt_reset_system();
}


void keyboard_init()
{
#if BAT_LEVEL_DETECT_EN
	app_battery_check_init();
#endif	
	
    //KEYBOARD
    init_keyboard(&matrix);
    //LED
    Led_Gpio_Init();

#ifdef POWER_ON_LED
    xc_gpio_write_pin(POWER_ON_LED,GPIO_PIN_SET);
#else
//    Channel_Power_led_on();
#endif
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

void wdt_init(void)
{
#if XTAL_32K
    WDT_InitCfg_t wdt_cfg ;

    wdt_cfg.WorkMode      = WDT_WORK_MODE1;
    wdt_cfg.ReloadValue   = WDT_CLK_32M_RESET_MODE1_2097152US;
    wdt_cfg.PclkSel       = WDT_WORK_32M;
    xc_ext32k_wdt_init(&wdt_cfg);
    xc_ext32k_wdt_start();
    NVIC_EnableIRQ(WDT_IRQn); 
#else

    WDT_InitCfg_t wdt_cfg ;

    wdt_cfg.WorkMode      = WDT_WORK_MODE0;
    wdt_cfg.ReloadValue   = WDT_CLK_32K_RESET_MODE0_2048MS;
    wdt_cfg.PclkSel       = WDT_WORK_32K;
    xc_wdt_init(&wdt_cfg);
    xc_wdt_start();

#endif
}

/* Zero the host global variable. */
void rom_env_host_init()
{
    uint8_t *ptr = (uint32_t *)(0x10000800);
    memset(ptr, 0, 0x10001300 - 0x10000800);

    rom_env.stack_printf = printf;
}

/* Add a protection field to determine if the stack is overflowing. */
void stack_tag()
{
    uint32_t StackPos;
    __IO uint32_t *pStack;
    StackPos = __get_MSP();
    printf("StackPos=0x%x\n", StackPos);
    // 0x800 is the size of the stack, which should be changed according to the
    // configuration of the project.
    pStack  = (uint32_t *)(StackPos - 0x800);
    *pStack = 0xa5a5a5a5;
}

void board_init()
{
    LOGI("sdk version: %s build time: %s %s\n", TOSTRING(SDK_VERSION), __DATE__,
         __TIME__);
    // stack_tag();
    rom_env_host_init();
#if (SLEEP_ENABLE)
#if XTAL_32K
	
#else
    // xc_rc32k_calib_by_hw();
    xc_rc32k_calib_by_soft();
#endif// (XTAL_32K)
#endif // (SLEEP_ENABLE)
    rom_env_init();
	
    AHB_CTL;
    /*
     ************************************************************************************
     * Platform initialization
     ************************************************************************************
     */

//    // Initialize random process
//    srand(1);
}

void bluetooth_init()
{
    uint32_t error = RESET_NO_ERROR;
#if (PLF_NVDS)
    flash_init();
    // Initialize NVDS module
    nvds_init(NVDS_FLASH_SIZE);
#endif // PLF_NVDS
    /*
     ************************************************************************************
     * RW SW stack initialization
     ************************************************************************************
     */
    NVIC_SetPriority((IRQn_Type)BLE_IRQn, 0);
    NVIC_EnableIRQ((IRQn_Type)BLE_IRQn);
#if (!HCI_TEST_NO_IP)
    // Initialize modem
    modem_init();
#endif
// Initialize RF
#if (BT_EMB_PRESENT || BLE_EMB_PRESENT)
    rf_init(&rwip_rf);
#endif // BT_EMB_PRESENT || BLE_EMB_PRESENT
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
#else  // (BLE_TEST_MODE_SUPPORT)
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
    if(adv_evt_start)
		{        // adv  event
#if (ADV_EVENT_NOT_RUN_XIP ==1)
        while (!sv_lock);
#endif // (ADV_EVENT_NOT_RUN_XIP ==1)
    }
		else if(evt_start)
		{      // conn event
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
    uint32_t value  = ((*(volatile uint32_t *)(0x53022044)));

    value          |= 1 << 14;
    ((*(volatile uint32_t *)(0x53022044))) = value;
	
	struct app_env_tag *app_env = get_app_env();
	
	DEBUG("io wake up\n");
	
	if(app_env->slave_connected)
	{
	   rom_lld_disable_latency(0);
	}
	
	NVIC_DisableIRQ(GPIO_IRQn);
}
#endif

int main(void)
{
	clock_init();
  app_uart_init();
//     wdt_init();
	gpio_deep_sleep_direction_output_cancel();
	keyboard_init();
	
#if KEYBOARD_MODE_2_4G_EN
	if(0x55 == flash_buff.g_2_4_flag)
	{
		rf_switch_mode = MODE_2_4G;
	}	
	else
#endif		
	{
		rf_switch_mode = MODE_BLE;
	}	
    
    
    // xc_gpio_mux_ctl(19,GPIO_Mux0);
	// xc_gpio_fun_sel(19,GPIO_Dx);       
	// xc_gpio_pull_config(19,GPIO_PULLUP);
	// xc_gpio_direction_config(19,GPIO_DIR_OUTPUT);
	// xc_gpio_write_pin(19,GPIO_PIN_RESET);
    
    
    
	
	while(1) 
	{
		switch(rf_switch_mode)
		{
#if KEYBOARD_MODE_2_4G_EN
			case MODE_2_4G:
				user_2_4_g_task();
				//xc_24g_test();
				break;
#endif			
			case MODE_BLE:
			default:
				user_ble_task();
				break;
		}
//         xc_wdt_reload();  //TOOD
	}
}

/// @} DRIVERS
