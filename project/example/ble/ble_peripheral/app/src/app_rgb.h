#ifndef _RGB_H_
#define _RGB_H_
#include "app_keyboard.h"
#include "xc_drv_timer.h"
#include "hci.h"
#include "xc_drv_pwm.h"
#include "app_sys_config.h"

#if RGB_ENABLE

extern uint8_t rgb_powerOn_operation_flag;
extern uint8_t rgb_powerOn_flag;
extern uint8_t rgb_on_flag;
extern uint8_t rgb_sniff_count;
extern uint8_t rgb_auto_close_flag;
extern uint16_t rgb_work_count;

#define	RGB_GREEN_IO		GPIO_1
#define	RGB_GREEN_CH		PWM0_IDX
#define	RGB_BLUE_IO			GPIO_12	//SWCK		pin45	PWM4
#define	RGB_BLUE_CH			PWM4_IDX	//SWCK		pin45	PWM4
#define	RGB_RED_IO			GPIO_13	//SWD		pin44	PWM5
#define	RGB_RED_CH			PWM1_IDX	//SWD		pin44	PWM5


enum {
    RGB_OFF_MODE = 0,
    RGB_ON_MODE,
    RGB_SNIFF_MODE,
};

enum {
    RGB_LIGHT_OFF    = 0,
    RGB_LIGHT_LOW    = 10,
    RGB_LIGHT_MEDIUM = 30,
    RGB_LIGHT_HIGH   = 60,
};

typedef struct {
    int rgb_mode;
    int rgb_color;
    int rgb_light_level;
} rgb_info;




void RGB_init(uint8_t initLight);
void RGB_Close(void);
void RGB_mode_switch(uint8_t mode, uint8_t Color, uint8_t light_strenhth);
void rgb_color_sw(uint8_t backLightColor, uint8_t backLightLumin);
void rgb_sniff_ctrl(void);

#endif  //#if RGB_ENABLE

#endif

