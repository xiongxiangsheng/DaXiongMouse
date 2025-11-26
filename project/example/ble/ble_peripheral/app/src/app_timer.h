#ifndef _APP_TIMER_H_
#define _APP_TIMER_H_

void app_aotimer_init(uint8_t reg_idx, uint32_t us);
void app_timer_init(uint8_t reg_idx, uint32_t us, Timer_ModeTypeDef timer_mode);
uint8_t app_check_ticks(uint32_t old_ticks,uint32_t nus);
uint32_t app_get_ticks(void);

#endif

