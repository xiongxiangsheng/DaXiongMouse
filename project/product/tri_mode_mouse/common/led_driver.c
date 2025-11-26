#include "led_driver.h"
#include "Scheduler.h"

uint8_t battery_led_flag = 0;			//
uint8_t battert_led_duration = 0;		//units 0.2s
uint8_t battery_led_colour = 0;			//0-red, 1-green, 

uint8_t dpi_led_flag = 0;
byt_led_flashing_t byt_dpi_led = {0};

extern uint8_t MOUSE_DPI_LEVER;

void mode_led_driver_init(void)
{
    GPIO_InitCfg_t GPIO_InitCfg = {0};

    GPIO_InitCfg.Mux = GPIO_Mux0;
    GPIO_InitCfg.FunSel = GPIO_Dx;
    GPIO_InitCfg.Pull = GPIO_PULLDOWN;
    GPIO_InitCfg.Dir = GPIO_DIR_OUTPUT;
    GPIO_InitCfg.Int = NOT_INT;

    GPIO_InitCfg.Pin = MODE_LED_2P4G;
    xc_gpio_init(&GPIO_InitCfg);

    GPIO_InitCfg.Pin = MODE_LED_BT1;
    xc_gpio_init(&GPIO_InitCfg);

    GPIO_InitCfg.Pin = MODE_LED_BT2;
    xc_gpio_init(&GPIO_InitCfg);
    led_driver_set_led(MODE_LED_2P4G, LED_OFF);
    led_driver_set_led(MODE_LED_BT1, LED_OFF);
    led_driver_set_led(MODE_LED_BT2, LED_OFF);
}

void charge_led_driver_init(void)
{
    GPIO_InitCfg_t GPIO_InitCfg = {0};

    GPIO_InitCfg.Mux = GPIO_Mux0;
    GPIO_InitCfg.FunSel = GPIO_Dx;
    GPIO_InitCfg.Pull = GPIO_PULLDOWN;
    GPIO_InitCfg.Dir = GPIO_DIR_OUTPUT;
    GPIO_InitCfg.Int = NOT_INT;

    GPIO_InitCfg.Pin = CHARGE_LED_R;
    xc_gpio_init(&GPIO_InitCfg);

    GPIO_InitCfg.Pin = CHARGE_LED_G;
    xc_gpio_init(&GPIO_InitCfg);

    GPIO_InitCfg.Pin = CHARGE_LED_B;
    xc_gpio_init(&GPIO_InitCfg);
    led_driver_set_led(CHARGE_LED_R, LED_OFF);
    led_driver_set_led(CHARGE_LED_G, LED_OFF);
    led_driver_set_led(CHARGE_LED_B, LED_OFF);
	
	scheduler_register(byt_mouse_led_task, 200);
}

void led_driver_set_led(uint16_t pin, LED_ONOFF_TypeDef onOff)
{
    if (onOff == LED_ON)
    {
        xc_gpio_write_pin(pin, GPIO_PIN_RESET);
    }
    else
    {
        xc_gpio_write_pin(pin, GPIO_PIN_SET);
    }
}

void set_led_mouse_sensor(uint8_t lever)
{
	uint8_t* colour;

	if(lever > 6) return;
	extern uint8_t sle_pack_data_sensor[];
	colour = &sle_pack_data_sensor[(lever * 3) + 42];

	led_driver_set_led(CHARGE_LED_R, (colour[0] == 0)? LED_OFF:LED_ON);
	led_driver_set_led(CHARGE_LED_G, (colour[1] == 0)? LED_OFF:LED_ON);
	led_driver_set_led(CHARGE_LED_B, (colour[2] == 0)? LED_OFF:LED_ON);
	
//    led_driver_set_led(CHARGE_LED_R, LED_OFF);
//    led_driver_set_led(CHARGE_LED_G, LED_OFF);
//    led_driver_set_led(CHARGE_LED_B, LED_OFF);
//    switch (lever)
//    {
//    case 0:
//        led_driver_set_led(CHARGE_LED_R, LED_ON);
//        break;
//    case 1:
//        led_driver_set_led(CHARGE_LED_G, LED_ON);
//        break;
//    case 2:
//        led_driver_set_led(CHARGE_LED_B, LED_ON);
//        break;
//    case 3:
//        led_driver_set_led(CHARGE_LED_R, LED_ON);
//        led_driver_set_led(CHARGE_LED_G, LED_ON);
//        break;
//    case 4:
//        led_driver_set_led(CHARGE_LED_R, LED_ON);
//        led_driver_set_led(CHARGE_LED_B, LED_ON);
//        break;
//    case 5:
//        led_driver_set_led(CHARGE_LED_G, LED_ON);
//        led_driver_set_led(CHARGE_LED_B, LED_ON);
//        break;
//	case 6:
//		led_driver_set_led(CHARGE_LED_R, LED_ON);
//        led_driver_set_led(CHARGE_LED_G, LED_ON);
//        led_driver_set_led(CHARGE_LED_B, LED_ON);
//        break;
//    default:
//        break;
//    }
}

void byt_set_dpi_led_flash(byt_mouse_led_color color, uint8_t flash_times, uint16_t speed)
{
	byt_dpi_led.led_lead_black_flag = 1;
	byt_dpi_led.led_lead_duration = 2;
	byt_dpi_led.led_end_black_flag = 1;
	byt_dpi_led.led_end_duration = 2;
	byt_dpi_led.colour = color;
	byt_dpi_led.led_flash_toggle_times = (flash_times * 2) - 1;
	byt_dpi_led.led_flash_duration = speed;
	byt_dpi_led.dpi_led_use_flag = 1;
}

static void byt_led_dpi_off(void)
{
	led_driver_set_led(CHARGE_LED_R, LED_OFF);
    led_driver_set_led(CHARGE_LED_G, LED_OFF);
    led_driver_set_led(CHARGE_LED_B, LED_OFF);
}

static void byt_led_dpi_on(byt_mouse_led_color colour)
{
	led_driver_set_led(CHARGE_LED_R, (colour.led_R == 0)? LED_OFF:LED_ON);
	led_driver_set_led(CHARGE_LED_G, (colour.led_G == 0)? LED_OFF:LED_ON);
	led_driver_set_led(CHARGE_LED_B, (colour.led_B == 0)? LED_OFF:LED_ON);
}

void byt_mouse_led_task(void)
{
	static uint16_t task_restrict = 0;
	
	if(task_restrict)
	{
		task_restrict--;
		return;
	}
	
	if(byt_dpi_led.dpi_led_use_flag)
	{
		DEBUG(".");
		if(byt_dpi_led.led_lead_black_flag)
		{
			//set led off
			DEBUG("<");
			byt_led_dpi_off();
			task_restrict = byt_dpi_led.led_lead_duration;
			byt_dpi_led.led_lead_black_flag = 0;
		}
		else if(byt_dpi_led.led_flash_toggle_times)
		{
			DEBUG("-");
			if(byt_dpi_led.led_flash_toggle_times & 1)
			{
				//set led on (byt_dpi_led.colour)
				byt_led_dpi_on(byt_dpi_led.colour);
			}
			else
			{
				//set led off
				byt_led_dpi_off();
			}
			byt_dpi_led.led_flash_toggle_times--;
			task_restrict = byt_dpi_led.led_flash_duration;
		}
		else if(byt_dpi_led.led_end_black_flag)
		{
			//set led off
			DEBUG(">\r\n");
			byt_led_dpi_off();
			task_restrict = byt_dpi_led.led_end_duration;
			byt_dpi_led.led_end_black_flag = 0;
			byt_dpi_led.dpi_led_use_flag = 0;
			dpi_led_flag = 0;
		}
	}

	if(battery_led_flag)
	{
		if(battert_led_duration)
		{
			
			if(!battery_led_colour)
			{
				led_driver_set_led(CHARGE_LED_G, LED_OFF);
				led_driver_set_led(CHARGE_LED_B, LED_OFF);
				led_driver_set_led(CHARGE_LED_R, LED_ON);
			}
			else if(battery_led_colour == 1)
			{
				led_driver_set_led(CHARGE_LED_G, LED_ON);
				led_driver_set_led(CHARGE_LED_B, LED_OFF);
				led_driver_set_led(CHARGE_LED_R, LED_OFF);
			}
			if(--battert_led_duration == 0)
			{
				battery_led_flag = 0;
				dpi_led_flag = 0;
			}
		}
		
		return;
	}
	
	if(!dpi_led_flag)
	{
		set_led_mouse_sensor(MOUSE_DPI_LEVER);
		dpi_led_flag = 1;
	}
}
