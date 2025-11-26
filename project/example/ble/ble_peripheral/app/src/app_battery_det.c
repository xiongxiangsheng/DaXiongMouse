#include "xc_drv_adc.h"
#include "app_battery_det.h"
#include "app_task.h"
#include "app_sys_config.h"


uint8_t bat_level = 0;

#if BAT_LEVEL_DETECT_EN

uint8_t calculate_bat_level = 0;
uint16_t adc_2v48_param;

extern bool xc_adc_2v4_calibrate_read(uint16_t * adc_calibrate);
/**
**************************************************************************************
 * @brief       adc_data_average
 * @details     Calculate the average of a set of data
 * @param[in]   data : The data to be averaged    len : Take the number of averages
 * @param[out]	void
 * @retval      average    
***************************************************************************************
*/
uint16_t adc_data_average(uint16_t *data, uint16_t len)
{
    uint16_t add_cnt   = 0;
    uint32_t sum_data  = 0;
	uint16_t average_data  = 0;
	uint32_t max_adc_data = 0;
	uint32_t min_adc_data = 0xffffffff;

    for (int i = 0; i < len; i++) {
        sum_data += data[i];
        add_cnt++;
		if (max_adc_data < data[i])
			max_adc_data = data[i];
		
		if (min_adc_data > data[i])
			min_adc_data = data[i];
    }
	
    if (0 == add_cnt)
	{
        average_data = 0xffff;
	}
	else if (add_cnt <= 2)
	{
		min_adc_data = 0;
		max_adc_data = 0;
		average_data = sum_data/add_cnt;
	}else{
		sum_data = sum_data - min_adc_data - max_adc_data;
		average_data = sum_data/(add_cnt - 2);
	}

    return average_data;
}

/**
**************************************************************************************
 * @brief       app_bat_average
 * @details     Calculate the average of a set of data
 * @param[in]   data : The data to be averaged    len : Take the number of averages
 * @param[out]	void
 * @retval      average    
***************************************************************************************
*/
uint16_t app_bat_average(uint16_t *data, uint8_t len)
{
	uint16_t max_val = 0;
	uint16_t min_val = 0xffff;
	uint32_t sum_val = 0;
	
	if (!len)
	{
		return 0;
	}

	for(uint8_t i = 0; i < len; i++)
	{
		sum_val += data[i];
		if (max_val < data[i])
		{
			max_val = data[i];
		}
		if (min_val > data[i])
		{
			min_val = data[i];
		}
	}
	if (len > 2)
	{
		sum_val = sum_val - max_val - min_val;
		sum_val = sum_val/(len - 2);
	}
	else
	{
		sum_val = sum_val / len;
	}
	
	return sum_val;
}

void bat_adc_start_get_value(ADC_ChannelTypeDef_t Channel, uint16_t *adc_val)
{
    uint32_t val;
    ADC_FIFO_TypeDef_t *fifo_val = NULL;
    uint32_t time_out            = 100000;
    uint8_t adc_count            = 0;
	uint16_t bat_adc_value[2 * ADC_FIFO_DOUT_LEN] = {0};

    adc_main_ctl__adc_en__setf(ADC_MAIN_CTL_ADC_EN_DISABLE);

    adc_chan_ctl__select_chan__setf(Channel);

    adc_fifo_ctl__read_req_thresh__setf(ADC_FIFO_CTL_READ_REQ_THRESH_LEN_8);

    xc_adc_fifo_flush();

    adc_int_set(adc_int_get());

    adc_main_ctl__adc_en__setf(ADC_MAIN_CTL_ADC_EN_ENABLE);

    val = adc_int_raw_get();

    while (((val & ADC_INT_READ_REQ_INT_SET) != ADC_INT_READ_REQ_INT_SET) &&
           time_out) {
        __nop();

        val = adc_int_raw_get();
        time_out--;
    }

    adc_main_ctl__adc_en__setf(ADC_MAIN_CTL_ADC_EN_DISABLE);

    fifo_val = (ADC_FIFO_TypeDef_t *)&val;

	for (int t = 0; t < ADC_FIFO_CTL_READ_REQ_THRESH_LEN_8; t++) {
        val = adc_fifo_get();

        if (fifo_val->chanel_1 != fifo_val->chanel_2) {
			//DEBUG("channel error :%d\n", t);
            continue;
        }

        if (fifo_val->chanel_1 != Channel) {
            //DEBUG("channel error :%d\n", t);
            continue;
        }

        bat_adc_value[adc_count++] = fifo_val->value_1;
        bat_adc_value[adc_count++] = fifo_val->value_2;
    }
	if (adc_count > 4)
	{
		*adc_val = adc_data_average(&bat_adc_value[4], adc_count - 4);
	}
	
	if (BAT_ADC_REF_VOL == ADC_REF_VOL_2_48V && adc_2v48_param)
	{
		*adc_val = (*adc_val) *adc_2v48_param/10000;
	}
}


/**
**************************************************************************************
 * @brief       app_battery_adc_init
 * @details     ADC initialization to capture the battery voltage
 * @param[in]   void
 * @param[out]	void 
***************************************************************************************
*/
void app_battery_adc_init(void)
{
	  ADC_InitCfg_t adc_cfg ;
	
    adc_cfg.Freq          = ADC_FREQ_4M;
    adc_cfg.RefVol        = BAT_ADC_REF_VOL;
    adc_cfg.SampEdge      = ADC_SAMPEDGE_RISE;
    adc_cfg.ExtDataMode   = ADC_EXT_DATA_MODE_32BIT;
    adc_cfg.ExtEdgeSel    = ADC_EXT_EDGE_SEL_INTER;
    adc_cfg.ExtSampleNum  = ADC_EXT_SAMPLE_NUM_8;
    adc_cfg.ExtTriggerSel = ADC_EXT_TRIGGER_SEL_PWM0;  
    
    xc_adc_init(&adc_cfg);
}
	

/**
**************************************************************************************
 * @brief       app_battery_check_init
 * @details     ADC initialization to capture the battery voltage
 * @param[in]   void
 * @param[out]	void 
***************************************************************************************
*/
void app_battery_check_init(void)
{
	  ADC_InitCfg_t adc_cfg ;
	
    adc_cfg.Freq          = ADC_FREQ_4M;
    adc_cfg.RefVol        = BAT_ADC_REF_VOL;
    adc_cfg.SampEdge      = ADC_SAMPEDGE_RISE;
    adc_cfg.ExtDataMode   = ADC_EXT_DATA_MODE_32BIT;
    adc_cfg.ExtEdgeSel    = ADC_EXT_EDGE_SEL_INTER;
    adc_cfg.ExtSampleNum  = ADC_EXT_SAMPLE_NUM_8;
    adc_cfg.ExtTriggerSel = ADC_EXT_TRIGGER_SEL_PWM0;  
    
    xc_adc_init(&adc_cfg);

		if(false == xc_adc_2v4_calibrate_read(&adc_2v48_param))
		{
			adc_2v48_param = 10000;
		}
		
//		bat_level = app_battery_level_get();
		bat_level = 25;
		printf("app_battery_check_init bat_level=%d\r\n",bat_level);
}

/**
**************************************************************************************
 * @brief       app_battery_level_trans
 * @details     Battery level detection
 * @param[in]   bat_adc_val  ：ADC  value
 * @param[out]	void 
***************************************************************************************
*/
void app_battery_level_trans(uint16_t bat_adc_val,uint8_t* current_bat_level)
{
		uint16_t current_value = 0;

		current_value = bat_adc_val;

		if(current_value > ADC_ACTION_FULL)	//实测
		{
				*current_bat_level = 100;
		}
		else if(current_value < ADC_ACTION_SHUTDOWN)//实测
		{
				*current_bat_level = 0;
		}
		else
		{
				*current_bat_level = ((current_value - ADC_ACTION_SHUTDOWN)*100/(ADC_ACTION_FULL-ADC_ACTION_SHUTDOWN));
		}

#if (DEBUG_ON == 1)
        printf("scan_value = %d,calculate_bat_level=%d\n",current_value,*current_bat_level);
#endif
}

/**
**************************************************************************************
 * @brief       app_ble_update_bat_level
 * @details     Periodically scan the battery level
 * @param[in]   void
 * @param[out]	void 
***************************************************************************************
*/
void app_ble_update_bat_level(void)
{
	if (app_env.slave_connected)
	{
		printf("app_batt_send_lvl\r\n");
		app_batt_send_lvl(app_env.slave_conidx,bat_level);
	}
}

/**
**************************************************************************************
 * @brief       app_battery_level_get
 * @details     Periodically scan the battery level
 * @param[in]   void
 * @param[out]	void 
***************************************************************************************
*/
uint8_t app_battery_level_get(void)
{
	uint16_t temp_value[5] = {0};
	static uint16_t value=0;
	
	app_battery_adc_init();
	
	for(uint8_t i=0;i<5;i++)
	{
		bat_adc_start_get_value( BAT_ADC_DETECT_CH ,&temp_value[i]);
	}
	
	value=app_bat_average(temp_value,5);
	
	app_battery_level_trans(value,&calculate_bat_level);
	
	return calculate_bat_level;
}


#endif  //#if BAT_LEVEL_DETECT_EN

