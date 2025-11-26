/*!
 * \file      main.c
 *
 * \brief     Target main implementation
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
#include "rwip.h"
#include "rom_port.h"
#include "xc6xxx.h"
#include "app_mouse.h"
#include "usb_main.h"
#include "rf_2_4g_main.h"
#include "sleep.h"

/*------------------------------------------------------------------------------------
                                    Global Variables
 -------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------
                                    Func Prototype
 -------------------------------------------------------------------------------------*/
extern int ble_main(void);
extern void app_uart_init(void);
extern void clock_init(void);
extern void flash_init(void);

/*------------------------------------------------------------------------------------
                                        Functions
 -------------------------------------------------------------------------------------*/
void SysTick_Callback(void)
{

}
#if 0
void clock_init(void)
{
    CLOCK_InitCfg_t clock_cfg;

    clock_cfg.hfclk_src = CLOCK_HFCLK_SRC_XTAL;
    clock_cfg.hfclk_in  = CLOCK_HFCLK_IN_32M;
    clock_cfg.lfclk_src = CLOCK_LFCLK_SRC_RC;

    if (clock_cfg.lfclk_src == CLOCK_LFCLK_SRC_XTAL) {
        clock_cfg.lfclk_in = CLOCK_LFCLK_IN_32768;
    } else if (clock_cfg.lfclk_src == CLOCK_LFCLK_SRC_RC) {
        clock_cfg.lfclk_in = CLOCK_LFCLK_IN_32K;
    }

    xc_clock_init_cfg(&clock_cfg);

    systick_init(xc_clock_hfclk_in_get() / 1000000);
    SysTick_Config(xc_clock_hfclk_in_get() / 1000000);
    SysTick->CTRL &= ~SysTick_CTRL_TICKINT_Msk;
}

#endif


//void FMC_SPI_Flash_Init(void)
//{
//    FMC_SPI_Init_Oprt( );

//    FMC_SPI_Flash_WakeUp( );
//    
//    uint32_t mid = 0;
//    FMC_SPI_Flash_RDID((uint8_t*)&mid);
//    
//    printf("Flash RDID: 0x%x\n", mid);

//    uint8_t ruid[16];
//    FMC_SPI_Flash_RUID(ruid);
//    DEBUG("Flash RUID: ");
//    for(int i = 0;i < 16;i++)
//    {
//        DEBUG("%02x ", ruid[i]);
//    }
//    DEBUG("\r\n");
//}

/* Zero the host global variable. */

void qdec_init(void)
{
    DEBUG("__QDEC_DEMO__\r\n");

    DEBUG("0_QDEC_CTL[0x%08x]: %08x\r\n", &QDEC_CTL_REG, qdec_ctl_get()); 
    Qdec_InitCfg_t qdec_config;
    qdec_config.auto_clr_en          = DISABLE;
    qdec_config.single_sample_rst_en = DISABLE;
    qdec_config.db_filter_en         = ENABLE;
    qdec_config.acc_sample_div       = QDEC_DIVIDE_DIV_128; //QDEC_DIVIDE_DIV_32768;
    qdec_config.num_pts_sampled      = QDEC_PTS_NUM_280;//QDEC_PTS_NUM_120;
    qdec_config.db_sample_div        = QDEC_DB_SAMP_DIV_32;

    xc_qdec_init(&qdec_config);

    DEBUG("QDEC_SAMP_CTL_REG: %08x\r\n", QDEC_SAMP_CTL_REG);
    DEBUG("QDEC_CTL[0x%08x]: %08x\r\n", &QDEC_CTL_REG, qdec_ctl_get());

    xc_qdec_enable( );
    xc_qdec_start( );
//    NVIC_EnableIRQ(QDEC_IRQn); 
}

void app_wdt_init(void)
{
    WDT_InitCfg_t wdt_cfg ;

    wdt_cfg.WorkMode      = WDT_WORK_MODE0;
    wdt_cfg.ReloadValue   = (WDT_ReloadValueTypeDef)WDT_CLK_32K_RESET_MODE0_8192MS;
    wdt_cfg.PclkSel       = WDT_WORK_32K;
    xc_wdt_init(&wdt_cfg);
    xc_wdt_start();
}

int main(void)
{

    xc_pwr_dcdc_init(5);
    xc_pwr_dcdc_open();
    clock_init();
    app_wdt_init();
    app_uart_init(); 
    xc_pwr_pwrkey_init();
    xc_rc32k_calib_by_soft();
	PRINT("Beiying Xinchip mouse V0.16\r\n");

    flash_init();
    system_sleep_init();
    system_lightsleep_cfg();

    app_mouse_init( );
    DEBUG("App Mouse Init\r\n");

    xc_pwr_dcdc_init(4);
    xc_pwr_dcdc_open();

    lowpower_driver_close(); //ble can not run

    qdec_init( );

	scheduler_reset();

    mode_led_driver_init();
    charge_led_driver_init();
	
	
	
    mouse_button_usb_detect();/*先初始化MOUSE_USB_DETECT_PIN */
    app_mouse_mode_get((uint8_t*)&device_mode);
	
	byt_mouse_adc_init();
	
	
    
    while(1) {

        switch(device_mode) {
            case DEVICE_MODE_USB: {
                usb_main ( );
            }
            break;

            case DEVICE_MODE_RF24: {
                rf_24g_main( );
            }
            break;

            case DEVICE_MODE_BLE: {
                DEBUG("DEVICE_MODE_BLE\r\n");
                ble_main( );
            }
            break;

            default:
            break;
        }
    }
}
