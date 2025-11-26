/**
 * Copyright (c) @CompanyNameBeiyingTech 2024-2029. All rights reserved. \n
 *
 * Description: Beiying Scheduler header \n
 * V0.10\n
 * 2025-08-11, Author: @Xiong Xiang Sheng \n
 * History: Create file. \n
 */
 
#ifndef MOUSE_SCHEDULER_H
#define MOUSE_SCHEDULER_H
 
#include "app_mouse.h"

#ifdef __cplusplus
extern "C" {
#endif

#define XINCHIP_TASK_MAX    (10)	//

typedef void (*task_fn_t)(void);


uint8_t byt_mouse_get_task_id(void);

void scheduler_reset(void); 
uint8_t scheduler_register(task_fn_t callback, uint32_t interval_time);
void scheduler_enable(uint8_t task_id, uint32_t interval_time);
void scheduler_disable(uint8_t task_id);
void scheduler_run(void);

#ifdef __cplusplus
}
#endif

#endif //MOUSE_SCHEDULER_H
