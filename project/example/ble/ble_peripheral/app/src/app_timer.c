#include "xc_drv_timer.h"
#include "app_led.h"
#include "app_key.h"
#include "app_timer.h"
#include "app_task.h"

extern uint8_t rf_switch_mode;
extern uint8_t power_on_LED;
volatile uint8_t  timer0_happen_flag=0;
extern bool rf_send_timer_flag;


/**
 * @brief       aotimer0_callback
 * @details     AOTimer0 handler callback function
 * @param       void *context
 * @retval      void	
 */
__RAM_CODE void aotimer0_callback(void *context)
{
	(void)context;
	timer0_happen_flag = 1;
	printf("timer 0 inter\n");
//	if(MODE_BLE == rf_switch_mode)
//	{
//		timer1_happen_flag = 0;
//	}
}

/**
 * @brief       aotimer1_callback
 * @details     AOTimer1 handler callback function
 * @param       void *context
 * @retval      void	
 */
__RAM_CODE void aotimer1_callback(void *context)
{

}



__RAM_CODE void timer0_callback(void *context)
{
	(void)context;
}


__RAM_CODE void timer1_callback(void *context)
{
	(void)context;
	//printf("timer 1 inter\n");
}


__RAM_CODE void timer2_callback(void *context)
{
	(void)context;
}




__RAM_CODE void timer3_callback(void *context)
{
	(void)context;
    if(power_on_LED==1)
    {
        power_on_LED = 2;
    }
	Led_Switch.bit.Led_LowPower_Timer_State = 0;
}


void app_timer_init(uint8_t reg_idx, uint32_t us, Timer_ModeTypeDef timer_mode)
{
	Timer_InitCfg_t timer_cfg;
	
	timer_cfg.timer_src_clk = TIMER_CLK_SRC_32K;
	timer_cfg.timer_div_clk = TIMER_DIV_CLK_16MHzOr16K;
	timer_cfg.timer_mode = timer_mode;  
	// Timer Config & Start
	xc_timer_stop(reg_idx);
	xc_timer_init(reg_idx, &timer_cfg);
	xc_timer_set_value(reg_idx, us);
	xc_timer_start(reg_idx);
}


void app_aotimer_init(uint8_t reg_idx, uint32_t us)
{
    AOTimer_InitCfg_t aotimer_cfg;
    
    aotimer_cfg.aotimer_mode = AOTIMER_MODE_CYCLE;
    
    xc_aotimer_init(reg_idx, &aotimer_cfg);
    xc_aotimer_set_value(reg_idx, us);
    
    xc_aotimer_start(reg_idx);
    NVIC_EnableIRQ((IRQn_Type)(TIMER_AO0_IRQn + (reg_idx&0x01)));
}



/**
 * @brief       通过系统的前后tick判断是否达到需要的nus微秒，最大检测时间根据SysTick_Config（）设置的时间来定，要小于 SysTick_Config（）函数设置的值 - 1ms
 * @param       old_ticks：旧的tick
 *				nus ：需要定时的时间
 * @retval      true or false
 */
__RAM_CODE uint8_t app_check_ticks(uint32_t old_ticks,uint32_t nus)
{
    uint32_t ticks;
    uint32_t tnow, tcnt = 0;
    uint32_t reload = SysTick->LOAD;
	static uint32_t tick_clock = 0;
	static uint32_t clock_us_tick = 0;

	if (tick_clock != xc_clock_hfclk_in_get())
	{
		tick_clock = xc_clock_hfclk_in_get();
		clock_us_tick = (tick_clock / 1000000);
	}
	
    ticks 	= clock_us_tick * nus;
	tnow 	= SysTick->VAL;//MAX SysTick->LOAD
	
	if (ticks > reload)//max us
		ticks = reload;

	if (tnow != old_ticks) {
		if (tnow < old_ticks)
			tcnt = old_ticks - tnow;
		else
			tcnt = reload + old_ticks - tnow;

		if (tcnt >= ticks)
		{
			//DEBUG("reload :%d tcnt : %d  ticks: %d tnow:%d old_ticks:%d\n",reload,tcnt,ticks,tnow,old_ticks);                                  
			return true;
		}
	}
	
	return false;
}

/**
 * @brief       获取当前的tick
 * @param       
 *				
 * @retval      SysTick->VAL
 */
uint32_t app_get_ticks(void)
{
	return SysTick->VAL;
}

