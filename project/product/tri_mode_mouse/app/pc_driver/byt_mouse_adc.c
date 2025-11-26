/**
 * Copyright (c) @CompanyNameBeiyingTech 2024-2029. All rights reserved. \n
 *
 * Description: Beiying Mouse mouse adc source \n
 * Author: @Xiong Xiang Sheng \n
 * History: V0.10\n
 * 2025-08-11, Create file. \n
 */
//#include "rf_2_4g_main.h"
#include "xc_drv_adc.h"
#include "xc_drv_fmc_spi.h"
#include "usbd_def.h"
#include "usbd_hid_keyboard.h"
#include "usbd_hid_mouse.h"
#include "byt_mouse_adc.h"


uint16_t adc_2v48_param;
uint16_t battery_voltage;

uint8_t mouse_adc_task_id = 0xff;

void byt_mouse_adc_init(void)
{
	ADC_InitCfg_t adc_cfg ;
	
	/*----- Special Read the 2.48 v calibration value -----*/
	/*<       If the content of the parameter 
	storage area is invalid, the default assignment is 10000 >*/
	if(false == xc_adc_2v4_calibrate_read(&adc_2v48_param))
	{
		adc_2v48_param = 10000;
	}
	
	adc_cfg.Freq          = ADC_FREQ_2M;
    adc_cfg.RefVol        = ADC_REF_VOL_3_3V;
    adc_cfg.SampEdge      = ADC_SAMPEDGE_RISE;
    adc_cfg.ExtDataMode   = ADC_EXT_DATA_MODE_32BIT;
    adc_cfg.ExtEdgeSel    = ADC_EXT_EDGE_SEL_INTER;
    adc_cfg.ExtSampleNum  = ADC_EXT_SAMPLE_NUM_8;
    adc_cfg.ExtTriggerSel = ADC_EXT_TRIGGER_SEL_PWM0;  
    
    xc_adc_init(&adc_cfg);
	
	xc_adc_channel_gpio_config(ADC_CH5_PIN1);
	
}


uint8_t byt_mouse_adc_sampling(void)
{
	uint32_t integer;
    uint32_t decimal;
    uint16_t adc_val;
	
	xc_adc_enable();
	xc_adc_start_get_value( ADC_CH5_PIN1 ,&adc_val); 
	
	integer = (adc_val * 3300)/(4096 * 1000);
	decimal = (((adc_val * 3300)/(4096 * 10)) % 100);
	//integer = ((adc_val)*ADV_REF_VOLT_3_3V*100)/(1.0*4096)/100;
	//decimal = ((uint32_t)((adc_val*ADV_REF_VOLT_3_3V*100)/4096)%100);
            
	DEBUG("3.3v ref adc_vol=%d.%02d ,adc_val=%d\r\n", integer, decimal, adc_val);
	
	return decimal;
}

void byt_mouse_adc_task(void)
{
	battery_voltage = 2*byt_mouse_adc_sampling();
}
