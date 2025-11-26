#ifndef _LED_H_
#define _LED_H_
#include "app_keyboard.h"
#include "xc_drv_timer.h"
#include "hci.h"
#include "xc_drv_adc.h"



///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////????????
//#define FLASH_RAMDOM_MAC 			62*4096
void Led_Gpio_Init(void);
void Led_Pair_On(void);
void Led_Pair_Off(void);
void Led_CAPS_On(void);
void Led_CAPS_Off(void);
void Led_Power_On(void);
void Led_Power_Off(void);
void Led_Pair_Flicker_Start(void);
void Led_Pair_Flicker_Stop(void);
void Led_LowPower_Start(void);
void Led_LowPower_Stop(void);
void Led_All_Off(void);

int save_flash_buf(void);
void Led_Caps_Numlock_Scroll(uint16_t led_starts);
void Channel_Switcher_pri_led(void);
void Channel_Switcher_led(void);
void Channel_Power_led_on(void);
void Channel_Power_led_off(void);
#define LED_ON 1
#define LED_OFF 0

extern uint32_t ledDisplayCount;
extern uint8_t LED_display_flag;
//extern uint8_t LowPower_State;
extern uint8_t led_strats_flag;


void LedDispalySetting(uint32_t IO,uint32_t OnTime,uint32_t OffTime,uint32_t CircleTime);
void LedDispalyClose(uint32_t IO);
void LedDisplay(void);


typedef union
{
    uint32_t data;
    struct
    {
        uint32_t Led_Pair_Timer_State		: 1;
        uint32_t Led_pair_state				: 1;
        uint32_t Led_Power_3s_state			: 1;
        uint32_t Led_Power_State			: 1;
        uint32_t Led_LowPower_State			: 1;
        uint32_t Led_LowPower_Timer_State	: 1;
        uint32_t Led_DeepSleep_Timer_State	: 1;
        uint32_t msg_reserved				: 26;// £”‡bit
    } bit;
} T_SWITCH_STATE;


//ADC Check
typedef enum
{
    ADC_IDLE,
    ADC_WAITING,
    ADC_WORKING,
} T_ADC_STATE;

extern T_SWITCH_STATE  Led_Switch;
extern volatile uint16_t Led_Pair_Timer_Count;
extern char g_conn_stat;
extern uint8_t adv_data_len;
extern uint8_t scanresp_data_len;
extern uint8_t adv_data[];
extern const uint8_t scanresp_data[];
extern uint8_t Flash_Update_State;


#endif
