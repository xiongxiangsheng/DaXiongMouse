#include "app_key.h"
#include "app_led.h"
#include "app_task.h"


extern void all_key_up(void);

volatile uint8_t Key_Press_State = 0;
uint16_t press_count = 0;
uint8_t KEY_PRESS_1 = 0;


void Key_Scan(void)
{

}


void my_gap_advertisements(uint8_t *addr)
{
	DEBUG("%s Wait for perfection\n",__func__);
}

void Key_Handle(void)
{

}

