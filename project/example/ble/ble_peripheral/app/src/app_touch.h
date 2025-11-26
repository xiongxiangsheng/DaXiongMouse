#ifndef _CST128_H_
#define _CST128_H_
#include "app_keyboard.h"
#include "xc_drv_timer.h"
#include "hci.h"
#include "app_led.h"


//typedef
extern uint8_t mouseBuff[5];
extern uint8_t touchPadDataBuff[6];
extern struct touchpad_event touchpad;
extern uint8_t touchPadFlag;
extern uint8_t touchPadOFFFlag;
extern uint8_t manualTouchPadOFFFlag;

#define	CST128_POWER	GPIO_6	//pin1
#define	CST128_SDA		GPIO_8	//pin42
#define	CST128_SCL		GPIO_7	//pin43
#define	CST128_INT		GPIO_9	//pin41


void soft_iic_init(void);
void soft_iic_start(void);
uint8_t syd9557m_get_ndata(uint8_t *buf, uint8_t data_len);
void dataTransToMouse(uint8_t *buf);
void touchPad_PowerOff(void);
void touchPad_PowerOn(void);
#endif

