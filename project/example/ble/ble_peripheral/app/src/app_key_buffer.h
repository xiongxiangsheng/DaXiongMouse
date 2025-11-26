#ifndef __key_buffer_h__
#define __key_buffer_h__


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

extern uint16_t Buff_data[16];
void key_down(uint16_t* key_buf, uint8_t key);
void key_up(uint16_t* key_buf, uint8_t key);
uint8_t get_key(uint16_t* key_buf, uint8_t key);
uint8_t get_key_down_list(uint16_t* key_buf, uint8_t* recv, uint8_t len);
void key_clear(uint16_t* key_buf);




#endif



