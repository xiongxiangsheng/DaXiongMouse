#include "app_key_buffer.h"
#include "app_matrix.h"
#include "app_keycode.h"



uint16_t Buff_data[16] = {0};
void key_down(uint16_t* key_buf, uint8_t key)
{
    Buff_data[key & 0x0F] |= 1 << ((key & 0xF0) >> 4);
}

void key_up(uint16_t* key_buf, uint8_t key)
{
    Buff_data[key & 0x0F] &= ~(1 << ((key & 0xF0) >> 4));
}

uint8_t get_key(uint16_t* key_buf, uint8_t key)
{
    return (Buff_data[key & 0x0F] & (1 << ((key & 0xF0) >> 4))) >> ((key & 0xF0) >> 4);
}

uint8_t get_key_down_list(uint16_t* key_buf, uint8_t* recv, uint8_t len)
{
    uint16_t i=0, j=0, key = 0, index = 0;
    for(i = 0; i < 16; i++)
    {
        /*查询字节*/
        if(Buff_data[i] != 0x00)
        {
            for(j = 0; j < 16; j++)
            {
                /*查询位*/
                if((1 << j) & Buff_data[i])
                {
                    if(index >= len)
                    {
                        return index;
                    }
                    key |= j;
                    key <<= 4;
                    key |= i;
                    recv[index++] = key;
                    key = 0x00;
                }
            }
        }
    }

    return index;
}

void key_clear(uint16_t* key_buf)
{
    memset(Buff_data, 0x00, sizeof(Buff_data));
}



