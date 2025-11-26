#include "iap.h"
#include "stdint.h"
#include "stdio.h"
#include "string.h"
#include "xc_drv_spi.h"
#include "xc_drv_uart.h"

static uart_iap_t uart_iap_ctl = {.index = 0, .buff = ""};
// static FlashWriteBuf falsh_write_buf = {.buff = "", .index = 0};
sBOOT_MESSAGE param_buf;

void iap_flash_read_log(uint8_t *buff, uint16_t len)
{
#if IAP_DATA_LOG_ENABLE
    for (uint16_t m = 0; m < len; m++) {
        if (m % 32 == 0) {
            printf("\n");
            delay_ms(50);
        }
        printf("%02x-", buff[m]);
    }
#endif
}

uint16_t iap_flash_read_data_checksum(uint32_t addr, uint32_t len)
{
    uint16_t sum       = 0;
    uint32_t read_addr = addr;
    printf("start read flash addr 0x%x check.....\n", read_addr);
    const uint16_t unit  = 256;
    uint16_t unit_cnt    = len / unit;
    uint16_t unit_remain = len % unit;
    uint16_t cnt         = 0;
    uint8_t buff[unit];

    for (int i = 0; i < unit_cnt; i++) {
        xc_fmc_spi_flash_read(read_addr, buff, unit);
        for (uint16_t m = 0; m < unit; m++) {
            sum += buff[m];
        }
        read_addr += unit;
#if IAP_DATA_LOG_ENABLE
        iap_flash_read_log(buff, unit);
#endif
    }

    if (unit_remain != 0) {
        xc_fmc_spi_flash_read(read_addr, buff, unit_remain);

        for (uint16_t m = 0; m < unit_remain; m++) {
            sum += buff[m];
        }
#if IAP_DATA_LOG_ENABLE
        iap_flash_read_log(buff, unit_remain);
#endif
    }

    DEBUG("read sum= 0x%x \n", sum);

    return sum;
}

uint8_t pxi_ota_code_erase_onject(uint32_t offest)
{
    xc_fmc_spi_flash_erase_sector(offest);
}

uint8_t pxi_ota_code_wrtie(uint32_t offest, uint32_t len, uint8_t *p_buf)
{
    xc_fmc_spi_flash_write(offest, p_buf, len);
}

uint8_t pxi_ota_code_update(uint32_t sz, uint16_t checksun)
{
    if (checksun != iap_flash_read_data_checksum(param_buf.ParamUnit[0].BAddr, sz)) {
        return 0;
    }
    return 1;
}

void iap_uart_receive_cb(uint8_t *buff, uint16_t len)
{
    uart_iap_ctl.buff[uart_iap_ctl.index++] = buff[0];
}

void iap_uart_demo(void)
{
    DEBUG("__UART_DEMO__\n");

    uint8_t uart_handle = UART0_IDX;

    if (uart_handle == UART0_IDX) {
        GPIO_InitCfg_t gpio_cfg = {0};

        gpio_cfg.Mux            = GPIO_Mux0;
        gpio_cfg.Pull           = GPIO_PULLUP;
        gpio_cfg.Int            = NOT_INT;

        gpio_cfg.Pin            = GPIO_18;
        gpio_cfg.Dir            = GPIO_DIR_OUTPUT;
        gpio_cfg.FunSel         = UART0_TX;
        xc_gpio_init(&gpio_cfg);

        gpio_cfg.Pin    = GPIO_19;
        gpio_cfg.Dir    = GPIO_DIR_INPUT;
        gpio_cfg.FunSel = UART0_RX;
        xc_gpio_init(&gpio_cfg);

        UART_InitCfg_t uart_cfg      = {0};

        uart_cfg.Parity              = UART_PARITY_DISABLE;
        uart_cfg.StopBits            = UART_TCR_STOP_1BITS;
        uart_cfg.WordLength          = UART_DATA_8_BITS;
        uart_cfg.BaudRate            = UART_BAUDRATE_115200;
        uart_cfg.HardwareFlowControl = UART_HWFC_DISABLE;

        xc_uart_init(uart_handle, &uart_cfg);
    }

    xc_uart_register_receive_cb(iap_uart_receive_cb);

    xc_uart_enable_rx_it(uart_handle);

    if (uart_handle == UART0_IDX) {
        NVIC_EnableIRQ(UART0_IRQn);
    } else if (uart_handle == UART1_IDX) {
        NVIC_EnableIRQ(UART1_IRQn);
    } else if (uart_handle == UART2_IDX) {
        NVIC_EnableIRQ(UART2_IRQn);
    }
}

uint16_t iap_packet_judge_checksum(uint8_t *buff, uint16_t len, uint16_t *get_sum)
{
    uint16_t check_sum = 0;

    for (int i = 0; i < len; i++) {
        check_sum = check_sum + buff[i];
    }
    *get_sum = check_sum;

#if IAP_DATA_LOG_ENABLE
    printf("cal check sum=0x%x\n", check_sum);
    printf("packet check sum=0x%x\n", (buff[4096] << 8) + buff[4096 + 1]);
#endif
    if (check_sum != ((buff[4096] << 8) + buff[4096 + 1])) {
        DEBUG("line=%d, checksum error\n", __LINE__);
        return 0;
    }

    return 1;
}

static uint8_t ParseThePacket(uart_iap_t *uart_iap_ctl)
{
    uint16_t i = 0, k = 0;
    uint16_t pack_all     = 0;
    uint16_t cur_pack_idx = 0;
    uint16_t temp         = 0;
    uint16_t check_right;

    switch (uart_iap_ctl->buff[i]) {
        case 0xd7: // start characteristic
            uart_iap_ctl->packet_all = (uart_iap_ctl->buff[i + 1] << 24) + (uart_iap_ctl->buff[i + 2] << 16) +
                                       (uart_iap_ctl->buff[i + 3] << 8) + (uart_iap_ctl->buff[i + 4]);
            uart_iap_ctl->cur_packet_idx = (uart_iap_ctl->buff[i + 5] << 24) + (uart_iap_ctl->buff[i + 6] << 16) +
                                           (uart_iap_ctl->buff[i + 7] << 8) + (uart_iap_ctl->buff[i + 8]);
            if (uart_iap_ctl->cur_packet_idx == 1) {
                memcpy(&param_buf, &uart_iap_ctl->buff[i + IAP_DATA_POS], 256);
            }
#if IAP_DATA_LOG_ENABLE
            DEBUG("pack_all=%d,cur_pack_idx=%d\n", uart_iap_ctl->packet_all, uart_iap_ctl->cur_packet_idx);
#endif
            break;

        default:
            return 0;
    }

    for (k = 0; k < 4096; k++) {
        temp = temp + uart_iap_ctl->buff[k + 9];
    }

    check_right = iap_packet_judge_checksum(&uart_iap_ctl->buff[i + 9], 4096, &uart_iap_ctl->cur_packet_checksum);

    if (check_right != 1) {
        DEBUG("iap packet check_sum error\n");
        return 0;
    }

    return 1;
}

void iap_run()
{
    uint32_t addr            = 0;
    uint32_t len             = 0;
    uint32_t read_len        = 0;
    uint16_t flash_write_sum = 0;
    xc_fmc_spi_init_oprt();

    printf("start update fireware\n");
    do {

    } while (memcmp("IAP", uart_iap_ctl.buff, 3) != 0);
    printf("IAP\n");

    memset(&uart_iap_ctl, 0, sizeof(uart_iap_ctl));
    uart_iap_ctl.index = 0;

    while (1) {

        if (uart_iap_ctl.index == IAP_BUFF_SIZE) {

            uart_iap_ctl.index = 0;

            if (ParseThePacket(&uart_iap_ctl)) {

                if (uart_iap_ctl.cur_packet_idx == 1) {
                    // 第一包特殊处理，前256有效数据字节为参数
                    len  = FLASH_SECTOR_SIZE - 256;
                    addr = param_buf.ParamUnit[0].BAddr + (uart_iap_ctl.cur_packet_idx - 1) * FLASH_SECTOR_SIZE;
                    printf("wrtie add=0x%x\n", addr);
                    pxi_ota_code_wrtie(addr, len, (uart_iap_ctl.buff + IAP_DATA_POS + 256));
                    for (int i = 0; i < len; i++) {
                        flash_write_sum += uart_iap_ctl.buff[IAP_DATA_POS + 256 + i];
                    }

                    iap_flash_read_log(uart_iap_ctl.buff + IAP_DATA_POS + 256, len);

                } else {

                    len = FLASH_SECTOR_SIZE;
                    pxi_ota_code_wrtie(addr, len, (uart_iap_ctl.buff + IAP_DATA_POS));
                    for (int i = 0; i < len; i++) {
                        flash_write_sum += uart_iap_ctl.buff[i + IAP_DATA_POS];
                    }

                    iap_flash_read_log(uart_iap_ctl.buff + IAP_DATA_POS, len);
                }

                addr     += len;
                read_len += len;
                printf("#");
            }

            if (uart_iap_ctl.packet_all == uart_iap_ctl.cur_packet_idx) {

                NVIC_DisableIRQ(UART0_IRQn);
                printf("flash_write_sum=0x%x\n", flash_write_sum);

                if (pxi_ota_code_update(read_len, flash_write_sum)) {

                    pxi_ota_code_wrtie(OTA_PARAM_ADDR, 256, (uint8_t *)&param_buf);
                    printf("\n+verify successful,IAP completion!");

                } else {
                    DEBUG("%s,line=%d.flash write check error\n", __func__, __LINE__);
                    while (1)
                        ;
                }
            }
        }
    }
}
