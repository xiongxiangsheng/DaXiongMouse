/**
 * Copyright (c) @CompanyNameBeiyingTech 2024-2029. All rights reserved. \n
 *
 * Description: Beiying Mouse mouse adc header \n
 * V0.10\n
 * 2025-08-11, Author: @Xiong Xiang Sheng \n
 * History: Create file. \n
 */
 
#ifndef MOUSE_ADC_H
#define MOUSE_ADC_H

#include "app_mouse.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ADV_REF_VOLT_3_3V		3.3f
#define ADV_REF_VOLT_2_4_8V		2.48f

void byt_mouse_adc_task(void);
void byt_mouse_adc_init(void);
uint8_t byt_mouse_adc_sampling(void);

#ifdef __cplusplus
}
#endif

#endif //MOUSE_ADC_H
