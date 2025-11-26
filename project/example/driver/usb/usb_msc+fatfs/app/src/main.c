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
#include "main.h"

#include "usb_device.h"
#include "fatfs.h"
#include "rtc.h"
#include "time_conv.h"

/*------------------------------------------------------------------------------------
	                                     Macros
 -------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------
	                                 Global Variables
 -------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------
	                                 Func Prototype
 -------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------
	                                    Functions
 -------------------------------------------------------------------------------------*/
void clock_init(void)
{
    CLOCK_InitCfg_t clock_cfg;

    clock_cfg.hfclk_src = CLOCK_HFCLK_SRC_XTAL;
    clock_cfg.hfclk_in  = CLOCK_HFCLK_IN_48M;
    clock_cfg.lfclk_src = CLOCK_LFCLK_SRC_RC;

    if (clock_cfg.lfclk_src == CLOCK_LFCLK_SRC_XTAL) {
        clock_cfg.lfclk_in = CLOCK_LFCLK_IN_32768;
    } else if (clock_cfg.lfclk_src == CLOCK_LFCLK_SRC_RC) {
        clock_cfg.lfclk_in = CLOCK_LFCLK_IN_32K;
    }

    xc_clock_init_cfg(&clock_cfg);

    SysTick_Config(xc_clock_hfclk_in_get() / 100);
    SysTick->CTRL &= ~SysTick_CTRL_TICKINT_Msk;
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
    uart_cfg.BaudRate            = UART_BAUDRATE_115200; //UART_BAUDRATE_115200; //UART_BAUDRATE_921600;
    uart_cfg.HardwareFlowControl = UART_HWFC_DISABLE;

    xc_uart_init(UART0_IDX, &uart_cfg);
}

/**
 * @brief       main
 * @details     
 * @param[in]   void
 * @param[out]  void
 * @retval      int - 0
 * @retval      void	
 * @par identifier
 *              reserve
 * @par other
 *              void
 * @par change log
 *              Alex created on 2023-05-31
 */
int main(void)
{  
    clock_init( );
    
    app_uart_init( );
    
    DEBUG("__USB_MSC_DEMO__\n"); 

    /* Rtc Initialization */
    RTC_Config( );
    /* FatFS Middleware Initialization */
    FATFS_Init( );
    DEBUG("__USB_MSC_INIT__\n"); 
    /* USB Device Initialization */
    USB_DEVICE_Init( );

    
    while(1)
    {
        /* main loop */
        if(true == Sec_Flag)
        {
            //printf("UTC_Sec: %u\n", Utc_TotalSec);
            DateTime_t tmp_date = UTC_SecToDate(Utc_TotalSec);
//            printf("UTC_Date: %02d-%02d-%02d %02d:%02d:%02d\n", tmp_date.year, tmp_date.month, tmp_date.day,
//                   tmp_date.hour, tmp_date.min, tmp_date.sec);
            tmp_date = UTC_DateToZoneDate(TIME_ZONE, YEAR_BASE, tmp_date.year, tmp_date.month, 
                                          tmp_date.day, tmp_date.hour, tmp_date.min, 
                                          tmp_date.sec, tmp_date.week);
//            printf("Beijing_Date: %02d-%02d-%02d %02d:%02d:%02d\n", tmp_date.year, tmp_date.month, tmp_date.day,
//                   tmp_date.hour, tmp_date.min, tmp_date.sec);
            Sec_Flag = false;
        }
    }
}
