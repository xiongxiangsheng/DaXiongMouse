#ifndef _KEY_H_
#define _KEY_H_
#include "app_sys_config.h"


void Key_Gpio_Init(void);
void Key_Scan(void);
void Key_Handle(void);

//KEY STATE
typedef enum
{
    KEY_NULL,
    KEY_PRESS,
} KEY_CODE_STATE;

typedef enum //FLASH
{
    FLASH_NO_ACTION,
    FLASH_EARSE,
    FLASH_WRITE,
} T_FLASH_STATE;
typedef enum
{
    FLASH_LOWPOWER_IDLE,
    FLASH_LOWPOWER_WRITE,
    FLASH_LOWPOWER_WAIT,
    FLASH_LOWPOWER_SLEEP,
} L_FLASH_STATE;
#endif

