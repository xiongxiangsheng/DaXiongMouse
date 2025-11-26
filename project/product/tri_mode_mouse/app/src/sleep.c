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
#include "xc_drv_calib.h"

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
#include "platform.h"
#include "reg_ipcore.h"

#include "xc6xxx.h"
#include "dbg.h"
#include "mouse_button.h"
#include "mouse_sensor.h"
#include "app_task.h"
#include "sleep.h"
//CPU early wake-up time (unit:us)
#define SLEEP_TIME_EARLY                (3300)
#define RST_READY_TIME_TEST             0x03   //  0x03
#define OSC32_STABLE_TIME_TEST          1    //  80 =2.5ms  64=2ms, 32=1ms, 16=0.5ms
#define SLEEP_TIME_EARLY_TEST          (400)


#define HS_TO_US(frame)      (((frame) * SLOT_SIZE) >> 1)
extern void xc_adc_powerdown(void);
extern void mouse_gpio_wakeup_config(void);

/**
 * @brief       clock_init
 * @details     
 * @param       void
 * @retval      void	
 */
void clock_init(void)
{
    CLOCK_InitCfg_t clock_cfg;

    clock_cfg.hfclk_src = CLOCK_HFCLK_SRC_XTAL;
    clock_cfg.hfclk_in  = CLOCK_HFCLK_IN_48M;

    clock_cfg.lfclk_src = CLOCK_LFCLK_SRC_RC;
//    clock_cfg.lfclk_src = CLOCK_LFCLK_SRC_XTAL;
    if(clock_cfg.lfclk_src == CLOCK_LFCLK_SRC_XTAL) {
        clock_cfg.lfclk_in  = CLOCK_LFCLK_IN_32768;
    } else if(clock_cfg.lfclk_src == CLOCK_LFCLK_SRC_RC) {
        clock_cfg.lfclk_in  = CLOCK_LFCLK_IN_32K;
    }

    xc_clock_init_cfg(&clock_cfg);

    SysTick_Config(xc_clock_hfclk_in_get( ) / 100);
    SysTick->CTRL &= ~SysTick_CTRL_TICKINT_Msk;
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
    xc_mouse_gpio_sleep_config();

    wake_it_src = GPIO_IRQn_WAKE | TIMER0_IRQn_WAKE|TIMER1_IRQn_WAKE|RTC_IRQn_WAKE | TIMER_AO0_IRQn_WAKE;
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
//    cprao_aon_slp_ctl_set(0x1);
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
void xc_mouse_gpio_sleep_config(void)
{
#if (USE_XIP == 1)
    /* puctrl1= 0xf ,clk,cs,d0,d1 must pulldown */
//    cprao_aon_puctrl1_set(0xf);
	  cprao_aon_puctrl1_set(0x5555F);
#else

    //    if (sleep_mode == LIGHT_SLEEP_MODE) {
    //        XC_CPR_AO->PU_CTRLx[0] = 0x4;
    //    } else if (sleep_mode == DEEP_SLEEP_MODE) {
    //        XC_CPR_AO->PU_CTRLx[0] = 0xf;
    //    }

#endif

    NVIC_DisableIRQ(GPIO_IRQn);

    GPIO_InitCfg_t gpio_cfg = {0};

    gpio_cfg.Mux            = GPIO_Mux0;
    gpio_cfg.Dir            = GPIO_DIR_INPUT;
    gpio_cfg.FunSel         = GPIO_Dx;
    gpio_cfg.Int            = NOT_INT;
    gpio_cfg.Pull           = GPIO_PULLDOWN;

    // The gpio scripts used cannot be configured. gpio36-39 cannot be
    // configured.
    for (int i = 0; i < GPIO_36; i++) {
        gpio_cfg.Pin = i;

        if (i == 18 || i == 19 ) // Default for uart0
        {
            
        } else if (i == 20 || i == 21) {
            // Pins required when using an external 32k crystal
            if (xc_clock_lfclk_src_get() != CLOCK_LFCLK_SRC_XTAL) {
                xc_gpio_init(&gpio_cfg);
            }
        } else {
            xc_gpio_init(&gpio_cfg);
        }
    }
	gpio_cfg.Dir            = GPIO_DIR_INPUT;
	gpio_cfg.Pull           = GPIO_PULLUP;
	gpio_cfg.Pin = 1;
	xc_gpio_init(&gpio_cfg);
	gpio_cfg.Pin = 4;
	xc_gpio_init(&gpio_cfg);
	gpio_cfg.Pin = 5;
	xc_gpio_init(&gpio_cfg);
	gpio_cfg.Pin = 22;
	xc_gpio_init(&gpio_cfg);
	gpio_cfg.Pin = 23;
	xc_gpio_init(&gpio_cfg);
	gpio_cfg.Pin = 24;
	xc_gpio_init(&gpio_cfg);
	

	gpio_cfg.Dir            = GPIO_DIR_OUTPUT;
	gpio_cfg.Pull           = GPIO_PULLDOWN;
	gpio_cfg.Pin = 26;
	xc_gpio_init(&gpio_cfg);
	xc_gpio_write_pin((uint8_t)gpio_cfg.Pin,GPIO_PIN_RESET);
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
	NVIC_SetPriority((IRQn_Type)TIMER0_IDX,1);
	sensor_sleep_io_config();
	//xc_pwr_gpio_sleep_config();  
	mouse_gpio_wakeup_config();

	//xc_wdt_start();
    //cpu 32M->16M
//    cpu_switch_16M();
//    cprao_aon_bbldo_adj_set(0x2a);
//    cprao_aon_lpoldo_adj_set(0x7);
}

__RAM_CODE void xc_ble_sleep(bool dadc_ctr)
{
    xc_adc_powerdown();
    xc_pwr_usb_off();
    xc_pwr_rc16m_off();

    xc_pwr_rc32k_calib_off();

    xc_pwr_opa_tempsensor_off();
    xc_pwr_opa_volr_off();
    xc_pwr_revddldo_off();
    if(dadc_ctr){
        xc_pwr_dcdc_close();
    }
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
    if(dadc_ctr){
        xc_pwr_dcdc_open();
    }
#endif

    xc_pwr_modem_on();

    xc_pwr_rfdigital_on();
	//xc_gpio_write_pin(TEST_PIN27, GPIO_PIN_RESET);

	
	//xc_gpio_write_pin(TEST_PIN27, GPIO_PIN_SET);
    //xc_adc_wakeup();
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

void bt_extern_io_wakeup(void)
{
    //extern struct rwip_env_tag rwip_env;
	extern uint16_t rom_rwip_get_prevent_sleep(void);
    uint16_t prevent_sleep =  rom_rwip_get_prevent_sleep();
    //LOGI("bt_wakeup_flag,0x%x\r\n",prevent_sleep);
    if (prevent_sleep & 0x8) {
        uint32_t value = ((*(volatile uint32_t *)(0x53022044)));
        value |= 1 << 14;
        ((*(volatile uint32_t *)(0x53022044))) = value;
		//LOGI("ip_wake1:%x\r\n",prevent_sleep);
		while(1){
               uint32_t irq_stat      = ip_intstat1_get();
                if (irq_stat & IP_SLPINTSTAT_BIT){
                    break;
                }
            }

		while(1)
		{
			prevent_sleep =  rom_rwip_get_prevent_sleep();
			LOGI("ip_wake2:%x\r\n",prevent_sleep);
			if((prevent_sleep & 0x9) == 0)
			{
				break;
			}	

		}
		rwip_schedule();
    }

	
}


void sleep_schedule(void)
{
    // Checks for sleep have to be done with interrupt disabled
    GLOBAL_INT_DISABLE();
		
    // Check if the processor clock can be gated
   uint32_t duration = 0;
   uint32_t duration_timer = 0;
   bool dcdc_control = false;
   //extern uint8_t mcu_deep_sleep;
   //LOGI("a\r\n");
   switch(rwip_sleep(&duration, 2, \
			0x7D00, RWIP_MINIMUM_SLEEP_TIME)){
        case RWIP_DEEP_SLEEP:
        {
            // High-speed clock(32M) does not turn off.
            if(HS_TO_US(duration) < 7500){
                cprao_aon_slp_ctl_set(0x1);
                cprao_aon_sys_time_set((RST_READY_TIME_TEST << 12) | (OSC32_STABLE_TIME_TEST));
                dcdc_control = false;
                duration_timer = (HS_TO_US(duration) - 500);
            }else{
                cprao_aon_slp_ctl_set(0x0);
                cprao_aon_sys_time_set((RST_READY_TIME << 12) | (OSC32_STABLE_TIME));
                dcdc_control = true;
                duration_timer = (HS_TO_US(duration) - SLEEP_TIME_EARLY);
            }

            xc_timer_set_value(TIMER0_IDX, duration_timer);
            xc_timer_start(TIMER0_IDX);
            xc_timer_stop(TIMER1_IDX);
            // Before you sleep, turn off the peripheral to make sure it doesn't generate interrupts,
            // and then turn it on again after you sleep up. 
            // For example, timer interrupts
            xc_rc32k_soft_calib_disable();
            xc_ble_sleep(dcdc_control);
            xc_timer_stop(TIMER1_IDX);
	 
            xc_timer_stop(TIMER0_IDX);
            xc_rc32k_soft_calib_enable();
			
			#if 0
			//bt_extern_io_wakeup();
			while(1){
               uint32_t irq_stat      = ip_intstat1_get();
                if (irq_stat & IP_SLPINTSTAT_BIT){
                    break;
                }
            }
			#else
            if(gpio_intr_status_c_get(0))
            {
//                LOGI("gpio\r\n");
                uint32_t value = ((*(volatile uint32_t *)(0x53022044)));
                value |= 1<<14;
                ((*(volatile uint32_t *)(0x53022044))) = value;
            }
//             while(1){
//                 uint32_t irq_stat      = ip_intstat1_get();
//                 if (irq_stat & IP_SLPINTSTAT_BIT){
//                     break;
//                 }
//             }
			#endif

        }
        break;
        case RWIP_CPU_SLEEP:
        {
            // // cpu_sleep max time 2ms. 
            // xc_timer_set_value(TIMER0_IDX, 2000);
            // xc_timer_start(TIMER0_IDX);
            // enter_cpu_sleep();
            // xc_timer_stop(TIMER0_IDX);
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

void lowpower_driver_close(void)
{
    xc_adc_powerdown();
    xc_pwr_usb_off();
    xc_pwr_rc16m_off();

    xc_pwr_rc32k_calib_off();
#if 1	

    //xc_pwr_rom_off();
    xc_pwr_opa_tempsensor_off();

//    xc_pwr_dcdc_close();

    xc_pwr_modem_off();
	
    xc_pwr_opa_volr_off();
    xc_pwr_revddldo_off();
    xc_pwr_rfdigital_off();
    xc_pwr_pd_lightsleep_set();
#endif	
}

void ble_mcu_deepsleep(void)
{
	extern void system_deepsleep_cfg();
	extern void system_deepsleep_init();

	   system_deepsleep_init();
	   // PWRKEY Initialization is required after deep sleep wakeup
	   xc_pwr_pwrkey_init();
	   
	   

    SysTick->CTRL = 0;               //close systick
    for(uint8_t IRQn_Num = 0; IRQn_Num <= 0x1F; IRQn_Num++)//close All Interrupt
    {
        NVIC_DisableIRQ((IRQn_Type)IRQn_Num);
    }

    xc_pwr_pwrkey_deepsleep_wake_config(MOUSE_L_BTN_PIN,DEEP_SLEEP_GPIO_WAKE_LOW_LEVEL);
    system_deepsleep_cfg();
    NVIC_EnableIRQ(RTC_IRQn);  //¨º1?¨¹RTC?D??
    xc_deep_sleep();
}



