#ifndef _APP_HID_SEND_MANAGE_H_
#define _APP_HID_SEND_MANAGE_H_

typedef struct{
	uint8_t sta;
	uint8_t hid_send_handle;
	uint8_t hid_data_len;
	uint8_t hid_data_buff[8];
}hid_send_buff_t;


void app_hid_send_add_cache_region(uint8_t *data, uint8_t len, uint8_t att_idx);
void app_scan_send_hid_cache_region(void);
void app_hid_send_cache_region_clr(void);



void hids_device_send_input_report(uint8_t att_idx, uint8_t *data, uint8_t len);
void hids_device_send_touch_report(uint8_t att_idx, uint8_t *data, uint8_t len);
void hids_device_send_consumer_report(uint8_t att_idx, uint8_t *data, uint8_t len);


#endif //_APP_HID_SEND_MANAGE_H_

