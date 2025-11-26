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
#include "xc6xxx.h"
#include "usbd_core.h"
#include "usb_device.h"
#include "usbd_hid.h"

/*------------------------------------------------------------------------------------
	                                    Macros
 -------------------------------------------------------------------------------------*/
#define  LED_PIN                        3U
#define  KEY_CAPS_PIN                   7U

#define  CAPS_LOCK_VAL                  0x02

/*------------------------------------------------------------------------------------
	                                 Global Variables
 -------------------------------------------------------------------------------------*/
eKeyState key_state = KEY_RELEASE;

/*------------------------------------------------------------------------------------
	                                    Functions
 -------------------------------------------------------------------------------------*/
void SysTick_Callback(void)
{

}
 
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
    uart_cfg.BaudRate            = UART_BAUDRATE_115200;
    uart_cfg.HardwareFlowControl = UART_HWFC_DISABLE;

    xc_uart_init(UART0_IDX, &uart_cfg);
}

void led_key_init(void)
{
    GPIO_InitCfg_t  gpio_cfg = {0};
    
    gpio_cfg.FunSel = GPIO_Dx;
    gpio_cfg.Dir    = GPIO_DIR_OUTPUT;        
    gpio_cfg.Pull   = GPIO_PULLUP;
    gpio_cfg.Int    = NOT_INT;
    
    gpio_cfg.Pin    = LED_PIN;
    xc_gpio_init(&gpio_cfg);  
    
    xc_gpio_write_pin(LED_PIN, GPIO_PIN_RESET);
    
    gpio_cfg.Dir    = GPIO_DIR_INPUT;
    
    gpio_cfg.Pin    = KEY_CAPS_PIN;
    xc_gpio_init(&gpio_cfg);
}

int main(void)
{       
    clock_init();

    app_uart_init( );

    DEBUG("__USB_HID_KEYBOARD_DEMO__\n");
    
    led_key_init( );
    /* USB Device Initialization */
    USB_DEVICE_Init( );

    while(1)
    {
        if(xc_gpio_read_pin(KEY_CAPS_PIN) == 0) {
            if(key_state == KEY_RELEASE) {
                key_state = KEY_PRESS;
                USB_Keyboard_Test_SendReport(KEY_PRESS);
            } 
            if(key_state == KEY_PRESS) {
                key_state = KEY_HOLD_PRESS;
            }
        } else if((xc_gpio_read_pin(KEY_CAPS_PIN) == 1) && (key_state != KEY_RELEASE)) {
            key_state = KEY_RELEASE;
            USB_Keyboard_Test_SendReport(KEY_RELEASE);
        }
        
        if((CAPS_LOCK_VAL & Report_buff[0]) == CAPS_LOCK_VAL)
        {
            xc_gpio_write_pin(LED_PIN, GPIO_PIN_SET);
        }
        else
        {
            xc_gpio_write_pin(LED_PIN, GPIO_PIN_RESET);
        }       
    }
}

