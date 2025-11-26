#ifndef LED_DRIVER_H
#define LED_DRIVER_H

#include <stdio.h>
#include <stdbool.h>
#include "xc_drv_gpio.h"

#define MODE_LED_2P4G               GPIO_22
#define MODE_LED_BT1                GPIO_23
#define MODE_LED_BT2                GPIO_24

#define CHARGE_LED_G                GPIO_5
#define CHARGE_LED_B                GPIO_4
#define CHARGE_LED_R                GPIO_27

typedef enum
{
    LED_OFF,
    LED_ON,
} LED_ONOFF_TypeDef;

typedef struct
{
	uint8_t led_R;
	uint8_t led_G;
	uint8_t led_B;
} byt_mouse_led_color;


typedef struct
{
	uint8_t led_lead_black_flag;
	uint8_t led_lead_duration;
	uint8_t led_end_black_flag;
	uint8_t led_end_duration;
	uint8_t dpi_led_use_flag;
	byt_mouse_led_color colour;
	uint16_t led_flash_toggle_times;
	uint16_t led_flash_duration;
} byt_led_flashing_t;


void byt_set_dpi_led_flash(byt_mouse_led_color color, uint8_t flash_times, uint16_t speed);
void byt_mouse_led_task(void);

void mode_led_driver_init(void);
void charge_led_driver_init(void);
void led_driver_set_led(uint16_t pin, LED_ONOFF_TypeDef onOff);
void set_led_mouse_sensor(uint8_t lever);
#endif
