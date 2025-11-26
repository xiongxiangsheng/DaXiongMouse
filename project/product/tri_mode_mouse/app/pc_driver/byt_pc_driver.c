/**
 * Copyright (c) @CompanyNameBeiyingTech 2024-2029. All rights reserved. \n
 *
 * Description: Beiying Mouse pc driver source \n
 * Author: @Xiong Xiang Sheng \n
 * History: V0.10\n
 * 2025-08-11, Create file. \n
 */
//#include "rf_2_4g_main.h"
#include "byt_pc_driver.h"
#include "usbd_hid_custom.h"


const uint8_t byt_usb_data_error[64] = {
	0x0A, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

const uint8_t byt_usb_data_ack[64] = {
	0x0A, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

byt_mouse_custom_dataout_t* pc_data;

extern USBD_HandleTypeDef hUsbDeviceFS;








static bool byt_usb_data_out_parser(uint8_t* recv_data, uint8_t ret)
{
	uint8_t i, sum;
	
	if(ret == RECV_MAX_LENGTH && recv_data[0] == CUSTOM_RW_PAGE_REPORT_ID)
	{
		sum = 0;
		for(i=2;i<64;i++){
			sum += recv_data[i];
		}
		if(recv_data[1] == sum){	//checksum OK
			if((recv_data[2] == 1) && (recv_data[3] == 0) && (recv_data[4] == 1)){   //driver enqire mouse basic information via wired
				uint8_t *data = NULL;
				uint16_t len = 0;
				uint8_t device_index = 0;
				
				usb_get_report_cbk(&data, &len, &device_index, BASIC_DATA);      //pack index 1 is mouse basic data
				DEBUG("send basic data\r\n");
				USBD_HID_Custom_FirstSendReport(&hUsbDeviceFS, data, len);
				return true;
			}
			else if((recv_data[2] == 0x23) && (recv_data[3] == 0) && (recv_data[4] == 0x01)) { //driver enquire mouse button information via wired
				uint8_t *data = NULL;
				uint16_t len = 0;
				uint8_t device_index = 0;
				
				usb_get_report_cbk(&data, &len, &device_index, BUTTON_DATA);      //pack index 3 is mouse button data
				DEBUG("send button data\r\n");
				USBD_HID_Custom_FirstSendReport(&hUsbDeviceFS, data, len);
				return true;
			}
			else if((recv_data[2] == 0x24) && (recv_data[4] == 0x01) && (recv_data[6] == 0x38)) {	//driver write mouse button matrix data
				USBD_HID_Custom_FirstSendReport(&hUsbDeviceFS, (uint8_t*)byt_usb_data_ack, 64);
				byt_mouse_data_button_update(&recv_data[2]);    //update
				return true;
			}
			else if((recv_data[2] == 0x21) && (recv_data[3] == 0) && (recv_data[4] == 0x01)) { //driver enquire sensor information via wired
				uint8_t *data = NULL;
				uint16_t len = 0;
				uint8_t device_index = 0;
				
				usb_get_report_cbk(&data, &len, &device_index, SENSOR_DATA);      //pack index 2 is mouse sensor data
				DEBUG("send sensor data\r\n");
				USBD_HID_Custom_FirstSendReport(&hUsbDeviceFS, data, len);
				return true;
			}
			else if((recv_data[2] == 0x22) && (recv_data[4] == 0x01) && (recv_data[6] == 0x37)) {	//driver write mouse sensor data
				USBD_HID_Custom_FirstSendReport(&hUsbDeviceFS, (uint8_t*)byt_usb_data_ack, 64);
				byt_mouse_data_sensor_update(&recv_data[2]);
				return true;
			}
			else if((recv_data[2] == 0x31) && (recv_data[3] == 0) && (recv_data[4] == 0x01)) { //driver enquire macro information via wired
				uint8_t *data = NULL;
				uint16_t len = 0;
				uint8_t device_index = 0;
				
				usb_get_report_cbk(&data, &len, &device_index, MACRO_DATA);      //pack index 2 is mouse sensor data
				DEBUG("send sensor data\r\n");
				USBD_HID_Custom_FirstSendReport(&hUsbDeviceFS, data, len);
				return true;
			}
			else if((recv_data[2] == 0x32) && (recv_data[4] == 0x01) && (recv_data[6] == 0x38)) {	//driver write mouse sensor data
				USBD_HID_Custom_FirstSendReport(&hUsbDeviceFS, (uint8_t*)byt_usb_data_ack, 64);
				byt_mouse_data_macro_update(&recv_data[8]);
				return true;
			}
		}
		else
		{
			
			DEBUG("checksum error %d\r\n", sum);
			return false;
		}
	}
	return false;
}















void byt_mouse_usb_data_task(void)
{
	static uint32_t counter = 0;
	uint8_t usb_out[64];
	
	uint8_t data_length;
	
	USBD_HID_Custom_ReceivePacket(&hUsbDeviceFS);
	
	pc_data = byt_usb_custom_data_reveive();
	if(pc_data->Report_length)
	{
		data_length = pc_data->Report_length;
		//process data
		printf("line=%d, %s\r\n",__LINE__, __func__);
		//DEBUG("pc: ");
		for(int i=0;i<HID_CUSTOM_EPOUT_SIZE; i++ ){
			usb_out[i] = pc_data->Report_buff[i];
			//DEBUG("0x%02x ", pc_data->Report_buff[i]);
		}
		//DEBUG("total %d\r\n", data_length);
		
		if(!byt_usb_data_out_parser(usb_out, data_length))
		{
			DEBUG("Fail send received data back\r\n");
			USBD_HID_Custom_FirstSendReport(&hUsbDeviceFS, (uint8_t*)byt_usb_data_error, data_length);
		}
		
		memset(pc_data, 0, sizeof(byt_mouse_custom_dataout_t));
	}
	
	
	if(++counter >= 60000){			//1min
		counter = 0;

	}
}

void byt_mouse_usb_receive_task_register(void)
{
	scheduler_register(byt_mouse_usb_data_task, 2);
}
