/*!
 * \file      mouse_snesor.c
 *
 * \brief     Target sensor of mouse driver implementation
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

/*-----------------------------------------------------------------------------------
                                INCLUDE HEADE FILES
 ------------------------------------------------------------------------------------*/
#include "mouse_sensor.h"
#include "mouse_button.h"

/*------------------------------------------------------------------------------------
                                Global Variables
 -------------------------------------------------------------------------------------*/
uint8_t sdio_recv_byte = 0;
uint8_t read_sensor_data = 0;
uint8_t MOUSE_DPI_LEVER = 1;
//uint8_t MOUSE_DPI_ARRAY[DPI_NUM] = {
//				SENSOR_500_CPI, SENSOR_1000_CPI, SENSOR_1500_CPI,
//				SENSOR_3500_CPI, SENSOR_5000_CPI, SENSOR_10000_CPI};// RED,BLUE,GREEN,YELLOW,ORANGE,PURPLE
extern uint8_t sle_pack_data_sensor[];
uint16_t* MOUSE_DPI_ARRAY = (uint16_t*) &sle_pack_data_sensor[14];

#if SENSOR_3311
uint8_t register_3311[70][2] = 
{
    //Register Address, Value(Modify) Note, Value(Default)
    {0x7F, 0x00},    
    {0x55, 0x00}, 
    {0x4d, 0xd0}, 
    {0x4E, 0x23},
    {0x4f, 0x46},
    {0x77, 0x24},
    {0x7F, 0x05},
    {0x44, 0xa8},
    {0x4a, 0x14},
    {0x53, 0x0C}, 
    {0x5B, 0xEA}, 
    {0x61, 0x13},
    {0x62, 0x07}, 
    {0x64, 0xD8},
    {0x6D, 0x86},
    {0x7D, 0x84},
    {0x7E, 0x00},// 
    {0x7F, 0x06},
    {0x60, 0x70},
    {0x61, 0x00},   
    {0x7E, 0x40},
    {0x7F, 0x07},
    {0x42, 0x16},
    {0x7F, 0x09},
    {0x40, 0x03},
    {0x7F, 0x0a},
    {0x49, 0x00},
    {0x4A, 0x23},
    {0x4C, 0x28},	
    {0x4F, 0x02},
    {0x7f, 0x0c},
    {0x40, 0xa0},  
    {0x41, 0x70},  
    {0x42, 0x20},  
    {0x43, 0xc5},
    {0x44, 0x44},
    {0x45, 0x04},
    {0x4C, 0x60},
    {0x54, 0x00},
    {0x55, 0x40},
    {0x59, 0x93},
    {0x7F, 0x0d}, 
    {0x4f, 0x02},
    {0x4e, 0x6b},
    {0x7F, 0x14},  
    {0x4a, 0x67},
    {0x62, 0x1c},
    {0x63, 0x1c},
    {0x6D, 0x82},
    {0x6f, 0xd8},
    {0x73, 0x83},
    {0x74, 0x00},
    {0x7a, 0x16},
    {0x7f, 0x10},    
    {0x48, 0x0f},
    {0x49, 0x88},
    {0x4c, 0x1d},
    {0x4f, 0x08},    

    {0x51, 0x6F},
    {0x52, 0x90},
    {0x54, 0x64},
    {0x55, 0xF0},
    {0x5C, 0x40}, 	

    {0x61, 0xEE},
    {0x62, 0xE5},
    {0x7F, 0x00},
    {0x5B, 0x40},//0x40
    {0x61, 0xAD},
    {0x51, 0xEA},
    {0x19, 0x9F},
};

const uint8_t register_3311_corded[18][2] = 
{
	{0x7F, 0x05},    
    {0x62, 0x04}, 
    {0x7E, 0x00}, 
    {0x61, 0x13},
    {0x55, 0x87},
    {0x51, 0x0C},
    {0x53, 0x0C},
    {0x7F, 0x06},
    {0x60, 0x40},
    {0x61, 0x00}, 
    {0x62, 0x10}, 
    {0x63, 0x00},
    {0x7F, 0x00}, 
    {0x77, 0x24},
    {0x78, 0x01},
    {0x79, 0x4F},
    {0x7A, 0x08},
    {0x7B, 0x4A},
};

const uint8_t register_3311_lowpower[18][2] = 
{
	{0x7F, 0x05},    
    {0x62, 0x07}, 
    {0x7E, 0x00}, 
    {0x61, 0x13},
    {0x55, 0x87},
    {0x51, 0x0C},
    {0x53, 0x0C},
    {0x7F, 0x06},
    {0x60, 0x70},
    {0x61, 0x00}, 
    {0x62, 0x10}, 
    {0x63, 0x00},
    {0x7F, 0x00}, 
    {0x77, 0x24},
    {0x78, 0x01},
    {0x79, 0x4F},
    {0x7A, 0x08},
    {0x7B, 0x4A},
};
#endif
/*------------------------------------------------------------------------------------
                                    Functions
 -------------------------------------------------------------------------------------*/

void soft_delay_us(uint32_t us)
{
    uint8_t unit = (xc_clock_hfclk_in_get() / 1000000);
    uint32_t load_val = us * unit;

    for(uint32_t i=0; i<load_val; i+=unit) {
        __nop( );
    } 
}
void sensor_sdio_wire_init(uint8_t spi_miso_pin, uint8_t spi_mosi_pin,
                            uint8_t spi_sck_pin, uint8_t spi_ncs_pin)
{
    if(spi_sck_pin > GPIO_10 && spi_sck_pin < GPIO_14) {
        xc_gpio_mux_ctl(spi_sck_pin, GPIO_Mux1);
    } else {
        xc_gpio_mux_ctl(spi_sck_pin, GPIO_Mux0);
    }
    xc_gpio_fun_sel(spi_sck_pin, GPIO_Dx);
    xc_gpio_it_config(spi_sck_pin, NOT_INT);
    xc_gpio_pull_config(spi_sck_pin, GPIO_PULLDOWN);

    if(spi_ncs_pin > GPIO_10 && spi_ncs_pin < GPIO_14) {
        xc_gpio_mux_ctl(spi_ncs_pin, GPIO_Mux1);
    } else {
        xc_gpio_mux_ctl(spi_ncs_pin, GPIO_Mux0);
    }
    xc_gpio_fun_sel(spi_ncs_pin, GPIO_Dx);
    xc_gpio_it_config(spi_ncs_pin, NOT_INT);
    xc_gpio_pull_config(spi_ncs_pin, GPIO_PULLDOWN);

    if(spi_mosi_pin > GPIO_10 && spi_mosi_pin < GPIO_14) {
        xc_gpio_mux_ctl(spi_mosi_pin, GPIO_Mux1);
    } else {
        xc_gpio_mux_ctl(spi_mosi_pin, GPIO_Mux0);
    }
    xc_gpio_fun_sel(spi_mosi_pin, GPIO_Dx);
    xc_gpio_it_config(spi_mosi_pin, NOT_INT);
    xc_gpio_pull_config(spi_mosi_pin, GPIO_PULLDOWN);

    if(spi_miso_pin > GPIO_10 && spi_miso_pin < GPIO_14) {
        xc_gpio_mux_ctl(spi_miso_pin, GPIO_Mux1);
    } else {
        xc_gpio_mux_ctl(spi_miso_pin, GPIO_Mux0);
    }
    xc_gpio_fun_sel(spi_miso_pin, GPIO_Dx);
    xc_gpio_it_config(spi_miso_pin, NOT_INT);
    xc_gpio_pull_config(spi_miso_pin, GPIO_PULLDOWN);
#if SENSOR_3325
    SPI_SCK_OUTPUT_CFG;
    SPI_NCS_OUTPUT_CFG;
    SPI_DIO_OUTPUT_CFG;
    SPI_DIO_INPUT_CFG;
#endif
#if SENSOR_3311
    SPI_SCK_OUTPUT_CFG;
    SPI_NCS_OUTPUT_CFG;
    SPI_DOI_OUTPUT_CFG;
#endif
}

void sensor_sleep_io_config(void)
{
#if SENSOR_3325
    SPI_DOI_INPUT_CFG;
    SPI_NCS_INTPUT_CFG;
    SPI_SCK_INPUT_CFG;
#endif
}
void sensor_wakeup_io_config(void)
{
#if SENSOR_3325
    SPI_SCK_OUTPUT_CFG;
    SPI_NCS_OUTPUT_CFG;
    SPI_DIO_OUTPUT_CFG;
//    SPI_DIO_INPUT_CFG;
#endif
}

__attribute__((noinline)) __RAM_CODE uint8_t sensor_sdio_read_byte(void)
{
#if SENSOR_3325
    sdio_recv_byte = 0;
    for (uint8_t i = 0; i < 8; i++)
    {
        SPI_SCK_OUTPUT_LOW;
        sdio_recv_byte |= (uint8_t)SPI_DIO_INPUT_READ;
        //        sdio_recv_byte = sdio_recv_byte |
        //                            (uint8_t)SPI_DIO_INPUT_READ;
        SPI_SCK_OUTPUT_HIGH;
        if (i < 7)
        {
            sdio_recv_byte = sdio_recv_byte << 1;
        }
        __NOP();__NOP();__NOP();
    }
    SPI_SCK_OUTPUT_HIGH;
    SPI_DIO_OUTPUT_HIGH;

    return sdio_recv_byte;
#endif
#if SENSOR_3311
#if 0
    sdio_recv_byte = 0;
    SPI_DIO_INPUT_CFG;
    for(uint8_t i=0; i<8; i++) {
        SPI_SCK_OUTPUT_LOW;
        sdio_recv_byte |= (uint8_t)SPI_DIO_INPUT_READ;    
        SPI_SCK_OUTPUT_HIGH;
        if(i < 7) {
            sdio_recv_byte = sdio_recv_byte << 1;
        }
        // __NOP();__NOP();__NOP();
    }
    SPI_SCK_OUTPUT_HIGH;
    return sdio_recv_byte;
#else
    sdio_recv_byte = 0;
    __disable_irq();
    gpio_port_ddr_set(1, 0x00010000);
#if 1
    /*0*/
    gpio_port_dr_set(0, 0x40000000);
    asm("nop");asm("nop");asm("nop");asm("nop");
    asm("nop");asm("nop");asm("nop");asm("nop");
    gpio_port_dr_set(0, 0x40004000);
    sdio_recv_byte |= (uint8_t)((gpio_ext_port_get(0) & 0x10000) ? (1) : (0));
    sdio_recv_byte = sdio_recv_byte << 1;
    /*1*/
    gpio_port_dr_set(0, 0x40000000);
    asm("nop");asm("nop");asm("nop");asm("nop");
    asm("nop");asm("nop");asm("nop");asm("nop");
    gpio_port_dr_set(0, 0x40004000);
    sdio_recv_byte |= (uint8_t)((gpio_ext_port_get(0) & 0x10000) ? (1) : (0));
    sdio_recv_byte = sdio_recv_byte << 1;
    /*2*/
    gpio_port_dr_set(0, 0x40000000);
    asm("nop");asm("nop");asm("nop");asm("nop");
    asm("nop");asm("nop");asm("nop");asm("nop");
    gpio_port_dr_set(0, 0x40004000);
    sdio_recv_byte |= (uint8_t)((gpio_ext_port_get(0) & 0x10000) ? (1) : (0));
    sdio_recv_byte = sdio_recv_byte << 1;
    /*3*/
    gpio_port_dr_set(0, 0x40000000);
    asm("nop");asm("nop");asm("nop");asm("nop");
    asm("nop");asm("nop");asm("nop");asm("nop");
    gpio_port_dr_set(0, 0x40004000);
    sdio_recv_byte |= (uint8_t)((gpio_ext_port_get(0) & 0x10000) ? (1) : (0));
    sdio_recv_byte = sdio_recv_byte << 1;
    /*4*/
    gpio_port_dr_set(0, 0x40000000);
    asm("nop");asm("nop");asm("nop");asm("nop");
    asm("nop");asm("nop");asm("nop");asm("nop");
    gpio_port_dr_set(0, 0x40004000);
    sdio_recv_byte |= (uint8_t)((gpio_ext_port_get(0) & 0x10000) ? (1) : (0));
    sdio_recv_byte = sdio_recv_byte << 1;
    /*5*/
    gpio_port_dr_set(0, 0x40000000);
    asm("nop");asm("nop");asm("nop");asm("nop");
    asm("nop");asm("nop");asm("nop");asm("nop");
    gpio_port_dr_set(0, 0x40004000);
    sdio_recv_byte |= (uint8_t)((gpio_ext_port_get(0) & 0x10000) ? (1) : (0));
    sdio_recv_byte = sdio_recv_byte << 1;
    /*6*/
    gpio_port_dr_set(0, 0x40000000);
    asm("nop");asm("nop");asm("nop");asm("nop");
    asm("nop");asm("nop");asm("nop");asm("nop");
    gpio_port_dr_set(0, 0x40004000);
    sdio_recv_byte |= (uint8_t)((gpio_ext_port_get(0) & 0x10000) ? (1) : (0));
    sdio_recv_byte = sdio_recv_byte << 1;
    /*7*/
    gpio_port_dr_set(0, 0x40000000);
    asm("nop");asm("nop");asm("nop");asm("nop");
    asm("nop");asm("nop");asm("nop");asm("nop");
    gpio_port_dr_set(0, 0x40004000);
    sdio_recv_byte |= (uint8_t)((gpio_ext_port_get(0) & 0x10000) ? (1) : (0));
#else
    for(uint8_t i=0; i<8; i++) {
        gpio_port_dr_set(0, 0x40000000);
        asm("nop");asm("nop");asm("nop");asm("nop");
        asm("nop");asm("nop");asm("nop");asm("nop");
        gpio_port_dr_set(0, 0x40004000);
        // sdio_recv_byte |= (uint8_t)SPI_DIO_INPUT_READ; 
        sdio_recv_byte |= (uint8_t)((gpio_ext_port_get(0) & 0x10000) ? (1) : (0));
        if(i < 7) {
            sdio_recv_byte = sdio_recv_byte << 1;
        }
    }
#endif
    gpio_port_dr_set(0, 0x40004000);
    __enable_irq();
    return sdio_recv_byte;
#endif
#endif
}

__RAM_CODE static void sensor_sdio_write_byte(uint8_t data)
{
#if SENSOR_3325
    SPI_DIO_OUTPUT_CFG;
    for (uint8_t i = 0; i < 8; i++)
    {
        SPI_SCK_OUTPUT_LOW;
        if (data & 0x80)
        {
            SPI_DIO_OUTPUT_HIGH;
        }
        else
        {
            SPI_DIO_OUTPUT_LOW;
        }
        // delay_us(1);
        SPI_SCK_OUTPUT_HIGH;
        data = data << 1;
    }
    SPI_SCK_OUTPUT_HIGH;
    SPI_DIO_OUTPUT_HIGH;
#endif
#if SENSOR_3311
#if 0
    SPI_DOI_OUTPUT_CFG;
    for(uint8_t i=0; i<8; i++) {
        SPI_SCK_OUTPUT_LOW;
        if(data & 0x80) {
            SPI_DOI_OUTPUT_HIGH;
        } else {
            SPI_DOI_OUTPUT_LOW;
        }
        SPI_SCK_OUTPUT_HIGH;
        data = data << 1;
    }
    SPI_SCK_OUTPUT_HIGH;
    SPI_DOI_OUTPUT_HIGH;
#else
    __disable_irq();
    gpio_port_ddr_set(1, 0x00010001);
    for (int i = 0; i < 8; i++) {
        gpio_port_dr_set(0, 0x40000000);
        gpio_port_dr_set(1, 0x00010000 | (data & 0x80?1:0));
        gpio_port_dr_set(0, 0x40004000);
        data <<= 1;
    }
    gpio_port_dr_set(0, 0x40004000);
    gpio_port_dr_set(1, 0x00010001);
    __enable_irq();
#endif
#endif
}

uint8_t read_sensor_register(uint8_t reg_addr)
{
#if SENSOR_3325
    SPI_NCS_OUTPUT_LOW;
    read_sensor_data = 0;
    sensor_sdio_write_byte(reg_addr & 0x7F);
    SPI_DIO_INPUT_CFG;
    delay_us(35);
    read_sensor_data = sensor_sdio_read_byte();
    SPI_NCS_OUTPUT_HIGH;

    return read_sensor_data;
#endif
#if SENSOR_3311
    SPI_NCS_OUTPUT_LOW;
    delay_us(5);
    sensor_sdio_write_byte(reg_addr & 0x7F);
    delay_us(5);
    read_sensor_data = sensor_sdio_read_byte();
    SPI_NCS_OUTPUT_HIGH;
    return read_sensor_data;
#endif
}

uint8_t write_sensor_register(uint8_t reg_addr, uint8_t data)
{
#if SENSOR_3325
    uint8_t retry_cnt = 0;
    do
    {
        SPI_NCS_OUTPUT_LOW;
        sensor_sdio_write_byte(reg_addr | 0x80);
        delay_us(20);
        sensor_sdio_write_byte(data);
        SPI_NCS_OUTPUT_HIGH;
        delay_us(20);
        retry_cnt++;
        SPI_NCS_OUTPUT_LOW;
        read_sensor_data = read_sensor_register(reg_addr & 0x7F);
        delay_us(10);
    } while ((read_sensor_data != data) && (retry_cnt < 3));
    delay_us(45);

    if (retry_cnt < 3)
    {
        return true;
    }
#endif
#if SENSOR_3311
    uint8_t retry_cnt = 0;
    do {
        SPI_NCS_OUTPUT_LOW;
        delay_us(10);
        sensor_sdio_write_byte(reg_addr | 0x80);
        sensor_sdio_write_byte(data);
        delay_us(5);
        SPI_NCS_OUTPUT_HIGH;
        delay_us(5);
        retry_cnt++;
        read_sensor_data = read_sensor_register(reg_addr & 0x7F);
        delay_us(15);
    } while((read_sensor_data != data) && (retry_cnt < 3));
    if(retry_cnt < 3) {
        return true;
    } else {
        DEBUG("w_snr_fail : 0x%02x!\r\n",reg_addr);
        return false;
    }
#endif
}

bool mouse_sensor_cpi_config(uint8_t cpi_idx)
{
#if SENSOR_3325
    // if(cpi_idx == read_sensor_register(RESOLUTION_REG)) {
    return write_sensor_register(RESOLUTION_REG, cpi_idx);
    // }
#endif
#if SENSOR_3311
	if(cpi_idx > 0xEB) return false;
	write_sensor_register(0x4D, 0x50);
	delay_us(45);
	write_sensor_register(Resolution_addr3311, cpi_idx);
	delay_us(45);
	if(cpi_idx >= 0x75)
	{
		uint8_t data = read_sensor_register(0x5A);
		data |= 0x80;
		delay_us(45);
		write_sensor_register(0x5A, data);
	}
	else
	{
		uint8_t data = read_sensor_register(0x5A);
		data &= ~0x80;
		delay_us(45);
		write_sensor_register(0x5A, data);
	}

#endif
	return true;
}

void mouse_sensor_corded_mode(void)
{
	uint8_t i;
	for(i=0;i<18;i++)															//xxs add
	write_sensor_register(register_3311_corded[i][0], register_3311[i][1]);		//corded gaming mode
}

void mouse_sensor_low_power_mode(void)
{
	uint8_t i;
	for(i=0;i<18;i++)															//xxs add
	write_sensor_register(register_3311_lowpower[i][0], register_3311[i][1]);	//low power gaming mode
}

void mouse_sensor_config(void)
{
    DEBUG("%s\r\n", __func__);
#if SENSOR_3325
    uint8_t check_data = 0;
    uint8_t ID3;
    sensor_sdio_wire_init(SPI_MISO_PIN, SPI_MOSI_PIN, SPI_SCK_PIN, SPI_NCS_PIN);

    SPI_SCK_OUTPUT_HIGH;
    SPI_NCS_OUTPUT_HIGH;
    delay_us(50);
    // SPI_NCS_OUTPUT_LOW;

    DEBUG("PID_REG: 0x%02x -- 0x43\r\n", read_sensor_register(PID_REG));
    DEBUG("IP_ID_REG: 0x%02x -- 0xBC\r\n", read_sensor_register(IP_ID_REG));

    // while(1);
    write_sensor_register(PWR_UP_REST_REG, 0x5A);
    delay_ms(50);
    write_sensor_register(0x18, 0x39);
    for (uint8_t i = 0; i < 10; i++)
    {

        ID3 = read_sensor_register(0x00); // Read Product ID, ensure IC
        if (ID3 == D_P3325_ID)
        {
            DEBUG("Addr 0x00: 0x%02x -- 0x43\r\n", ID3);
            break;
        }
        delay_us(250);
    }
    // check_data = read_sensor_register(0x18);
    // DEBUG("Addr 0x18: 0x%02x -- 0x39\r\n", check_data);

    check_data = read_sensor_register(MOTION_REG);
    DEBUG("MOTION_REG: 0x%02x\r\n", check_data);
    check_data = read_sensor_register(DELTA_X_L_REG);
    DEBUG("DELTA_X_L_REG: 0x%02x\r\n", check_data);
    check_data = read_sensor_register(DELTA_X_H_REG);
    DEBUG("DELTA_X_H_REG: 0x%02x\r\n", check_data);
    check_data = read_sensor_register(DELTA_Y_L_REG);
    DEBUG("DELTA_Y_L_REG: 0x%02x\r\n", check_data);
    check_data = read_sensor_register(DELTA_Y_H_REG);
    DEBUG("DELTA_Y_H_REG: 0x%02x\r\n", check_data);

    delay_us(25);

    write_sensor_register(0x78, 0x80);
    check_data = read_sensor_register(0x78);
    DEBUG("Addr 0x78: 0x%02x -- 0x80\r\n", check_data);

    write_sensor_register(0x79, 0x80);
    check_data = read_sensor_register(0x79);
    DEBUG("Addr 0x79: 0x%02x -- 0x80\r\n", check_data);

    write_sensor_register(0x14, 0x80);
    check_data = read_sensor_register(0x14);
    DEBUG("Addr 0x14: 0x%02x -- 0x80\r\n", check_data);
    
    write_sensor_register(0x20, 0x40);
    check_data = read_sensor_register(0x20);
    DEBUG("Addr 0x20: 0x%02x -- 0x40\r\n", check_data);

    write_sensor_register(0x1A, 0x40);
    check_data = read_sensor_register(0x1A);
    DEBUG("Addr 0x1A: 0x%02x -- 0x40\r\n", check_data);

    write_sensor_register(0x47, 0x00);
    check_data = read_sensor_register(0x47);
    DEBUG("Addr 0x47: 0x%02x -- 0x00\r\n", check_data);

    write_sensor_register(0x48, 0x01);
    check_data = read_sensor_register(0x48);
    DEBUG("Addr 0x48: 0x%02x -- 0x01\r\n", check_data);

    write_sensor_register(0x60, 0x01);
    check_data = read_sensor_register(0x60);
    DEBUG("Addr 0x60: 0x%02x -- 0x01\r\n", check_data);

    write_sensor_register(0x69, 0x03);
    check_data = read_sensor_register(0x69);
    DEBUG("Addr 0x69: 0x%02x -- 0x03\r\n", check_data);

    write_sensor_register(0x1D, 0x90);
    check_data = read_sensor_register(0x1D);
    DEBUG("Addr 0x1D: 0x%02x -- 0x90\r\n", check_data);

    write_sensor_register(0x1B, 0x31);
    check_data = read_sensor_register(0x1B);
    DEBUG("Addr 0x1B: 0x%02x -- 0x31\r\n", check_data);

    write_sensor_register(0x24, 0x06);
    check_data = read_sensor_register(0x24);
    DEBUG("Addr 0x24: 0x%02x -- 0x06\r\n", check_data);

    write_sensor_register(0x56, 0x00);
    check_data = read_sensor_register(0x56);
    DEBUG("Addr 0x56: 0x%02x -- 0x00\r\n", check_data);

    write_sensor_register(0x2C, 0x8A);
    check_data = read_sensor_register(0x2C);
    DEBUG("Addr 0x2C: 0x%02x -- 0x8A\r\n", check_data);

    write_sensor_register(0x2D, 0x58);
    check_data = read_sensor_register(0x2D);
    DEBUG("Addr 0x2D: 0x%02x -- 0x58\r\n", check_data);

    write_sensor_register(0x7F, 0x01);
    check_data = read_sensor_register(0x7F);
    DEBUG("Addr 0x7F: 0x%02x -- 0x01\r\n", check_data);

    write_sensor_register(0x7A, 0x32);
    check_data = read_sensor_register(0x7A);
    DEBUG("Addr 0x7A: 0x%02x -- 0x32\r\n", check_data);

    write_sensor_register(0x6A, 0x93);
    check_data = read_sensor_register(0x6A);
    DEBUG("Addr 0x6A: 0x%02x -- 0x93\r\n", check_data);

    write_sensor_register(0x6B, 0x68);
    check_data = read_sensor_register(0x6B);
    DEBUG("Addr 0x6B: 0x%02x -- 0x68\r\n", check_data);

    write_sensor_register(0x6C, 0x71);
    check_data = read_sensor_register(0x6C);
    DEBUG("Addr 0x6C: 0x%02x -- 0x71\r\n", check_data);

    write_sensor_register(0x6D, 0x50);
    check_data = read_sensor_register(0x6D);
    DEBUG("Addr 0x6D: 0x%02x -- 0x50\r\n", check_data);

    write_sensor_register(0x7F, 0x00);
    check_data = read_sensor_register(0x7F);
    DEBUG("Addr 0x7F: 0x%02x -- 0x00\r\n", check_data);

    write_sensor_register(0x7F, 0x02);
    check_data = read_sensor_register(0x7F);
    DEBUG("Addr 0x7F: 0x%02x -- 0x02\r\n", check_data);

    write_sensor_register(0x29, 0x1C);
    check_data = read_sensor_register(0x29);
    DEBUG("Addr 0x29: 0x%02x -- 0x1C\r\n", check_data);

    write_sensor_register(0x7F, 0x00);
    check_data = read_sensor_register(0x7F);
    DEBUG("Addr 0x7F: 0x%02x -- 0x00\r\n", check_data);
#endif
    uint8_t ID3, readData1, readData2, i;
    delay_ms(50);
    sensor_sdio_wire_init(SPI_MISO_PIN, SPI_MOSI_PIN, SPI_SCK_PIN, SPI_NCS_PIN);
    SPI_SCK_OUTPUT_HIGH;
    SPI_NCS_OUTPUT_HIGH;
	write_sensor_register(Power_Up_Reset, 0x5A); //power up SPI
	delay_ms(10);
	
	for(i=0;i<10;i++)
	{
		ID3 = read_sensor_register(0x00);			//Read Product ID, ensure IC
		if(ID3==D_P3311_ID)
		{
			DEBUG("Addr 0x00: 0x%02x -- 0x50\r\n", ID3);
			break;
		}
	}

	write_sensor_register(0x40, 0x80);
	write_sensor_register(0x55, 0x01);
	//1ms least
	delay_ms(1);
	write_sensor_register(0x7f, 0x0e);
	
	write_sensor_register(0x43, 0x1d);
	readData1 = read_sensor_register(0x46);
	write_sensor_register(0x43, 0x1e);
	readData2 = read_sensor_register(0x46);
	write_sensor_register(0x7f, 0x14);
	write_sensor_register(0x6a, readData1);
	write_sensor_register(0x6c, readData2);

	for(i=0;i<70;i++)
	write_sensor_register(register_3311[i][0], register_3311[i][1]);		//Reset sensor

	i=55;
	while(i--) 
	{	
		readData1 = read_sensor_register(0x20);
		if(readData1==0x0F)  break;
		
		delay_us(974);
	}
	write_sensor_register(0x19,0x10);
	write_sensor_register(0x40,0x00);
	write_sensor_register(0x61,0xD5);
	write_sensor_register(0x7F,0x00);

	
	read_sensor_register(MOTION_addr3311);
	read_sensor_register(Delta_XL_addr3311); 
	read_sensor_register(Delta_XH_addr3311);
	read_sensor_register(Delta_YL_addr3311); 
	read_sensor_register(Delta_YH_addr3311);

	// if( (DEFAULT_SENSOR_TYPE_Byteidx1 & 0xc0) == Aangle_L)	//2836 ����
	// {
	// 	readData2 = read_sensor_register(Axis_Control);
	// 	readData2 &= ~0x60;	//Ĭ�϶���������40;
	// 	readData2 |= 0x80;
	// 	write_sensor_register(Axis_Control, readData2);	

	// }

	//mouse_sensor_corded_mode();

	readData2 = read_sensor_register(Config_addr3311);
	// if(usbmode_check != USB_MODE)
	// {
		// readData2 &= ~0x80;
		// write_sensor_register(Config_addr3325, readData2); 	//performance
	// }
	// else
	// {
		readData2 |= 0x80;	//Disable sensor rest mode
		//write_sensor_register(Config_addr3311, readData2);	//disable sleep
	// }
}

void mouse_sensor_pwr_down(void)
{
#if SENSOR_3325
    uint8_t n = 3;
    while(n != 0) {
        read_sensor_register(PID_REG);
        SPI_NCS_OUTPUT_LOW;
        sensor_sdio_write_byte(SHUTDOWN_REG | 0x80);
        delay_us(20);
        sensor_sdio_write_byte(0xB6);
        SPI_NCS_OUTPUT_HIGH;
        delay_ms(50);
        n--;
        read_sensor_register(PID_REG);
    }
#endif
#if SENSOR_3311
    write_sensor_register(Shutdown, 0xB6);
#endif
}

void set_mouse_sensor_dpi(uint8_t dpi_lever)
{
#if SENSOR_3325
    uint8_t dpi_val = 0;
    dpi_val = MOUSE_DPI_ARRAY[dpi_lever];
    if (mouse_sensor_cpi_config(dpi_val))
    {
        MOUSE_DPI_LEVER = dpi_lever;
        set_led_mouse_sensor(MOUSE_DPI_LEVER);
    }
#endif
#if SENSOR_3311
    uint8_t dpi_val = 0;
	byt_mouse_set_current_dpi(dpi_lever);
    dpi_val = MOUSE_DPI_ARRAY[dpi_lever];
    DEBUG("dpi_lever: 0x%02x\r\n", dpi_lever);
    if (mouse_sensor_cpi_config(dpi_val))
    {
        DEBUG("dpi_val: 0x%02x\r\n", dpi_val);
        MOUSE_DPI_LEVER = dpi_lever;
        set_led_mouse_sensor(MOUSE_DPI_LEVER);
    }
#endif
}

uint8_t mouse_sensor_init(uint8_t cpi_idx)
{
#if SENSOR_3325
    uint8_t retry_cnt = 0;

    mouse_sensor_config( );

    while(read_sensor_register(PID_REG) != 0x43) {
			DEBUG("PID_REG: 0x%02x\r\n" , read_sensor_register(PID_REG));
        if(retry_cnt >= 10) {
            DEBUG("Mouse sensor init error!\r\n");
            return 0;
        }
        retry_cnt++;
    }

    DEBUG("PID_REG: 0x%02x -- 0x43\r\n", read_sensor_register(PID_REG));
    DEBUG("IP_ID_REG: 0x%02x -- 0xBC\r\n", read_sensor_register(IP_ID_REG));
#ifndef BYYING_CODE
    mouse_sensor_cpi_config(cpi_idx);
#endif
    return 1;
#endif
#if SENSOR_3311
    uint8_t retry_cnt = 0;

    mouse_sensor_config();

    while(read_sensor_register(PID_REG) != D_P3311_ID) {
			DEBUG("PID_REG: 0x%02x\r\n" , read_sensor_register(PID_REG));
        if(retry_cnt >= 10) {
            DEBUG("Mouse sensor init error!\r\n");
            return 0;
        }
        retry_cnt++;
    }

    DEBUG("PID_REG:0x%02x\r\n", read_sensor_register(PID_REG));
    DEBUG("IP_ID_REG:0x%02x\r\n", read_sensor_register(IP_ID_REG));
#ifndef BYYING_CODE
    //mouse_sensor_cpi_config(cpi_idx);
	set_mouse_sensor_dpi(1);
#endif
    return 1;
#endif
}

void mouse_sensor_burst_data_read(uint8_t *rd_data)
{ 
#if SENSOR_3325
    uint8_t n = 0, data_len = 5;

    SPI_NCS_OUTPUT_LOW;
    sensor_sdio_write_byte(BURST_MOTION_READ_REG & 0x7F);

    SPI_DIO_INPUT_CFG;
//    delay_us(32);
    do {
        rd_data[n] = sensor_sdio_read_byte( );
        n++;
//        delay_us(1);
        __NOP();__NOP();__NOP();
    } while(data_len--);
    
    SPI_NCS_OUTPUT_HIGH;
#endif
#if SENSOR_3311
    uint8_t n = 0, data_len = 5;

    SPI_NCS_OUTPUT_LOW;
    sensor_sdio_write_byte(Motion_Burst);
    // delay_us(10);
    do {
        rd_data[n] = sensor_sdio_read_byte( );
        n++;
        // __NOP();__NOP();__NOP();
    } while(data_len--);
    SPI_NCS_OUTPUT_HIGH;
#endif
}

uint8_t mouse_sensor_motion_check(Mouse_Sensor_t *m_sensor)
{
#if SENSOR_3325
    uint8_t burst_data[12] = { 0 };
    uint8_t ret=0;
    if(!mouse_motion_check()) 
    {
    //    DEBUG("MOTION\r\n");
//        xc_gpio_write_pin(GPIO_1, GPIO_PIN_SET);  
        mouse_sensor_burst_data_read(burst_data);
        // DEBUG("burst_data %d\r\n",burst_data[0]);
//        xc_gpio_write_pin(GPIO_1, GPIO_PIN_RESET);  
        m_sensor->motion_sta  = burst_data[0];
        m_sensor->delta_x_val = burst_data[2] | (burst_data[3] << 8);
        m_sensor->delta_y_val = burst_data[4] | (burst_data[5] << 8);
		ret=1;
    } 
    // if(device_mode == DEVICE_MODE_RF24)
    //     sensor_sleep_io_config( );

	return ret;
//    uint8_t retry_cnt = 1;
//    xc_gpio_write_pin(GPIO_7, GPIO_PIN_SET);
//    do {
//        __disable_irq();
//        mouse_sensor_burst_data_read(burst_data);
//        __enable_irq();
//        if((m_sensor->motion_sta & 0x80) == 0x80 && 
//            m_sensor->motion_sta != 0xff) {
//            break;
//        } else {
//            __NOP();
//            retry_cnt++;
//        }
//    } while(retry_cnt < 3);

//    if((m_sensor->motion_sta & 0x80) == 0x80 && 
//        m_sensor->motion_sta != 0xff) {
////        xc_gpio_write_pin(GPIO_7, GPIO_PIN_SET);
//    } else {
//        xc_gpio_write_pin(GPIO_7, GPIO_PIN_SET);
//    }
//    for(uint8_t i=0; i<sizeof(burst_data); i++) 
//    {
//        DEBUG("%02x ", burst_data[i]);
//    }
//    DEBUG("\r\n");
#endif
#if SENSOR_3311
    uint8_t burst_data[6] = {0};
    uint8_t ret=0;
    uint8_t dpi_val = 0;
    // if(!mouse_motion_check()) 
    {
        mouse_sensor_burst_data_read(burst_data);
        if (burst_data[0] & 0x80)
        {
            if (burst_data[1] == 0)
            {
                dpi_val = MOUSE_DPI_ARRAY[MOUSE_DPI_LEVER];
                mouse_sensor_init(dpi_val);
            }else{
                m_sensor->motion_sta  = burst_data[0];
                m_sensor->delta_x_val = burst_data[2] | (burst_data[3] << 8);
                m_sensor->delta_y_val = burst_data[4] | (burst_data[5] << 8);
                ret=1;
            }
        }
    }
    return ret;
#endif

}

