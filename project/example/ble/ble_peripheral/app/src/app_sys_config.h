#ifndef __APP_SYS_CONFIG_H__
#define __APP_SYS_CONFIG_H__

#include    <stdio.h>
#include    <string.h>
#include 	<stdlib.h>
#include 	"xc6xxx.h"
#include 	"app_keyboard.h"
#include 	"xc_drv_timer.h"
#include    "xc_drv_adc.h"
//#include 	"xc_drv_fmc_spi.h"
#include 	"app_led.h"
#include 	"app_key.h"
#include 	"app_key_buffer.h"
#include 	"app_hid.h"
#include 	"app_battery_det.h"
#include 	"app_hid_send_manage.h"
#include 	"ota_flash_interface.h"
#include 	"ota_protocol.h"
#include 	"app_user_ble.h"
#include	"app_user_2_4g.h"




/*多通道使能*/
#define MULTI_CHANNEL						0				//多通道
/*触摸板*/
#define TOUCHPAD_ENABLE						0				//触摸板
/*按键PIN序使能*/
#define XINCHIP_KEY_DEBUG_PIN  				1		

#define KEY   33  				  

#define PAIR_LED						22		//BT灯34
#define CAPS_LED						23		//caps灯23
//#define NUMLOCK_LED					33		//numlock灯
#define LOW_POWER_LED			  24		//低电灯33




/*未使用到的IO进行处理，设置为输入下拉*/
#define NOT_CAN_GPIO  					0				//未使用的IO口处理

#if NOT_CAN_GPIO
#define NOT_GPIO1       				22
//#define NOT_GPIO2       24
//#define NOT_GPIO3       23
//#define NOT_GPIO4       22
//#define NOT_GPIO5       33
//#define NOT_GPIO6       32
#endif


/*开启uart_printf打印测试*/
#define DEBUG_ON       				1			//串口测试，检测程序是否正常运行
/*更改蓝牙的连接参数*/
#define KEYBD_LAT_CNT  				39		    //39个包 响应一个包,可降低功耗
#define KEYBD_TIMEOUT        		2000   //20s timeout 
/*对码时间180S*/
#define WORK_TIME 					600			//休眠时间10min
/*ADC检测*//*ADC检测*/
#define ADV_TIME 					20			//上电广播时间
#define KEY_ADV_TIME 				180			//对码时间
/*ADC检测*/
//#define ADC_ACTION  							//ADC检测使能
//#define ADC_ACTION_CHANGLE  		3			//ADC检测通道
//#define ADC_ACTION_GPIO  			18			//ADC检测IO



#define	BAT_LEVEL_DETECT_EN				1
/*电池检测方式 1锂电池 0干电池*/
#define ADC_ACTION_DETECTION         	1
/*电池电压*/

#if ADC_ACTION_DETECTION
#define ADC_ACTION_FULL         2361   //4.2V
#define ADC_ACTION_LOW          15    //以电量百分比%15为低电压   
#define ADC_ACTION_SHUTDOWN     1756   //关机电压3.1V左右
#define ADC_ACTION_RATIO        (ADC_ACTION_FULL-ADC_ACTION_SHUTDOWN)   //电压差转百分比
#else
#define ADC_ACTION_FULL         4080   //3.0V
#define ADC_ACTION_LOW          20    //以电量百分比%20为低电压
#define ADC_ACTION_SHUTDOWN     1023//2080   //关机电压1.7V左右
#define ADC_ACTION_RATIO        (ADC_ACTION_FULL-ADC_ACTION_SHUTDOWN)   //电压差转百分比
#endif

#define BAT_ADC_DETECT_CH		ADC_CH8_NOPIN



#define CHANNLE_SWITCH_DOING        1
#define CHANNLE_SWITCH_WILL_DONE    2



#define KEYBOARD_RUN				0
#define KEYBOARD_IDEL				1
#define KEYBOARD_SLEEP			2
#define KEYBOARD_ADV				3



typedef enum
{
	MODE_2_4G=0, /*2.4G */
	MODE_BLE, /*BLE */
	MODE_USB,
}RF_MODE_TypeDef;




//用来保存键盘用户数据
#define FLASH_128K					131072//128*1024
#define FLASH_256K					262144//256*1024
#define FLASH_512K					524288//512*1024
#define FLASH_1M					1048576//1024*1024

#define FLASH_SIZE					FLASH_128K
	
#define FLASH_RAMDOM_MAC 			(FLASH_SIZE - 512)//62*4096
	
#define BLE_NVDS_FLASH_ADDRESS		(FLASH_SIZE - 2*1024)
	
	
	
#define     	__write_hw_reg32(reg,val)  ((*(reg)) = (val))
#define     	__read_hw_reg32(reg, val)  ((val) = (*(reg)))  
	
//////////////////////////deep sleep//////////////////////////
#define		RTC_BASE						0x40002000
#define		PWKEY_EDGE						((volatile unsigned *)(RTC_BASE + 0x005C))
#define		PWKEY_EN						((volatile unsigned *)(RTC_BASE + 0x0060))
#define		PWRKEY_CTRL2					((volatile unsigned *)(RTC_BASE + 0x0064))
#define		AO_GPIO_CTL						((volatile unsigned *)(RTC_BASE + 0x0048))
#define		PWKEYIO_OUT_ENABLE		((volatile unsigned *)(RTC_BASE + 0x0068))
#define		PWKEYIO_OUT_VALUE			((volatile unsigned *)(RTC_BASE + 0x006C))	

#define		PWRKEY_OUT2					((volatile unsigned *)(RTC_BASE + 0x00A4))
	

extern uint8_t phone_type;
extern uint8_t addr_type;
extern uint8_t manual_pair_flag;
extern char g_conn_stat;

extern volatile  unsigned int GulSystickCount;
extern volatile  uint8_t Led_Pair_Timer_State;
extern volatile  uint8_t Led_Power_State;
extern flash_buff_t flash_buff;
void deepsleep_gpio_wkup(void);

//extern int uart_printf(const char *fmt,...);

#endif  //__APP_SYS_CONFIG_H__
