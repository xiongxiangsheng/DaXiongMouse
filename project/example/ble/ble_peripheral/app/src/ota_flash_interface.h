#ifndef	__OTA_FLASH_INTERFACE_H_
#define	__OTA_FLASH_INTERFACE_H_

#if (USE_XIP)
#if (USE_ROM_FLASH)
#include "xc6xxx_fmc_spi.h"
#endif // (USE_ROM_FLASH)
#endif // !(USE_XIP)
#include <stdint.h>

extern void xc_fmc_spi_init_oprt(void);
extern void xc_fmc_spi_flash_power_down(void);
extern void xc_fmc_spi_flash_wake_up(void);
extern void xc_fmc_spi_flash_wait_busy(void);
extern void xc_fmc_spi_flash_write_enable(void);
extern void xc_fmc_spi_flash_erase_sector(uint32_t addr);
extern void xc_fmc_spi_flash_erase_page(uint32_t addr);
extern void xc_fmc_spi_flash_write_page(uint32_t addr, uint8_t *buff,
                                            uint16_t size);
extern void xc_fmc_spi_flash_read_page(uint32_t addr, uint8_t *buff,
                                           uint16_t size);
extern uint8_t xc_fmc_spi_flash_write(uint32_t addr, uint8_t *buff,
                                          uint16_t len);
extern uint8_t xc_fmc_spi_flash_read(uint32_t addr, uint8_t *buff,
                                         uint16_t len);


#define FMC_SPI_Flash_WritePage xc_fmc_spi_flash_write_page
#define FMC_SPI_Flash_ReadPage xc_fmc_spi_flash_read_page
#define FMC_SPI_Flash_Erase_Sector xc_fmc_spi_flash_erase_sector
#define FMC_SPI_Flash_Erase_Page xc_fmc_spi_flash_erase_page
#define FMC_FLASH_READ(addr,buff)  xc_fmc_spi_flash_read((uint32_t)addr, buff, FLASH_PAGE_SIZE)

typedef enum
{
    OP_IDEL = 0,
    OP_WIAT_WRITE ,
    OP_DO_WRITE ,
    OP_DONE_WRITE ,
    OP_WIAT_ERASE ,
    OP_DO_ERASE ,
    OP_DONE_ERASE ,
    OP_WIAT_PAGE_ERASE,
} op_t;

typedef struct
{
    uint8_t  op_state;
    uint32_t op_addr;
    uint8_t	 __attribute__((aligned(4))) op_buff[(256+8)];	
    // SPI_TypeDef *spi_handle;
} op_flash_t;

extern op_flash_t op_flash;

void ble_flash_handle(void);

int ble_flash_later_write_page(uint8_t *buff, uint32_t PageAddR);

int ble_flash_later_sector_erase(uint32_t addr);

int ble_flash_later_page_erase(uint32_t addr);


uint8_t ble_flash_check_idle(void);

uint8_t ble_flash_get_state(void);

int ble_flash_later_page_erase(uint32_t addr);

#endif // __OTA_FLASH_INTERFACE_H_


