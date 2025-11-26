

/*
 * INCLUDES
 ****************************************************************************************
 */
 
#include "rwip_config.h" // RW SW configuration

#include "arch.h"      // architectural platform definitions
#include <stdlib.h>    // standard lib functions
#include <stddef.h>    // standard definitions
#include <stdint.h>    // standard integer definition
#include <stdbool.h>   // boolean definition
#include "boot.h"      // boot definition
#include "rwip.h"      // RW SW initialization
#include "xc_drv_pwr.h"

#if (BLE_TEST_MODE_SUPPORT)
#include "uart.h"      // UART initialization
#endif // (BLE_TEST_MODE_SUPPORT)

#if (BLE_EMB_PRESENT || BT_EMB_PRESENT)
#include "rf.h"        // RF initialization
#endif // BLE_EMB_PRESENT || BT_EMB_PRESENT

#if (BLE_APP_PRESENT)
//#include "app.h"       // application functions
#endif // BLE_APP_PRESENT

#if PLF_DMA
#include "dma.h" // DMA initialization
#endif // PLF_DMA

#if (PLF_NVDS)
#include "nvds.h"         // NVDS definitions
#endif // PLF_NVDS

#include "reg_assert_mgr.h"
#if (PLF_PROFILING || PLF_MEM_PROTECTION)
#include "reg_sw_profiling.h"
#endif // (PLF_PROFILING || PLF_MEM_PROTECTION)
#include    "platform.h"

#include "xc6xxx.h"

//CPU early wake-up time (unit:us)

void system_sleep_init(void)
{
    uint32_t wake_it_src;
    #if (USE_XIP == 1) 
#if (USE_ROM_FLASH)
    FMC_SPI_Init_Oprt();
#else  // (USE_ROM_FLASH)
    xc_fmc_spi_init_oprt();
#endif // USE_ROM_FLASH
    #endif
 
	xc_pwr_gpio_sleep_config();  
    wake_it_src = GPIO_IRQn_WAKE | TIMER1_IRQn_WAKE;
    xc_pwr_wake_it_set(wake_it_src);
}

void system_lightsleep_cfg(void)
{
    #if (USE_XIP!=1)
    cprao_aon_puctrl1_set(0x4);/* puctrl1= 0x4 , SSI0RX must pulldown*/
    #endif 
    // 0x7 0x200
    cprao_aon_sys_time_set((RST_READY_TIME<<12) | (OSC32_STABLE_TIME));//0x7  System stabilization time << 12 |  0x80 32M stabilization time   //close dissleep  timer accuary
    
    xc_pwr_pd_lightsleep_set();//Shielding pmu ,ram  without sy 
    xc_pwr_sleepsrc_mask_set(0x1e001e);
    xc_pwr_osc_off(); //oscen low sleep  
    cprao_aon_slp_ctl_set(0x01);
}


void lowpower_driver_close(void)
{
    xc_adc_powerdown();
    xc_pwr_usb_off();
    xc_pwr_rc16m_off();

    xc_pwr_rc32k_calib_off();
#if 1	

    xc_pwr_rom_off();
    xc_pwr_opa_tempsensor_off();

    xc_pwr_dcdc_close();

    xc_pwr_modem_off();
	
    xc_pwr_opa_volr_off();
    xc_pwr_revddldo_off();
    xc_pwr_rfdigital_off();
    xc_pwr_pd_lightsleep_set();
#endif	
}

