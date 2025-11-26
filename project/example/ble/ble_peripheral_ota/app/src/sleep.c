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
#define SLEEP_TIME_EARLY                (3300)

#define HS_TO_US(frame)      (((frame) * SLOT_SIZE) >> 1)

CLOCK_InitCfg_t clock_cb;

/**
 ****************************************************************************************
 * @brief 		xc_clock_bbpll_common_cfg
 * @details     Common Settings for frequency doubling
 * @param[in]  	void
 * @param[in]	void
 * @param[out]	void
 * @retval      void
 ****************************************************************************************
 */
void xc_clock_bbpll_common_cfg(void)
{
    cpr_bt_clk_ctl__bt_clk_en__setf(ENABLE);
    cpr_ctlapbclken_grctl__bt_pclk_en__setf(ENABLE);
    bt_rf_pm_reg__bt_en_pm__setf(ENABLE);
    cprao_aon_coreldo_en_set(ENABLE);
}

/**
 ****************************************************************************************
 * @brief		xc_clock_bbpll_freq_cfg
 * @details     Initializes the frequency doubling clock
 * @param[in]	hfclk_src	:Source clock
 * @param[in]	loopdiv		:clock multiplier factor
 * @param[in]	clk_div		:Frequency division coefficient
 * @param[out]	void
 * @retval      void
 ****************************************************************************************
 */
#if SAVE_MODE
 void xc_clock_bbpll_freq_cfg()
{   
    cpr_bt_clk_ctl__bt_clk_en__setf(0x01);
    cpr_ctlapbclken_grctl__bt_pclk_en__setf(0x01);
    bt_rf_pm_reg__bt_en_pm__setf(0x01);
    cprao_aon_coreldo_en_set(0x01);

    ASSERT_ERR(((bbpll16m_sel << 7) & ~0x00000080) == 0);
    RF_ANA27_REG = (RF_ANA27_REG & ~0x00000080) | (0x00 << 7);
    rf_ana27__bbpll_core_96m_en__setf(0x01);
    rf_ana26__bbpll_loopdiv__setf(0x04);
    rf_ana26__clk_bbpll_en__setf(0x01);
    rf_ana26__clk_bbpll_rstn__setf(0x01);
    rf_ana26__bbpll_en__setf(0x01);
    rf_ana26__bbpll_core_64m_en__setf(0x01);

    cpr_rf_reg4__bbpll_clk_div__setf(0x01);
    ASSERT_ERR(((bbpll_clk_en << 4) & ~0x00000010) == 0);
    CPR_RF_REG4_REG = (CPR_RF_REG4_REG & ~0x00000010) | (0x01 << 4);
    ASSERT_ERR(((mclk_src_sel << 1) & ~0x00000006) == 0);
    CPR_RF_REG3_REG = (CPR_RF_REG3_REG & ~0x00000006) | (0x02 << 1);
   // cb->hfclk_in = CLOCK_HFCLK_IN_32M;
}
#else
void xc_clock_bbpll_freq_cfg(CLOCK_HFCLK_Src_Typedef hfclk_src, uint16_t loopdiv,
                          uint8_t clk_div)
{   
    if (CLOCK_HFCLK_SRC_RC == hfclk_src)
        rf_ana27__bbpll_16m_sel__setf(ENABLE);
    else
        rf_ana27__bbpll_16m_sel__setf(DISABLE);
    
    rf_ana27__bbpll_core_96m_en__setf(ENABLE);
    rf_ana26__bbpll_loopdiv__setf(loopdiv);
    rf_ana26__clk_bbpll_en__setf(ENABLE);
    rf_ana26__clk_bbpll_rstn__setf(ENABLE);
    rf_ana26__bbpll_en__setf(ENABLE);
    rf_ana26__bbpll_core_64m_en__setf(ENABLE);

    cpr_rf_reg4__bbpll_clk_div__setf(clk_div);
    cpr_rf_reg4__bbpll_clk_en__setf(ENABLE);
}


 CLOCK_HFCLK_In_Typedef xc_clock_hfclk_in_get(void) { return clock_cb.hfclk_in; }
#endif
/**
 ****************************************************************************************
 * @brief		xc_clock_set_osc32m_bbpll_32m
 * @details     osc32M Clock overclocked to 64M and hflck is 32M
 * @param[in]	CLOCK_InitCfg_t *cb
 * @param[in]
 * @param[out]	void
 * @retval      void
 ****************************************************************************************
 */
void xc_clock_set_osc32m_bbpll_32m(CLOCK_InitCfg_t *cb)
{
    xc_clock_bbpll_common_cfg();
    #if SAVE_MODE
    xc_clock_bbpll_freq_cfg();
    #else
     xc_clock_bbpll_freq_cfg(cb->hfclk_src, 0x04, 0x01);
    #endif
    cpr_rf_reg3__mclk_src_sel__setf(CLOCK_SRC_BBPLL_DIV);
    cb->hfclk_in = CLOCK_HFCLK_IN_32M;
}

/**
 ****************************************************************************************
 * @brief		xc_clock_hfclk_in_get
 * @details     Gets the current high speed clock ( system clock )
 * @param[in]	
 * @param[out]	void
 * @retval      clock_cb.hfclk_in
 ****************************************************************************************
 */

/**
 * @brief       clock_init
 * @details     
 * @param       void
 * @retval      void	
 */
void clock_init(void)
{
//    CLOCK_InitCfg_t clock_cfg;

//    clock_cfg.hfclk_src = CLOCK_HFCLK_SRC_XTAL;
//    clock_cfg.hfclk_in  = CLOCK_HFCLK_IN_32M;

//    clock_cfg.lfclk_src = CLOCK_LFCLK_SRC_RC;
////    clock_cfg.lfclk_src = CLOCK_LFCLK_SRC_XTAL;
//    if(clock_cfg.lfclk_src == CLOCK_LFCLK_SRC_XTAL) {
//        clock_cfg.lfclk_in  = CLOCK_LFCLK_IN_32768;
//    } else if(clock_cfg.lfclk_src == CLOCK_LFCLK_SRC_RC) {
//        clock_cfg.lfclk_in  = CLOCK_LFCLK_IN_32K;
//    }
//	xc_clock_init_cfg(&clock_cfg);
	

	#ifdef SAVE_MODE
        xc_clock_bbpll_common_cfg();
        xc_clock_bbpll_freq_cfg();

        cpr_rf_reg3__mclk_src_sel__setf(CLOCK_SRC_BBPLL_DIV);

    #else
    CLOCK_InitCfg_t *pclock_cb = &clock_cb;
    pclock_cb->hfclk_src       = CLOCK_HFCLK_SRC_XTAL;
	pclock_cb->lfclk_src       = CLOCK_LFCLK_SRC_RC;
	pclock_cb->lfclk_in        = CLOCK_LFCLK_IN_32K;
	xc_clock_set_osc32m_bbpll_32m(pclock_cb);
     #endif
	cprao_aon_bbldo_adj_set(0x2a);  
	cprao_aon_lpoldo_adj_set(7);
	
//	xc_clock_lfclk_set(CLOCK_LFCLK_SRC_RC, CLOCK_LFCLK_IN_32K);	
//	xc_pwr_vol_set();

//    SysTick_Config(xc_clock_hfclk_in_get( ) / 100);
//    SysTick->CTRL &= ~SysTick_CTRL_TICKINT_Msk;
}

#if (SLEEP_ENABLE)

void system_sleep_init()
{
    uint32_t wake_it_src;
    #if (USE_XIP == 1) 
#if (USE_ROM_FLASH)
    FMC_SPI_Init_Oprt();
#else  // (USE_ROM_FLASH)
    xc_fmc_spi_init_oprt();
#endif // (USE_ROM_FLASH)
    #endif

#if 0
    #if (USE_XIP!=1)
    SPI_InitCfg_t spi_cfg = {0};
    spi_cfg.Mode                 = SPI_MODE_MASTER;
    spi_cfg.DataSize             = SSI_CTRL0_DFS_LEN_8BIT;
    spi_cfg.Direction            = SSI_CTRL0_TMOD_WR;    
    spi_cfg.BaudRatePrescaler    = SPI_BAUDRATEPRESCALER_2;
    spi_cfg.CLKPolarity          = SSI_CTRL0_SCPOL_LOW;
    spi_cfg.CLKPhase             = SPI_CPHA_LEAD;
    spi_cfg.FirstBit             = SPI_FirstBit_MSB;
    
    xc_spi_init(XC_SPI0, &spi_cfg);  
    SPI_Flash_PowerDown(XC_SPI0);
    #endif
#endif
	xc_pwr_gpio_sleep_config(); 

    wake_it_src = GPIO_IRQn_WAKE | RTC_IRQn_WAKE|TIMER_AO0_IRQn_WAKE| TIMER0_IRQn_WAKE;

    xc_pwr_wake_it_set(wake_it_src);
}

void system_lightsleep_cfg()
{
    #if (USE_XIP!=1)
    cprao_aon_puctrl1_set(0x4);/* puctrl1= 0x4 , SSI0RX must pulldown*/
    #endif 
    cprao_aon_sys_time_set((RST_READY_TIME<<12) | (OSC32_STABLE_TIME));
    
    xc_pwr_pd_lightsleep_set();
    xc_pwr_sleepsrc_mask_set(0x1e001e);
    xc_pwr_osc_off(); 
}

void cpu_switch_16M()
{
    //M0_FCLK
    cpr_m0_fclk_ctl__m0_fclk_div_p__setf(0x1);
    cpr_m0_fclk_ctl__m0_fclk_direct_sw__setf(0x1);

	//CTL_PCLK
    cpr_ctl_pclk_grctl__ctl_pclk_gr__setf(0x8);      
    cpr_ctl_pclk_grctl__ctl_pclk_gr_upd__setf(0x1);

    cprao_aon_bbldo_adj_set(0x3c);
    /* The value needs to be configured to 7, 
       otherwise the current drop will be slower during sleep 
       and the clock accuracy of the rc32k will be affected.
    */
    cprao_aon_lpoldo_adj_set(0x7);
}

void sleep_init(void)
{
    system_sleep_init();
    system_lightsleep_cfg();
    /* Timer for sleep-wake*/
    Timer_InitCfg_t timer_cfg;

    timer_cfg.timer_src_clk = TIMER_CLK_SRC_32K;
    timer_cfg.timer_div_clk = TIMER_DIV_CLK_32000Hz;
    timer_cfg.timer_mode = TIMER_MODE_SINGLE;    

    xc_timer_init(TIMER0_IDX, &timer_cfg);
    //cpu 32M->16M
//    cpu_switch_16M();
    cprao_aon_bbldo_adj_set(0x2a);
    cprao_aon_lpoldo_adj_set(0x7);
}

__RAM_CODE void xc_ble_sleep(void)
{
    xc_adc_powerdown();
    xc_pwr_usb_off();
    xc_pwr_rc16m_off();

    xc_pwr_rc32k_calib_off();

    xc_pwr_opa_tempsensor_off();
    xc_pwr_opa_volr_off();
    xc_pwr_revddldo_off();

    xc_pwr_dcdc_close();
    xc_pwr_rfdigital_off();
    xc_pwr_rc32k_calib_off();
    cprao_aon_reg4__bb_coreldo_normal_sw_mux__setf(1);
    xc_pwr_modem_off();
    xc_pwr_pd_lightsleep_set();


  #if (USE_XIP == 1)

#if (USE_ROM_FLASH)
   FMC_SPI_Flash_PowerDown();
#else  // (USE_ROM_FLASH)
    // xc_fmc_spi_flash_power_down();
#endif // (USE_ROM_FLASH)
    xc_pwr_rom_off();

    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
//    cpr_fmc_ctl_set(0x3000 | (1 << 9)); // close FMC

    for (int i = 0; i < 10; i++) {
        __NOP();
        __NOP();
        __NOP();
    }
#endif

    // __disable_irq();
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
    __NOP();
    __NOP();
    __NOP();

//    cpr_fmc_ctl_set(0x3503);

    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();

    xc_pwr_rom_on();
#if (USE_ROM_FLASH)
    FMC_SPI_Flash_WakeUp();
#else  // (USE_ROM_FLASH)
    // xc_fmc_spi_flash_wake_up();
#endif // (USE_ROM_FLASH)


    xc_pwr_ao_timer_pclk32m_Set();

    // __enable_irq();

#ifdef USED_DCDC
    xc_pwr_dcdc_open();
#endif

    xc_pwr_modem_on();

    xc_pwr_rfdigital_on();

    xc_adc_wakeup();
}

void enter_cpu_sleep()
{
    cpr_ctlapbclken_grctl__uart0_pclk_en__setf(0);
    cpr_ahbclken_grctl__dmas_hclk_en__setf(0);

    cpr_slp_src_mask_set(0x1e000e);
    __NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
    __WFI(); 
    __NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
    cpr_slp_src_mask_set(0x1e001e);

    // open uart clk  
    cpr_ctlapbclken_grctl__uart0_pclk_en__setf(1);
}

void sleep_schedule()
{
    // Checks for sleep have to be done with interrupt disabled
    GLOBAL_INT_DISABLE();
		
    // Check if the processor clock can be gated
   uint32_t duration = 0;
   uint32_t duration_timer = 0;
   switch(rwip_sleep(&duration, 2, \
			0x7D00, RWIP_MINIMUM_SLEEP_TIME)){
        case RWIP_DEEP_SLEEP:
        {
//            delay_us(200);

			duration_timer = (HS_TO_US(duration) - SLEEP_TIME_EARLY);
            xc_timer_set_value(TIMER0_IDX, duration_timer);
            xc_timer_start(TIMER0_IDX);

            xc_ble_sleep();

            xc_timer_stop(TIMER0_IDX);
        }
        // no break
        case RWIP_CPU_SLEEP:
        {
            enter_cpu_sleep();
        }
        break;
        case RWIP_ACTIVE:
        default:
        {
            // nothing to do.
        } break;
    }
    // Checks for sleep have to be done with interrupt disabled
    GLOBAL_INT_RESTORE();
}
#endif // (SLEEP_ENABLE)
