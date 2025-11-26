
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __USB_HID_CUSTOM_H
#define __USB_HID_CUSTOM_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include  "usbd_ioreq.h"

/** @addtogroup STM32_USB_DEVICE_LIBRARY
  * @{
  */

/** @defgroup USBD_HID
  * @brief This file is the Header file for usbd_hid.c
  * @{
  */


/** @defgroup USBD_HID_Exported_Defines
  * @{
  */
#ifndef HID_CUSTOM_EPIN_ADDR
#define HID_CUSTOM_EPIN_ADDR                       0x83U
#endif /* HID_EPIN_ADDR */
#define HID_CUSTOM_EPIN_SIZE                       0x40U

#ifndef HID_CUSTOM_EPOUT_ADDR
#define HID_CUSTOM_EPOUT_ADDR                      0x03U
#endif /* HID_CUSTOM_EPOUT_ADDR */
#define HID_CUSTOM_EPOUT_SIZE                      0x40U

#define USB_HID_CUSTOM_CONFIG_DESC_SIZ             34U
#define USB_HID_CUSTOM_DESC_SIZ                    9U
#define HID_CUSTOM_REPORT_DESC_SIZE                71U //(34U+04U+25U)	//63U

#define HID_CUSTOM_DESCRIPTOR_TYPE                 0x21U
#define HID_CUSTOM_REPORT_DESC                     0x22U

#ifndef HID_CUSTOM_HS_BINTERVAL
#define HID_CUSTOM_HS_BINTERVAL                    0x07U
#endif /* HID_HS_BINTERVAL */

#ifndef HID_CUSTOM_FS_BINTERVAL
#define HID_CUSTOM_FS_BINTERVAL                    0x0AU
#endif /* HID_FS_BINTERVAL */

#ifndef USBD_CUSTOM_OUTREPORT_BUF_SIZE
#define USBD_CUSTOM_OUTREPORT_BUF_SIZE             0x02U
#endif /* USBD_CUSTOM_OUTREPORT_BUF_SIZE */

#define HID_CUSTOM_REQ_SET_PROTOCOL                0x0BU
#define HID_CUSTOM_REQ_GET_PROTOCOL                0x03U

#define HID_CUSTOM_REQ_SET_IDLE                    0x0AU
#define HID_CUSTOM_REQ_GET_IDLE                    0x02U

#define HID_CUSTOM_REQ_SET_REPORT                  0x09U
#define HID_CUSTOM_REQ_GET_REPORT                  0x01U
/**
  * @}
  */

/* Macros */
#define VAL8(x) \
((uint8_t)(x) & 0xff)
#define VAL16(x) \
((uint8_t)(x) & 0xff), ((uint8_t)((x) >> 8) & 0xff)
#define VAL32(x) \
((uint8_t)(x) & 0xff), ((uint8_t)((x) >> 8) & 0xff), ((uint8_t)((x) >> 16) & 0xff), ((uint8_t)((x) >> 24) & 0xff)


/** @defgroup USBD_CORE_Exported_TypesDefinitions
  * @{
  */
typedef enum
{
  HID_CUSTOM_IDLE = 0,
  HID_CUSTOM_BUSY,
} HID_Custom_StateTypeDef;


typedef struct
{
  uint8_t Report_buf[USBD_CUSTOM_OUTREPORT_BUF_SIZE];
  uint32_t Protocol;
  uint32_t IdleState;
  uint32_t AltSetting;
  HID_Custom_StateTypeDef state;
} USBD_HID_Custom_HandleTypeDef;

/*
 * HID Class specification version 1.1
 * 6.2.1 HID Descriptor
 */

typedef struct
{
  uint8_t           bLength;
  uint8_t           bDescriptorType;
  uint16_t          bcdHID;
  uint8_t           bCountryCode;
  uint8_t           bNumDescriptors;
  uint8_t           bHIDDescriptorType;
  uint16_t          wItemLength;
} __PACKED USBD_HID_CustomDescTypeDef;

/**
  * @}
  */
typedef struct
{
	uint8_t Report_length;
	uint8_t Report_buff[HID_CUSTOM_EPOUT_SIZE];
} byt_mouse_custom_dataout_t;


/** @defgroup USBD_CORE_Exported_Macros
  * @{
  */

/**
  * @}
  */

/** @defgroup USBD_CORE_Exported_Variables
  * @{
  */

extern USBD_ClassTypeDef USBD_HID_CUSTOM;
#define USBD_HID_CUSTOM_CLASS &USBD_HID_CUSTOM
/**
  * @}
  */

/** @defgroup USB_CORE_Exported_Functions
  * @{
  */
uint8_t USBD_HID_Custom_SendReport(USBD_HandleTypeDef *pdev, uint8_t *report, uint16_t len);
uint8_t USBD_HID_Custom_FirstSendReport(USBD_HandleTypeDef *pdev, uint8_t *report, uint16_t len);
uint32_t USBD_HID_CUSTOM_GetPollingInterval(USBD_HandleTypeDef *pdev);

byt_mouse_custom_dataout_t* byt_usb_custom_data_reveive(void);
uint8_t USBD_HID_Custom_ReceivePacket(USBD_HandleTypeDef *pdev);

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif  /* __USB_HID_H */
/**
  * @}
  */

/**
  * @}
  */

