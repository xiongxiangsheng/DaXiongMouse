#ifndef __matrix_h__
#define __matrix_h__


#include "app_key_buffer.h"
//#include "xincx_gpio.h"
#include "xc_drv_gpio.h"
#include "app_timer.h"


#define ADV_TIME_MIN 0x20
#define ADV_TIME_MAX 0x20

#pragma pack(1)
typedef struct
{
    uint8_t row_qty;
    uint8_t col_qty;
    uint8_t* row_table;
    uint8_t* col_table;
    uint8_t* map;
    uint16_t pos[2][32];
//    key_buf_t buf;
    uint8_t send[8];
    uint8_t send_last[8];
    uint8_t media_send[3];
    uint8_t media_send_flag;
    uint8_t ghost;
    uint8_t fn_lock_flag;
    uint8_t fn_press_flag;

    uint8_t ctrl_key_flag;
    uint8_t shift_key_flag;
    uint8_t alt_key_flag;
    uint8_t win_key_flag;

} matrix_t;
#pragma pack()





void scan_col(matrix_t* matrix);
char scan_row(matrix_t* matrix);
void init_matrix_gpio(matrix_t* matrix);
void init_scan_row(matrix_t* matrix);
void init_scan_col(matrix_t* matrix);






char matrix_scan_key(matrix_t* matrix);
void matrix_scan_again(matrix_t* matrix);
void matrix_key_handle(matrix_t* matrix);






#endif






