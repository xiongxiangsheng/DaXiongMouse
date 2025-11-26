#include "app_led.h"
#include "app_sys_config.h"


uint8_t led_strats_flag = 0;
T_SWITCH_STATE  Led_Switch;
volatile uint16_t Led_Pair_Timer_Count = 0;

uint8_t LED_display_flag = 0;
uint32_t IONumber = 0;
uint32_t OnTimeMax = 0;
uint32_t OffTimeMax = 0;
uint32_t CircleTimeMax = 0;
uint32_t ledDisplayCount = 0;
static uint16_t CircleTime = 0;


void Led_Gpio_Init(void)
{
#ifdef NUMLOCK_LED
    xc_gpio_mux_ctl(NUMLOCK_LED,GPIO_Mux0);
	xc_gpio_direction_config(NUMLOCK_LED,GPIO_DIR_OUTPUT);
	xc_gpio_write_pin(NUMLOCK_LED,GPIO_PIN_RESET);
#endif

#ifdef SCROLL_LED
    xc_gpio_mux_ctl(SCROLL_LED,GPIO_Mux0);//
	xc_gpio_direction_config(SCROLL_LED,GPIO_DIR_OUTPUT);
	xc_gpio_write_pin(SCROLL_LED,GPIO_PIN_RESET);
#endif

#ifdef CAPS_LED
  xc_gpio_mux_ctl(CAPS_LED,GPIO_Mux0);
	xc_gpio_fun_sel(CAPS_LED,GPIO_Dx);       
	xc_gpio_pull_config(CAPS_LED,GPIO_PULLUP);
	xc_gpio_direction_config(CAPS_LED,GPIO_DIR_OUTPUT);
	xc_gpio_write_pin(CAPS_LED,GPIO_PIN_RESET);
#endif

#ifdef POWER_ON_LED
    xc_gpio_mux_ctl(POWER_ON_LED,GPIO_Mux0);//
	xc_gpio_direction_config(POWER_ON_LED,GPIO_DIR_OUTPUT);
	xc_gpio_write_pin(POWER_ON_LED,GPIO_PIN_RESET);
#endif

#ifdef PAIR_LED
  xc_gpio_mux_ctl(PAIR_LED,GPIO_Mux0);
	xc_gpio_fun_sel(PAIR_LED,GPIO_Dx);       
	xc_gpio_pull_config(PAIR_LED,GPIO_PULLUP);
	xc_gpio_direction_config(PAIR_LED,GPIO_DIR_OUTPUT);
	xc_gpio_write_pin(PAIR_LED,GPIO_PIN_RESET);
#endif

#ifdef PAIR_LED1
    xc_gpio_mux_ctl(PAIR_LED1,GPIO_Mux0);//IO:0-35
	xc_gpio_direction_config(PAIR_LED1,GPIO_DIR_OUTPUT);
	xc_gpio_write_pin(PAIR_LED1,GPIO_PIN_RESET);
#endif

#ifdef PAIR_LED2
    xc_gpio_mux_ctl(PAIR_LED2,GPIO_Mux0);//IO:0-35
	xc_gpio_direction_config(PAIR_LED2,GPIO_DIR_OUTPUT);
	xc_gpio_write_pin(PAIR_LED2,GPIO_PIN_RESET);
#endif

#ifdef LOW_POWER_LED
  xc_gpio_mux_ctl(LOW_POWER_LED,GPIO_Mux0);
	xc_gpio_fun_sel(LOW_POWER_LED,GPIO_Dx);       
	xc_gpio_pull_config(LOW_POWER_LED,GPIO_PULLUP);
	xc_gpio_direction_config(LOW_POWER_LED,GPIO_DIR_OUTPUT);
	xc_gpio_write_pin(LOW_POWER_LED,GPIO_PIN_RESET);
#endif
}

void Led_All_On(void)
{
#ifdef NUMLOCK_LED
	xc_gpio_write_pin(NUMLOCK_LED,GPIO_PIN_SET);
#endif

#ifdef CAPS_LED
	xc_gpio_write_pin(CAPS_LED,GPIO_PIN_SET);
#endif

#ifdef SCROLL_LED
	xc_gpio_write_pin(SCROLL_LED,GPIO_PIN_SET);
#endif

#ifdef POWER_ON_LED
	xc_gpio_write_pin(POWER_ON_LED,GPIO_PIN_SET);
#endif

#ifdef PAIR_LED
	xc_gpio_write_pin(PAIR_LED,GPIO_PIN_SET);
#endif

#ifdef PAIR_LED1
	xc_gpio_write_pin(PAIR_LED1,GPIO_PIN_SET);
#endif

#ifdef PAIR_LED2
	xc_gpio_write_pin(PAIR_LED2,GPIO_PIN_SET);
#endif

#ifdef LOW_POWER_LED
	xc_gpio_write_pin(LOW_POWER_LED,GPIO_PIN_SET);
#endif
}

void Led_All_Off(void)
{
#ifdef NUMLOCK_LED
	xc_gpio_write_pin(NUMLOCK_LED,GPIO_PIN_RESET);
#endif

#ifdef CAPS_LED
	xc_gpio_write_pin(CAPS_LED,GPIO_PIN_RESET);
#endif

#ifdef SCROLL_LED
	xc_gpio_write_pin(SCROLL_LED,GPIO_PIN_RESET);
#endif

#ifdef POWER_ON_LED
	xc_gpio_write_pin(POWER_ON_LED,GPIO_PIN_RESET);
#endif

#ifdef PAIR_LED
	xc_gpio_write_pin(PAIR_LED,GPIO_PIN_RESET);
#endif

#ifdef PAIR_LED1
	xc_gpio_write_pin(PAIR_LED1,GPIO_PIN_RESET);
#endif

#ifdef PAIR_LED2
	xc_gpio_write_pin(PAIR_LED2,GPIO_PIN_RESET);
#endif
#ifdef LOW_POWER_LED
	xc_gpio_write_pin(LOW_POWER_LED,GPIO_PIN_RESET);
#endif
}

void Led_Caps_Numlock_Scroll(uint16_t led_starts)
{
#ifdef NUMLOCK_LED
    if(led_starts&0x01)
    {
		xc_gpio_write_pin(NUMLOCK_LED,GPIO_PIN_SET);
    }
    else
    {
		xc_gpio_write_pin(NUMLOCK_LED,GPIO_PIN_RESET);
    }
#endif

#ifdef CAPS_LED
    if(led_starts&0x02)
    {
		xc_gpio_write_pin(CAPS_LED,GPIO_PIN_SET);
    }
    else
    {
		xc_gpio_write_pin(CAPS_LED,GPIO_PIN_RESET);
    }
#endif

#ifdef SCROLL_LED
    if(led_starts&0x04)
    {
		xc_gpio_write_pin(SCROLL_LED,GPIO_PIN_SET);
    }
    else
    {
		xc_gpio_write_pin(SCROLL_LED,GPIO_PIN_RESET);
    }
#endif
}

void Led_CAPS_Off(void)
{
#ifdef CAPS_LED
	xc_gpio_write_pin(CAPS_LED,GPIO_PIN_RESET);
#endif
}

void Led_LowPower_Start(void)
{
    if(Led_Switch.bit.Led_LowPower_Timer_State == 0)
    {
        if(Led_Switch.bit.Led_LowPower_State == LED_OFF)
        {
#ifdef LOW_POWER_LED
			xc_gpio_write_pin(LOW_POWER_LED,GPIO_PIN_SET);
#else
            Led_All_On();
#endif
            Led_Switch.bit.Led_LowPower_State = LED_ON;
			
            //Init_Timer(3,16384 * LOW_POWER_TIME);
        }
        else
        {
#ifdef LOW_POWER_LED
			xc_gpio_write_pin(LOW_POWER_LED,GPIO_PIN_RESET);
#else
            Led_All_Off();
#endif
            Led_Switch.bit.Led_LowPower_State = LED_OFF;
			
            //Init_Timer(3,16384 * LOW_POWER_TIME);
        }
        Led_Switch.bit.Led_LowPower_Timer_State = 1;
    }
}

void Led_LowPower_Stop(void)
{
    if(Led_Switch.bit.Led_LowPower_State == LED_ON)
    {
        Led_Switch.bit.Led_LowPower_State = LED_OFF;
#ifdef LOW_POWER_LED
		xc_gpio_write_pin(LOW_POWER_LED,GPIO_PIN_RESET);
#endif
        Led_Switch.bit.Led_LowPower_Timer_State = 0;
//        xc_timer_stop(TIMER3_IDX);
    }
}

void LedDispalySetting(uint32_t IO,uint32_t OnTime,uint32_t OffTime,uint32_t CircleTime)
{
    if(IONumber != IO)
    {
        if(IO!=0xff)
        {
			xc_gpio_write_pin(IONumber,GPIO_PIN_RESET);
        }
        else
        {
            Led_All_Off();
        }
        IONumber = IO;
    }
    OnTimeMax = OnTime/2;
    OffTimeMax = OffTime/2;
    CircleTimeMax = CircleTime;
    ledDisplayCount = 0;
}
void LedDispalyClose(uint32_t IO)
{
    IONumber = IO;
    OnTimeMax = 0;
    OffTimeMax = 0;
    CircleTimeMax = 0;
    ledDisplayCount = 0;
    CircleTime = 0;
    if(IO!=0xff)
    {
		xc_gpio_write_pin(IONumber,GPIO_PIN_RESET);
    }
    else
    {
        Led_All_Off();
    }
}
void LedDisplay(void)
{
    if(OnTimeMax != 0)
    {
        if(CircleTime%2 == 0)
        {
            if(IONumber!=0xff)
            {
				xc_gpio_write_pin(IONumber,GPIO_PIN_RESET);
            }
            else
            {
                Led_All_Off();
            }
            Led_Switch.bit.Led_Power_State = LED_ON;
            if(ledDisplayCount <= OnTimeMax)
                return;
        }
        else
        {
            if(IONumber!=0xff)
            {
				xc_gpio_write_pin(IONumber,GPIO_PIN_SET);
            }
            else
            {
                Led_All_On();
            }
            Led_Switch.bit.Led_Power_State = LED_OFF;
            if(ledDisplayCount <= OffTimeMax)
                return;
        }
        ledDisplayCount = 0;
        CircleTime++;
        if(CircleTime >= CircleTimeMax)
        {
            LED_display_flag = 0;
            CircleTime = 0;
            IONumber = 0;
            OnTimeMax = 0;
            OffTimeMax = 0;
            CircleTimeMax = 0;
        }
    }
}

void Channel_Power_led_off(void)
{
    if(flash_buff.channelBuff == 0)
    {
#ifdef PAIR_LED
		xc_gpio_write_pin(PAIR_LED,GPIO_PIN_RESET);//tick 2.53ms 180s
#endif
    }
    else if(flash_buff.channelBuff == 1)
    {
#ifdef PAIR_LED1
		xc_gpio_write_pin(PAIR_LED1,GPIO_PIN_RESET);//tick 2.53ms 180s
#endif
    }
    else
    {
#ifdef PAIR_LED2
		xc_gpio_write_pin(PAIR_LED2,GPIO_PIN_RESET);//tick 2.53ms 180s
#endif
    }
}


void Channel_Power_led_on(void)
{
    if(flash_buff.channelBuff == 0)
    {
#ifdef PAIR_LED
		xc_gpio_write_pin(PAIR_LED,GPIO_PIN_SET);//tick 2.53ms 180s
#endif
    }
    else if(flash_buff.channelBuff == 1)
    {
#ifdef PAIR_LED1
		xc_gpio_write_pin(PAIR_LED1,GPIO_PIN_SET);//tick 2.53ms 180s
#endif
    }
    else
    {
#ifdef PAIR_LED2
		xc_gpio_write_pin(PAIR_LED2,GPIO_PIN_SET);//tick 2.53ms 180s
#endif
    }
}

void Channel_Switcher_led(void)
{
    if(flash_buff.channelBuff == 0)
    {
#ifdef PAIR_LED
        LedDispalySetting(PAIR_LED,40,40,5);//tick 2.53ms 180s
#endif
    }
    else if(flash_buff.channelBuff == 1)
    {
#ifdef PAIR_LED1
        LedDispalySetting(PAIR_LED1,40,40,5);//tick 2.53ms 180s
#endif
    }
    else
    {
#ifdef PAIR_LED2
        LedDispalySetting(PAIR_LED2,40,40,5);//tick 2.53ms 180s
#endif
    }
}

void Channel_Switcher_pri_led(void)
{
    if(flash_buff.channelBuff == 0)
    {
#ifdef PAIR_LED
        LedDispalySetting(PAIR_LED,197,197,360);//tick 2.53ms 180s
#endif
    }
    else if(flash_buff.channelBuff == 1)
    {
#ifdef PAIR_LED1
        LedDispalySetting(PAIR_LED1,197,197,360);//tick 2.53ms 180s
#endif
    }
    else
    {
#ifdef PAIR_LED2
        LedDispalySetting(PAIR_LED2,197,197,360);//tick 2.53ms 180s
#endif
    }
}



