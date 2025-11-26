#include "app_rgb.h"


#if RGB_ENABLE

#define RGB_PERIOD 2

uint8_t rgb_powerOn_operation_flag = 0;	//power on, and have not operation, and no connected. will close after 3 seconds.
uint8_t rgb_powerOn_flag = 1;			//power on, rgb will light white
uint8_t rgb_on_flag = 0;
uint8_t rgb_sniff_count = 0;
uint8_t rgb_auto_close_flag = 0;
uint16_t rgb_work_count = 0;


void RGB_init(uint8_t initLight)
{
	PWM_InitCfg_t pwm_cfg;
	
    pwm_cfg.DutyCycleAcc = 256;
    pwm_cfg.DutyCycle = initLight;
    pwm_cfg.Period = RGB_PERIOD;
    pwm_cfg.InvertDelay = 0x17;
    pwm_cfg.InvertEnable = false;
    pwm_cfg.SrcClk = PWM_CLK_SRC_32M_DIV;
    pwm_cfg.SrcEnable = PWM_EN_SEL_ALL;
    pwm_cfg.OutputPin = RGB_GREEN_IO;
	
	xc_gpio_mux_ctl(RGB_GREEN_IO,GPIO_Mux0);  		//SWCK������gpio[16]
	xc_gpio_fun_sel(RGB_GREEN_IO,PWM0);		//SWCK������ͨgpio[16]
	xc_pwm_init(RGB_GREEN_CH,&pwm_cfg);		//��ʼ��PWM0
	
	
    pwm_cfg.OutputPin = RGB_BLUE_IO;
    xc_gpio_mux_ctl(RGB_BLUE_IO,GPIO_Mux3); 
	xc_pwm_init(RGB_BLUE_CH,&pwm_cfg);	//��ʼ��PWM4  --mux=3ʱ pwm4�̶���GPIO12(swclk)�����
	
	
	pwm_cfg.OutputPin = RGB_RED_IO;
	xc_gpio_mux_ctl(RGB_RED_IO,GPIO_Mux1);  		//SWCK������gpio[16]
	xc_gpio_fun_sel(RGB_RED_IO,PWM1);		//SWCK������ͨgpio[16]
	xc_pwm_init(RGB_RED_CH,&pwm_cfg);		//��ʼ��PWM0
	
}

void RGB_Close(void)
{
	xc_pwm_dutycycle_set(RGB_GREEN_CH,0,RGB_PERIOD);//��ʼ��PWM0
	xc_pwm_dutycycle_set(RGB_BLUE_CH,0,RGB_PERIOD);
	xc_pwm_dutycycle_set(RGB_RED_CH,0,RGB_PERIOD);
}

#define RGB_JZ	1

/*white, red, yellow, green, cyan, blue, purple */
void rgb_color_sw(uint8_t backLightColor, uint8_t backLightLumin)
{
	switch(backLightColor)
	{
		case 0:
			xc_pwm_dutycycle_set(RGB_GREEN_CH,backLightLumin,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_BLUE_CH,backLightLumin,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_RED_CH,backLightLumin,RGB_PERIOD);
			break;
		case 1:
#if RGB_JZ
			xc_pwm_dutycycle_set(RGB_GREEN_CH,0,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_BLUE_CH,backLightLumin,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_RED_CH,0,RGB_PERIOD);
#else
			xc_pwm_dutycycle_set(RGB_GREEN_CH,0,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_BLUE_CH,0,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_RED_CH,backLightLumin,RGB_PERIOD);
#endif
			break;
		case 2:
#if RGB_JZ
			xc_pwm_dutycycle_set(RGB_GREEN_CH,backLightLumin,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_BLUE_CH,0,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_RED_CH,0,RGB_PERIOD);
#else
			xc_pwm_dutycycle_set(RGB_GREEN_CH,backLightLumin,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_BLUE_CH,0,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_RED_CH,backLightLumin,RGB_PERIOD);
#endif
			break;
		case 3:
#if RGB_JZ
			xc_pwm_dutycycle_set(RGB_GREEN_CH,0,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_BLUE_CH,0,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_RED_CH,backLightLumin,RGB_PERIOD);
#else
			xc_pwm_dutycycle_set(RGB_GREEN_CH,backLightLumin,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_BLUE_CH,0,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_RED_CH,0,RGB_PERIOD);
#endif
			break;
		case 4:
#if RGB_JZ
			xc_pwm_dutycycle_set(RGB_GREEN_CH,backLightLumin,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_BLUE_CH,backLightLumin,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_RED_CH,0,RGB_PERIOD);
#else
			xc_pwm_dutycycle_set(RGB_GREEN_CH,backLightLumin,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_BLUE_CH,backLightLumin,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_RED_CH,0,RGB_PERIOD);
#endif
			break;
		case 5:
#if RGB_JZ
			xc_pwm_dutycycle_set(RGB_GREEN_CH,0,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_BLUE_CH,backLightLumin,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_RED_CH,backLightLumin,RGB_PERIOD);
#else
			xc_pwm_dutycycle_set(RGB_GREEN_CH,0,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_BLUE_CH,backLightLumin,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_RED_CH,0,RGB_PERIOD);
#endif
			break;
		case 6:
#if RGB_JZ
			xc_pwm_dutycycle_set(RGB_GREEN_CH,backLightLumin,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_BLUE_CH,0,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_RED_CH,backLightLumin,RGB_PERIOD);
#else
			xc_pwm_dutycycle_set(RGB_GREEN_CH,0,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_BLUE_CH,backLightLumin,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_RED_CH,backLightLumin,RGB_PERIOD);
#endif
			break;
		default:
			break;
	}
}
void rgb_sniff_ctrl(void)
{
	static uint8_t color = 0, lumin = 0, RGB_forward_flag = 0;
	if(RGB_forward_flag == 0)
	{
		lumin++;
		if(lumin>=RGB_LIGHT_HIGH)
		{
			RGB_forward_flag = 1;
		}
	}
	else
	{
		lumin--;
		if(lumin <= 0)
		{
			RGB_forward_flag = 0;
			color++;
			if(color >= 7)
				color = 0;
		}
	}
	rgb_color_sw(color, lumin);
}
void RGB_mode_switch(uint8_t mode, uint8_t Color, uint8_t light_strenhth)
{
	switch(mode)
	{
		case RGB_OFF_MODE:
			rgb_on_flag = 0;
			xc_pwm_dutycycle_set(RGB_GREEN_CH,0,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_BLUE_CH,0,RGB_PERIOD);
			xc_pwm_dutycycle_set(RGB_RED_CH,0,RGB_PERIOD);
			break;
		case 1:
			rgb_on_flag = 1;
			switch(light_strenhth)
			{
				case 0:
					rgb_color_sw(Color, RGB_LIGHT_LOW);
					break;
				case 1:
					rgb_color_sw(Color, RGB_LIGHT_MEDIUM);
					break;
				case 2:
					rgb_color_sw(Color, RGB_LIGHT_HIGH);
					break;
			}
			break;
		case RGB_SNIFF_MODE:
			rgb_on_flag = 2;
			break;
			
	}
}
#endif //#if RGB_ENABLE
