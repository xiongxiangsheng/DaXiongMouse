
#ifndef __SLEEP__
#define __SLEEP__

void system_sleep_init(void);
void system_lightsleep_cfg(void);
void lowpower_driver_close(void);
void sleep_init(void);
void sleep_schedule(void);
void ble_mcu_deepsleep(void);
void xc_mouse_gpio_sleep_config(void);


#endif /* __SLEEP__ */ 
