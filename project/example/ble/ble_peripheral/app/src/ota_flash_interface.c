#include "ota_flash_interface.h"
#include "arch.h"
#include "dbg.h"
// extern uint8_t ble_flash_operation_can_check(void);
#include "ota_protocol.h"

#include "app_sys_config.h"

#include "xc_drv_fmc_spi.h"

op_flash_t op_flash = {
    OP_IDEL,
};

uint8_t ble_flash_check_idle(void)
{
	if (op_flash.op_state == OP_IDEL)
		return 1;
	else 
		return 0;
}

uint8_t ble_flash_get_state(void)
{
	return op_flash.op_state;
}


// extern op_flash_t op_flash;
int ble_flash_later_sector_erase(uint32_t addr)
{
    if (op_flash.op_state != OP_IDEL) {
        return -1;
    }

	if (rf_switch_mode != MODE_BLE)
	{
		GLOBAL_INT_DISABLE();
		FMC_SPI_Flash_Erase_Sector(addr); 
		GLOBAL_INT_RESTORE();
		return 0;
	}
    // SPI_TypeDef *spi_handle = XC_SPI0;

    // op_flash.spi_handle = spi_handle;
    op_flash.op_state = OP_WIAT_ERASE;
    op_flash.op_addr  = addr;

    return 0;
}

int ble_flash_later_write_page(uint8_t *buff, uint32_t PageAddR)
{
    if (op_flash.op_state != OP_IDEL) {
        return -1;
    }

	if (rf_switch_mode != MODE_BLE)
	{
		FMC_SPI_Flash_WritePage(PageAddR, buff, 256);
		return 0;
	}
    // SPI_TypeDef *spi_handle = XC_SPI0;

    // op_flash.spi_handle = spi_handle;
    op_flash.op_state = OP_WIAT_WRITE;
    op_flash.op_addr  = PageAddR;

    for (int i = 0; i < FLASH_PAGE_SIZE; i++) {
        op_flash.op_buff[i] = buff[i];
    }

    return 0;
}
int ble_flash_later_page_erase(uint32_t addr)
{
    if (op_flash.op_state != OP_IDEL) {
        return -1;
    }

	if (rf_switch_mode != MODE_BLE)
	{
		GLOBAL_INT_DISABLE();
		FMC_SPI_Flash_Erase_Page(addr);
		GLOBAL_INT_RESTORE();
		return 0;
	}
    op_flash.op_state = OP_WIAT_PAGE_ERASE;
    op_flash.op_addr  = addr;

    return 0;
}

void ble_flash_handle(void)
{
    if (op_flash.op_state == OP_IDEL) {
        return;
    } else if (op_flash.op_state == OP_WIAT_WRITE) {
        {
            //  LOGI("FMC_SPI_Flash_WritePage: op_flash.op_addr=%x\n",
            //  op_flash.op_addr);
            GLOBAL_INT_DISABLE();
            FMC_SPI_Flash_WritePage(op_flash.op_addr, op_flash.op_buff, 256);
            //             if(op_flash.op_addr==0x31000 ||
            //             op_flash.op_addr==OTA_PARAM_ADDR){
            //                 uint8_t data[FLASH_PAGE_SIZE];
            //                FMC_SPI_Flash_ReadPage(op_flash.op_addr, data,
            //                FLASH_PAGE_SIZE); LOGI("Flash Read data: \n");
            //                 for(uint16_t i = 0; i<FLASH_PAGE_SIZE; i++)
            //                 {
            //                     LOGI("%02x ", data[i]);
            //                 }
            //                 LOGI("\n");
            //                 LOGI("raw data: \n");
            //                 for(uint16_t i = 0; i<FLASH_PAGE_SIZE; i++)
            //                 {
            //                     LOGI("%02x ", op_flash.op_buff[i]);
            //                 }
            //                 LOGI("\n");
            //             }
            //             if( op_flash.op_addr==OTA_PARAM_ADDR){
            //                 LOGI("Flash write data: \n");
            //                   FMC_SPI_Flash_ReadPage(op_flash.op_addr, data,
            //                   FLASH_PAGE_SIZE);
            //                LOGI("Flash Read data: \n");
            //                 for(uint16_t i = 0; i<FLASH_PAGE_SIZE; i++)
            //                 {
            //                     LOGI("%02x ", op_flash.op_buff[i]);
            //                 }
            //                 LOGI("\n");
            //                  for(uint16_t i = 0; i<FLASH_PAGE_SIZE; i++)
            //                 {
            //                     LOGI("%02x ", data[i]);
            //                 }
            //                 LOGI("\n");
            //             }
            GLOBAL_INT_RESTORE();
            op_flash.op_state = OP_IDEL;
        }
    } else if (op_flash.op_state == OP_WIAT_ERASE) {
        {
            //  LOGI("FMC_SPI_Flash_Erase_Sector: op_flash.op_addr=%x\n",
            //  op_flash.op_addr);
            GLOBAL_INT_DISABLE();
            FMC_SPI_Flash_Erase_Sector(op_flash.op_addr);
            GLOBAL_INT_RESTORE();
            //            LOGI("FMC_SPI_Flash_Erase_Sector:
            //            op_flash.op_addr1=%x\n", op_flash.op_addr);
            //            {
            //                uint8_t data[FLASH_PAGE_SIZE];
            //                FMC_SPI_Flash_ReadPage(op_flash.op_addr, data,
            //                FLASH_PAGE_SIZE);
            ////                LOGI("Erase Read data: \n");
            ////                for(uint16_t i = 0; i<FLASH_PAGE_SIZE; i++)
            ////                {
            ////                    LOGI("%02x ", data[i]);
            ////                }
            ////                LOGI("\n");
            //            }
            op_flash.op_state = OP_IDEL;
        }
    } else if (op_flash.op_state == OP_WIAT_PAGE_ERASE) {
        {

            LOGI("FMC_SPI_Flash_Erase_Page: op_flash.op_addr=%x\n",
                 op_flash.op_addr);
            GLOBAL_INT_DISABLE();
            FMC_SPI_Flash_Erase_Page(op_flash.op_addr);
            GLOBAL_INT_RESTORE();
            op_flash.op_state = OP_IDEL;
        }
    }
}
