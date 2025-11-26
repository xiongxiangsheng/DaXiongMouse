/**
 * Copyright (c) @CompanyNameBeiyingTech 2024-2029. All rights reserved. \n
 *
 * Description: Beiying Mouse Scheduler source \n
 * Author: @Xiong Xiang Sheng \n
 * History: V0.10\n
 * 2025-08-11, Create file. \n
 */
#include "Scheduler.h"
#include "rf_2_4g_main.h"


typedef enum {
	SCH_READY = 0,
	SCH_RUN = 1,
    SCH_STOP = 2,
} sch_state_e;
    
typedef struct {
	task_fn_t callback;     
	uint32_t interval_time;
	uint32_t last_time;
    sch_state_e state;
} sch_task_t;

static __IO uint8_t _schTaskNum = 0;
static __IO sch_task_t _schTaskList[XINCHIP_TASK_MAX] = {0};

uint8_t byt_mouse_get_task_id(void)
{
	return _schTaskNum;
}


/**
* @brief  Reset all scheduler task table.
* @param  None.
* @retval None. 
*/  
void scheduler_reset(void)
{
    _schTaskNum = 0;
	for (int i = 0; i < (int)XINCHIP_TASK_MAX; i++) {
		_schTaskList[i].callback = NULL;
		_schTaskList[i].interval_time = 0;
		_schTaskList[i].last_time = 0;
		_schTaskList[i].state = SCH_STOP;
	}
}

/**
* @brief  Set specified scheduler task.
* @param  ID: Task number
* @param  ID: Task callback func
* @param  ID: Task run interval time (ms)
* @retval None. 
*/  
uint8_t scheduler_register(task_fn_t callback, uint32_t interval_time)
{
	uint8_t register_id;
	
    if (_schTaskNum >= XINCHIP_TASK_MAX) {
        return 0xff;
    }
        
    for (int i = 0; i < XINCHIP_TASK_MAX; i++) {
        if (_schTaskList[_schTaskNum].callback == callback) {
            return false;
        }
    }
    
    //CLI();
    
    _schTaskList[_schTaskNum].callback = callback;
    _schTaskList[_schTaskNum].interval_time = interval_time;
    _schTaskList[_schTaskNum].last_time = millis();		//0;
    _schTaskList[_schTaskNum].state = SCH_READY; // Default ready state
	
	register_id = _schTaskNum;
    _schTaskNum++;        

    //SEI(); 
    
    return register_id;
}

/**
* @brief  Enable specified scheduler task.
* @param  ID: Task number
* @retval None. 
*/   
void scheduler_enable(uint8_t task_id, uint32_t interval_time)
{
	if (_schTaskNum < XINCHIP_TASK_MAX) {
        if (_schTaskList[task_id].callback) {
			_schTaskList[task_id].interval_time = interval_time;
            _schTaskList[task_id].last_time = millis();
            _schTaskList[task_id].state = SCH_READY;
        }
	}
}

/**
* @brief  Disable specified scheduler task.
* @param  ID: Task number
* @retval None. 
*/   
void scheduler_disable(uint8_t task_id)
{
	if (_schTaskNum < XINCHIP_TASK_MAX) {
        if (_schTaskList[task_id].callback) {
            _schTaskList[task_id].last_time = 0;
            _schTaskList[task_id].state = SCH_STOP;
        }
	}
}


void scheduler_run(void)
{
	uint32_t tnow, dtms;
    
	for (int i = 0; i < _schTaskNum; i++) {
		tnow = millis();
        dtms = tnow - _schTaskList[i].last_time;
        
		if (dtms >= _schTaskList[i].interval_time) {        
            if (_schTaskList[i].state == SCH_RUN) {
                if (_schTaskList[i].callback) {
                    _schTaskList[i].callback(); 
                }
                _schTaskList[i].last_time = tnow;
                
            } else if (_schTaskList[i].state == SCH_READY) {
                _schTaskList[i].last_time = tnow;
                _schTaskList[i].state = SCH_RUN;
            }
		} else {
            ;
        } 
	}
}
