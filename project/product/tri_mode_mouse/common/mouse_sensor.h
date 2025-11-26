/*!
 * \file      mouse_snesor.h
 *
 * \brief     The header of mouse_snesor.c
 *
 * \copyright Revised BSD License, see section \ref LICENSE.
 *
 * \code
 *
 *            _  __ _       ________    _
 *           | |/ /(_)___  / ____/ /_  (_)___
 *           |   // / __ \/ /   / __ \/ / __ \
 *          /   |/ / / / / /___/ / / / / /_/ /
 *         /_/|_/_/_/ /_/\____/_/ /_/_/ .___/
 *                                   /_/
 *           (C) 2022-2025 XinChip
 *
 * \endcode
 *
 * \author     ( XinChip ) Alex-J
 *
 * \author     ( XinChip )
 */

#ifndef _MOUSE_SENSOR_H_
#define _MOUSE_SENSOR_H_

/*-----------------------------------------------------------------------------------
                                    INCLUDE HEADE FILES
 ------------------------------------------------------------------------------------*/
#include <stdint.h>
#include <stdbool.h>
#include "xc_drv_gpio.h"
#include "led_driver.h"
/*------------------------------------------------------------------------------------
                                        Macros
 -------------------------------------------------------------------------------------*/
#define SENSOR_3325 0
#define SENSOR_3311 1

#if SENSOR_3325
// PMW3325DB sensor register address
#define PID_REG                 0x00	//This register contains a unique identification assigned to the PMW3325DB-TWV1. The value inthis register does not change; it can be used to verify that the serial communications link isfunctional. 
#define MOTION_REG              0x02	//This register allows the user to determine if motion has occurred since the last time it was read
#define DELTA_X_L_REG           0x03	//16 bits 2�s complement number. Lower 8 bits of Delta_X.
#define DELTA_X_H_REG           0x04	//16 bits 2�s complement number. Upper 8 bits of Delta_X.
#define DELTA_Y_L_REG           0x05	//16 bits 2�s complement number. Lower 8 bits of Delta_Y.
#define DELTA_Y_H_REG           0x06	//16 bits 2�s complement number. Upper 8 bits of Delta_Y.
#define SQUAL_REG               0x07	//Number of Features = SQUAL Register Value * 4
#define RAW_DATA_SUM_REG        0x08	//This register is used to find the average pixel value. It reports the upper byte of a 17-bit counterwhich sums all 784 pixels in the current frame.  
#define MAX_RAW_DATA_REG        0x09	//This register is used to find the average pixel value. It reports the upper byte of a 17-bit counterwhich sums all 784 pixels in the current frame.  
#define MIN_RAW_DATA_REG        0x0A	//Minimum Pixel value in current frame.  Minimum value = 0, maximum value = 127. The minimumpixel value can change every frame.
#define SHUTTER_LOWER_REG       0x0B	//Lower byte of the 12-bit Shutter register.
#define SHUTTER_UPPER_REG       0x0C	//Lower byte of the 12-bit Shutter register.
#define CHIP_OBSERV_REG         0x15	//The user must clear the register by writing 0x00
#define BURST_MOTION_READ_REG   0x16	//The Burst_Motion_Read register is used for high-speed access to the Motion, Observation,Delta_X_L, Delta_X_H, Delta_Y_L, Delta_Y_H, SQUAL, Pixel_Sum, Maximum_Pixel, Minimum_Pixel,Shutter_Upper and Shutter_Lower registers
#define RAWDATA_GRAB_STA_REG    0x19	//This register provides additional information for user to monitor the sensor navigation status
#define RESOLUTION_REG          0x1B	//This register set the resolution XY of the sensor, 
#define ANGLE_SNAP_REG          0x1E	//Write to this register to enable angle snap feature.
#define AXIS_CONTROL_REG        0x20	//The register set the axis direction of the sensor reporting.
#define RUN_DOWNSHIFT_REG       0x24	//The register set the axis direction of the sensor reporting.
#define REST1_PERIOD_REG        0x25	//This register set the Rest1 period
#define REST1_DOWNSHIFT_REG     0x26	//This register set the Rest1 to Rest2 downshift time. Use the formula below for calculation.
#define REST2_PERIOD_REG        0x27	//This register set the Rest2 period
#define REST2_DOWNSHIFT_REG     0x28	//This register set the Rest2 to Rest3 downshift time. Use the formula below for calculation.
#define REST3_PERIOD_REG        0x29	//This register set the Rest3 period
#define RAWDATA_GRAB_REG        0x32  //Thisregister containsthe pixel levels when the Pixel Grab process is enabled. For details of the PixelGrab process please refer to section 8.0.
#define PWR_UP_REST_REG         0X3A	//Write 0x5A to this register to reset the sensor and all settings will revert to default values. Reset isrequired after recovering from Shutdown mode.
#define SHUTDOWN_REG            0x3B	//Write 0xB6 to set the chip to Shutdown mode
#define IP_ID_REG               0x3F	//This register value is the inverse of the Product_ID register value. It is use to test the SPI porthardware
#define CONFIG_REG              0x40	//This register configures the operating mode of the sensor
// PMW3325DB sensor resolution value define
#define SENSOR_500_CPI          0x0B
#define SENSOR_1000_CPI         0x16
#define SENSOR_1500_CPI         0x22
#define SENSOR_2000_CPI         0x2E
#define SENSOR_2500_CPI         0x39
#define SENSOR_3000_CPI         0x45
#define SENSOR_3500_CPI         0x50
#define SENSOR_4000_CPI         0x5C
#define SENSOR_4500_CPI         0x68
#define SENSOR_5000_CPI         0x73

#define  D_P3325_ID 0x43

#if 1
#define SPI_NCS_PIN             GPIO_15
#define SPI_SCK_PIN             GPIO_14
#define SPI_MISO_PIN            GPIO_16
#define SPI_MOSI_PIN            GPIO_17
#else
#define SPI_NCS_PIN             GPIO_22
#define SPI_SCK_PIN             GPIO_14
#define SPI_MISO_PIN            GPIO_23
#define SPI_MOSI_PIN            GPIO_24
#endif

#define SPI_DIO_OUTPUT_CFG      xc_gpio_direction_config(SPI_MOSI_PIN, GPIO_DIR_OUTPUT)
#define SPI_DOI_INPUT_CFG       xc_gpio_direction_config(SPI_MOSI_PIN, GPIO_DIR_INPUT)
#define SPI_DIO_OUTPUT_HIGH     xc_gpio_write_pin(SPI_MOSI_PIN, GPIO_PIN_SET)
#define SPI_DIO_OUTPUT_LOW      xc_gpio_write_pin(SPI_MOSI_PIN, GPIO_PIN_RESET)

#define SPI_DIO_INPUT_CFG      \
        {                      \
            xc_gpio_direction_config(SPI_MISO_PIN, GPIO_DIR_INPUT);           \
        }
#define SPI_DIO_INPUT_READ      xc_gpio_read_pin(SPI_MISO_PIN)

#define SPI_NCS_OUTPUT_CFG      xc_gpio_direction_config(SPI_NCS_PIN, GPIO_DIR_OUTPUT)
#define SPI_NCS_INTPUT_CFG      xc_gpio_direction_config(SPI_NCS_PIN, GPIO_DIR_INPUT)
#define SPI_NCS_OUTPUT_HIGH     xc_gpio_write_pin(SPI_NCS_PIN, GPIO_PIN_SET)
#define SPI_NCS_OUTPUT_LOW      xc_gpio_write_pin(SPI_NCS_PIN, GPIO_PIN_RESET)

#define SPI_SCK_OUTPUT_CFG      xc_gpio_direction_config(SPI_SCK_PIN, GPIO_DIR_OUTPUT)
#define SPI_SCK_INPUT_CFG       xc_gpio_direction_config(SPI_SCK_PIN, GPIO_DIR_INPUT)
#define SPI_SCK_OUTPUT_HIGH     xc_gpio_write_pin(SPI_SCK_PIN, GPIO_PIN_SET)
#define SPI_SCK_OUTPUT_LOW      xc_gpio_write_pin(SPI_SCK_PIN, GPIO_PIN_RESET)

#endif
#if SENSOR_3311
#define Power_Up_Reset                  0x3A
#define MOTION_addr3311                 0x02
#define Delta_XL_addr3311               0x03								 
#define Delta_XH_addr3311               0x04								 
#define Delta_YL_addr3311               0x05								 
#define Delta_YH_addr3311               0x06
#define Config_addr3311	 		        0x40
#define Resolution_addr3311       	    0x4E
#define Shutdown                        0x3B
#define PID_REG                         0x00
#define IP_ID_REG                       0x3F
#define Motion_Burst                    0x16

#define D_P3311_ID 0x50

#define SENSOR_500_CPI          0x0B
#define SENSOR_1000_CPI         0x16
#define SENSOR_1500_CPI         0x22
#define SENSOR_2000_CPI         0x2E
#define SENSOR_2500_CPI         0x39
#define SENSOR_3000_CPI         0x45
#define SENSOR_3500_CPI         0x50
#define SENSOR_4000_CPI         0x5C
#define SENSOR_4500_CPI         0x68
#define SENSOR_5000_CPI         0x73
#define SENSOR_10000_CPI		0xEB

#define SPI_NCS_PIN             GPIO_15
#define SPI_SCK_PIN             GPIO_14
#define SPI_MISO_PIN            GPIO_16
#define SPI_MOSI_PIN            GPIO_16

#define SPI_DOI_OUTPUT_CFG      xc_gpio_direction_config(SPI_MOSI_PIN, GPIO_DIR_OUTPUT)
#define SPI_DOI_OUTPUT_HIGH     xc_gpio_write_pin(SPI_MOSI_PIN, GPIO_PIN_SET)
#define SPI_DOI_OUTPUT_LOW      xc_gpio_write_pin(SPI_MOSI_PIN, GPIO_PIN_RESET)

#define SPI_DIO_INPUT_CFG       xc_gpio_direction_config(SPI_MISO_PIN, GPIO_DIR_INPUT)
#define SPI_DIO_INPUT_READ      xc_gpio_read_pin(SPI_MISO_PIN)

#define SPI_SCK_OUTPUT_CFG      xc_gpio_direction_config(SPI_SCK_PIN, GPIO_DIR_OUTPUT)
#define SPI_SCK_INPUT_CFG       xc_gpio_direction_config(SPI_SCK_PIN, GPIO_DIR_INPUT)
#define SPI_SCK_OUTPUT_HIGH     xc_gpio_write_pin(SPI_SCK_PIN, GPIO_PIN_SET)
#define SPI_SCK_OUTPUT_LOW      xc_gpio_write_pin(SPI_SCK_PIN, GPIO_PIN_RESET)

#define SPI_NCS_OUTPUT_CFG      xc_gpio_direction_config(SPI_NCS_PIN, GPIO_DIR_OUTPUT)
#define SPI_NCS_INTPUT_CFG      xc_gpio_direction_config(SPI_NCS_PIN, GPIO_DIR_INPUT)
#define SPI_NCS_OUTPUT_HIGH     xc_gpio_write_pin(SPI_NCS_PIN, GPIO_PIN_SET)
#define SPI_NCS_OUTPUT_LOW      xc_gpio_write_pin(SPI_NCS_PIN, GPIO_PIN_RESET)
#endif
#define DPI_NUM 6U
/*------------------------------------------------------------------------------------
                                        Typedef
 -------------------------------------------------------------------------------------*/
typedef struct
{
    uint16_t delta_x_val;
    uint16_t delta_y_val;
    uint8_t  motion_sta;
} Mouse_Sensor_t;
//extern uint8_t MOUSE_DPI_ARRAY[DPI_NUM];
extern uint16_t* MOUSE_DPI_ARRAY;
extern uint8_t MOUSE_DPI_LEVER;
/*------------------------------------------------------------------------------------
                                    Exported Functions
 -------------------------------------------------------------------------------------*/
uint8_t mouse_sensor_init(uint8_t cpi_idx);
void mouse_sensor_burst_data_read(uint8_t *rd_data);
uint8_t mouse_sensor_motion_check(Mouse_Sensor_t *m_sensor);

void mouse_sensor_pwr_down(void);
void sensor_sleep_io_config(void);
void sensor_wakeup_io_config(void);
bool mouse_sensor_cpi_config(uint8_t cpi_idx);
void set_mouse_sensor_dpi(uint8_t dpi_lever);
#endif /* _MOUSE_SENSOR_H_ */
