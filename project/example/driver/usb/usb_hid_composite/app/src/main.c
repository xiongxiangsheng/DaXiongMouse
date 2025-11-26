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
#include "usbd_hid_mouse.h"
#include "usbd_hid_keyboard.h"

/*------------------------------------------------------------------------------------
                                        Macros
 -------------------------------------------------------------------------------------*/

#define CURSOR_STEP           2U
#define CURSOR_WIDTH          200U
/*------------------------------------------------------------------------------------
                                    Global Variables
 -------------------------------------------------------------------------------------*/
extern USBD_HandleTypeDef hUsbDeviceFS;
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
    uart_cfg.BaudRate            = UART_BAUDRATE_115200;
    uart_cfg.HardwareFlowControl = UART_HWFC_DISABLE;

    xc_uart_init(UART0_IDX, &uart_cfg);
}

void GetPointerData(uint8_t *pbuf)
{
    static int32_t move_cnt = 0;
    static uint8_t step_x_y = 0;
    static int8_t x = 0, y = 0;
    static uint16_t cnt = 0;

    move_cnt++;
    if (move_cnt > CURSOR_WIDTH) {
        step_x_y++;
        step_x_y = step_x_y % 4;
        move_cnt = 0;
    }
    switch (step_x_y) {
    case 0: {
        y = 0;
        x = CURSOR_STEP;

    } break;

    case 1: {
        x = 0;
        y = CURSOR_STEP;

    } break;

    case 2: {

        y = 0;
        x = (int8_t)(-CURSOR_STEP);

    } break;

    case 3: {
        x = 0;
        y = (int8_t)(-CURSOR_STEP);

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
    uint8_t buff[4];

    GetPointerData(buff);

    USBD_HID_Mouse_SendReport(&hUsbDeviceFS, buff, 4);
}

void app_usb_keyboard_send_data_start()
{
    uint8_t buff[8];

    for(int i=0;i<8;i++){
        buff[i] = 0;
    }
    USBD_HID_Keyboard_SendReport(&hUsbDeviceFS, buff, 8);
}

void app_usb_custom_send_data_start()
{
    uint8_t buff[24];

    for(int i=0;i<8;i++){
        buff[i] = 0;
    }
    USBD_HID_Custom_SendReport(&hUsbDeviceFS, buff, 8);
}

void len_init()
{
    GPIO_InitCfg_t gpio_cfg = {0};

    gpio_cfg.Mux            = GPIO_Mux0;
    gpio_cfg.Pull           = GPIO_NOPULL;
    gpio_cfg.Int            = NOT_INT;
    gpio_cfg.FunSel         = GPIO_Dx;

    gpio_cfg.Pin            = GPIO_3;
    gpio_cfg.Dir            = GPIO_DIR_OUTPUT;
    xc_gpio_init(&gpio_cfg);

}

void len_run()
{
    static uint32_t cnt = 0;
    
    if(cnt++ > 0x45500){
        cnt = 0;
        xc_gpio_toggle_pin(GPIO_3);
    }
}

int main(void)
{      
    clock_init();

    app_uart_init( );

    DEBUG("__USB_HID_MOUSE_DEMO__\n");

    /* USB Device Initialization */

    USB_DEVICE_Init( );

    len_init();

    delay_ms(1000);

    app_usb_mouse_send_data_start();
    app_usb_keyboard_send_data_start();
    app_usb_custom_send_data_start();

    while(1)
    {
        len_run();
    }
}

