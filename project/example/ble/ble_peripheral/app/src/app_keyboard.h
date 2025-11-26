#ifndef __keyboard_h__
#define __keyboard_h__

#include "app_Matrix.h"
#include "app_keycode.h"

#define KS_BUFF_POLL_LEN 6
#define KEYEVM          2
#define KEYFINDED       3
#define KEYNOTFIND      1
#define RELES_MOD(umod,modkey) ((~(umod & modkey)) & umod)

extern matrix_t matrix;


void Set_Cpin_out_low(void);
void Set_Rpin_high(void);


void usb_send_keycode(matrix_t* matrix);
void init_keyboard(matrix_t* matrix);
void build_keycode(matrix_t* matrix);
void usb_send_keycode(matrix_t* matrix);
void ble_send_keycode(matrix_t* matrix);
void send_keycode(matrix_t* matrix);
void usb_send_media(matrix_t* matrix);
void usb_send_touch(matrix_t* matrix);

#endif



