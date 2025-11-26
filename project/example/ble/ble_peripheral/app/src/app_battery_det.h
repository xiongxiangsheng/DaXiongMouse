#ifndef _APP_BATTERY_DET_H_
#define _APP_BATTERY_DET_H_



#define ADC_ACTION_FULL         				2710   //3.3V
//#define ADC_ACTION_LOW          				20    //以电量百分比%20为低电压
#define ADC_ACTION_SHUTDOWN     		1700//2080   //关机电压1.9V左右
#define ADC_ACTION_RATIO        				(ADC_ACTION_FULL-ADC_ACTION_SHUTDOWN)   //电压差转百分比

#define BAT_ADC_DETECT_CH					ADC_CH8_NOPIN


#define BAT_ADC_REF_VOL						ADC_REF_VOL_2_48V//ADC_REF_VOL_2_48V


extern uint8_t bat_level;


void app_battery_check_init(void);
void app_battery_level_trans(uint16_t bat_adc_val,uint8_t* current_bat_level);
uint8_t app_battery_level_get(void);
void app_ble_update_bat_level(void);


#endif


