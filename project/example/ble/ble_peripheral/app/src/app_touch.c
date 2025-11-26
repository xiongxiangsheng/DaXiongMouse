#include "app_touch.h"
#include "xc_drv_gpio.h"
#include "app_hid.h"
#include "app_sys_config.h"

uint8_t touchPadFlag = 0;
#if TOUCHPAD_ENABLE

extern void hids_device_send_touch_report(uint8_t att_idx, uint8_t *data, uint8_t len);
extern void hids_device_send_input_report(uint8_t att_idx, uint8_t *data, uint8_t len);
extern void hids_device_send_consumer_report(uint8_t att_idx, uint8_t *data, uint8_t len);


uint8_t touchPadOFFFlag = 0;
uint8_t manualTouchPadOFFFlag = 0;

#define SYD9557M_READ_ADDR          0x51
#define SYD9557M_WRITE_ADDR         0x50
uint8_t touchPadDataBuff[6] = {0};
struct touchpad_event {
    uint8_t gesture_event;		//
    uint8_t gesture_event1;		//
    uint8_t x;
    uint8_t y;
    uint8_t gesture_Twheel;		//
};
struct touchpad_event touchpad;

#define touchPaddelay(dly_t)    \
    for(uint8_t i=0;i<dly_t;i++);

#define IIC_SCL_H(scl)    \
	xc_gpio_write_pin(scl,GPIO_PIN_SET)

#define IIC_SCL_L(scl)    \
    xc_gpio_write_pin(scl,GPIO_PIN_RESET)

#define IIC_SDA_DIR(sda, val) \
    {xc_gpio_direction_config(sda,GPIO_DIR_INPUT);xc_gpio_pull_config(sda,val);}

#define IIC_SDA_H(sda)    \
    xc_gpio_write_pin(sda,GPIO_PIN_SET)

#define IIC_SDA_L(sda)    \
    xc_gpio_write_pin(sda,GPIO_PIN_RESET)

#define IIC_SDA_READ(sda) \
    xc_gpio_read_pin(sda)


#define	DELAY_TIME	20
void soft_iic_start(void)
{
    IIC_SDA_H(CST128_SDA);
    touchPaddelay(DELAY_TIME);
    IIC_SCL_H(CST128_SCL);
	touchPaddelay(DELAY_TIME*2);
    IIC_SDA_L(CST128_SDA);
	touchPaddelay(DELAY_TIME);
    IIC_SCL_L(CST128_SCL);
	touchPaddelay(DELAY_TIME);
}

void soft_iic_stop(void)
{
    IIC_SDA_L(CST128_SDA);
	touchPaddelay(DELAY_TIME);
    IIC_SCL_H(CST128_SCL);
	touchPaddelay(DELAY_TIME*2);
    IIC_SDA_H(CST128_SDA);
	touchPaddelay(DELAY_TIME);
}


static uint8_t soft_iic_check_ack(void)
{
    uint8_t ack;
	
	
	
    IIC_SDA_DIR(CST128_SDA, GPIO_PULLUP);
    IIC_SCL_L(CST128_SCL);
	touchPaddelay(DELAY_TIME);

    IIC_SCL_H(CST128_SCL);
	touchPaddelay(DELAY_TIME);

    if (IIC_SDA_READ(CST128_SDA) == 0) {
        ack = 1;
    } else {
        ack = 0;
    }
	touchPaddelay(DELAY_TIME);

    IIC_SCL_L(CST128_SCL);
    touchPaddelay(DELAY_TIME);
    xc_gpio_direction_config(CST128_SDA,GPIO_DIR_INPUT);
	xc_gpio_pull_config(CST128_SDA,GPIO_PULLDOWN);
	xc_gpio_direction_config(CST128_SDA,GPIO_DIR_OUTPUT);
    IIC_SDA_L(CST128_SDA);

    return ack;
}


uint8_t soft_iic_tx_byte(uint8_t byte)
{
    uint8_t i;//, ret;

    IIC_SCL_L(CST128_SCL);
    for (i = 0; i < 8; i++)
    {  //MSB FIRST
        if ((byte << i) & 0x80)
        {
            IIC_SDA_H(CST128_SDA);
        }
        else
        {
            IIC_SDA_L(CST128_SDA);
        }
        asm("nop");

        IIC_SCL_H(CST128_SCL);
		touchPaddelay(DELAY_TIME*2);
        IIC_SCL_L(CST128_SCL);
        asm("nop");
    }
    return soft_iic_check_ack();
}


static void soft_iic_rx_ack(void)
{
    xc_gpio_direction_config(CST128_SDA,GPIO_DIR_INPUT);
	xc_gpio_pull_config(CST128_SDA,GPIO_PULLDOWN);
	xc_gpio_direction_config(CST128_SDA,GPIO_DIR_OUTPUT);
    IIC_SDA_L(CST128_SDA);
	touchPaddelay(DELAY_TIME);
    IIC_SCL_H(CST128_SCL);
	touchPaddelay(DELAY_TIME*2);
    IIC_SCL_L(CST128_SCL);
	touchPaddelay(DELAY_TIME);
}

static void soft_iic_rx_nack(void)
{
    xc_gpio_direction_config(CST128_SDA,GPIO_DIR_INPUT);
	xc_gpio_pull_config(CST128_SDA,GPIO_PULLDOWN);
	xc_gpio_direction_config(CST128_SDA,GPIO_DIR_OUTPUT);
    IIC_SDA_H(CST128_SDA);
	touchPaddelay(DELAY_TIME);
    IIC_SCL_H(CST128_SCL);
	touchPaddelay(DELAY_TIME*2);
    IIC_SCL_L(CST128_SCL);
	touchPaddelay(DELAY_TIME);
}


uint8_t soft_iic_rx_byte(uint8_t ack)
{
    uint8_t byte = 0, i;
    IIC_SDA_DIR(CST128_SDA, GPIO_PULLUP);

    for (i = 0; i < 8; i++)
    {
        asm("nop");
        IIC_SCL_H(CST128_SCL);
        asm("nop");
        byte = byte << 1;
        if (IIC_SDA_READ(CST128_SDA))
        {
            byte |= 1;
        }
        asm("nop");
        IIC_SCL_L(CST128_SCL);
        asm("nop");
    }

    if (ack)
    {
        soft_iic_rx_ack();
    } else {
        soft_iic_rx_nack();
    }
    return byte;
}

uint8_t syd9557m_get_ndata(uint8_t *buf, uint8_t data_len)
{
    uint8_t read_len = 0;

    soft_iic_start();
    if (0 == soft_iic_tx_byte(SYD9557M_WRITE_ADDR)) {   //check ack
        read_len = 0;
        goto __gdend;
    }
    if (0 == soft_iic_tx_byte(0x00))
    {                  //check ack
        read_len = 0;
        goto __gdend;
    }
    soft_iic_stop();
    soft_iic_start();
    if (0 == soft_iic_tx_byte(SYD9557M_READ_ADDR)) {    //check ack
        read_len = 0;
        goto __gdend;
    }

    for (; data_len > 1; data_len--)
    {
        *buf++ = soft_iic_rx_byte(1);
        read_len ++;
    }
    *buf = soft_iic_rx_byte(0);
    read_len ++;

__gdend:
    soft_iic_stop();
    return read_len;
}

uint8_t twoFingerTwheelCount = 0;
uint8_t mouseSendFlag = 0;
uint8_t twoFingerFlag = 0;
uint8_t cleanKeyboardFlag = 0;
uint8_t threeFingerFirstFlag = 0;
extern flash_buff_t flash_buff;

void dataTransToMouse(uint8_t *buf)
{
	  uint8_t mouse_report[5] = {0};
    uint8_t mouseBuff[5] = {0};
	  uint8_t key_report[8] = {0};
		
    if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS)
    {
		switch (buf[1])
		{
			case 0x0:                                                                   ///have not gesture
					mouseBuff[1] = buf[3];
					mouseBuff[2] = buf[4];
					if (threeFingerFirstFlag)
					{
						threeFingerFirstFlag = 0;
						memset(key_report, 0x0, 8);
						hids_device_send_input_report(0x10, key_report, sizeof(key_report));
					}
					mouseSendFlag = 1;
					break;
     //////////////////////////////////////////////////////////////////////////////////
     //////////////////////////////////////////////////////////////////////////////////zoom in
            case 0x1:
                key_report[0] |= _KEY_LC_BIT;
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                mouseBuff[0] = 0;
                mouseBuff[1] = 0;
                mouseBuff[2] = 0;
                mouseBuff[3] = 0x01;
                mouseBuff[4] = 0;
                mouseSendFlag = 1;
                twoFingerFlag = 1;
                cleanKeyboardFlag = 1;
                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////zoom out
            case 0x2:
                key_report[0] |= _KEY_LC_BIT;
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                mouseBuff[0] = 0;
                mouseBuff[1] = 0;
                mouseBuff[2] = 0;
                mouseBuff[3] = 0xFF;
                mouseBuff[4] = 0;
                mouseSendFlag = 1;
                twoFingerFlag = 1;
                cleanKeyboardFlag = 1;
                break;
     ////////////////////////////////////////////////////////////////////////////////////                       111
     ////////////////////////////////////////////////////////////////////////////////////
            case 0x3:                                               //single finger click
                mouseBuff[0] |= 0x01;			                    //send left key of mouse
                mouseBuff[1] = buf[3];
                mouseBuff[2] = buf[4];
                mouseSendFlag = 1;
                break;
     ////////////////////////////////////////////////////////////////////////////////////                       111
     ////////////////////////////////////////////////////////////////////////////////////
            case 0x4:                                               //double finger click
                mouseBuff[0] |= 0x02;                             //send right key of mouse
                mouseBuff[1] = buf[3];
                mouseBuff[2] = buf[4];
                mouseSendFlag = 1;
                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 0x05:                                              //triple finger click
                key_report[0] = _KEY_LM_BIT;                           //win + S
                key_report[2] = _KEY_S;
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                cleanKeyboardFlag = 1;
                break;
						
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 6:                                                 //edge from left to right
                key_report[0] = _KEY_LM_BIT;                       //win + tab
                key_report[2] = _KEY_TAB;
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                cleanKeyboardFlag = 1;
                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 7:                                                 //edge from right to left
                key_report[0] = _KEY_LM_BIT;                       //win + A
                key_report[2] = _KEY_A;
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                cleanKeyboardFlag = 1;
                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 8:                                                 //edge from up to down
                key_report[0] = _KEY_LM_BIT;                       //win + arrow of down
                key_report[2] = _KEY_DOWN;
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                cleanKeyboardFlag = 1;
                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 9:                                                 //edge from down to up
                key_report[0] = _KEY_LM_BIT;                       //win + arrow of up
                key_report[2] = _KEY_UP;
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                cleanKeyboardFlag = 1;
                break;
						
						
						
						
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 0x0A:                                              //four finger click
                key_report[0] = _KEY_LM_BIT;                           //win + A
                key_report[2] = _KEY_A;
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                cleanKeyboardFlag = 1;
                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 0x10:                                              //triple finger from left to right
                if(threeFingerFirstFlag == 0)
                {
                    threeFingerFirstFlag = 1;
                    key_report[0] = _KEY_LA_BIT;             //WIN
                    key_report[2] = _KEY_TAB;                   //TAB
                }
                else
                {
                    key_report[0] = _KEY_LA_BIT;             //WIN
                    key_report[2] = _KEY_RIGHT;
                }
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));

                memset(key_report, 0x0, 8);
                key_report[0] = _KEY_LA_BIT;                 //WIN
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                break;
    // ////////////////////////////////////////////////////////////////////////////////////
    // ////////////////////////////////////////////////////////////////////////////////////
            case 0x11:                                              //triple finger from right to left
                if(threeFingerFirstFlag==0)
                {
                    threeFingerFirstFlag = 1;
                    key_report[0] = _KEY_LA_BIT | _KEY_LS_BIT; //ALT + SHIFT
                    key_report[2] = _KEY_TAB;                        //TAB
                }
                else
                {
                    key_report[0] = _KEY_LA_BIT;                   //ALT
                    key_report[2] = _KEY_LEFT;
                }
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));

                memset(key_report, 0x0, 8);
                key_report[0] = _KEY_LA_BIT;                       //ALT
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                break;
    ////////////////////////////////////////////////////////////////////////////////////
    ////////////////////////////////////////////////////////////////////////////////////
            case 0x12:                                              //triple finger from up to down
                key_report[0] = _KEY_LM_BIT;                         //win + D
                key_report[2] = _KEY_D;
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                cleanKeyboardFlag = 1;
                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 0x13:                                              //triple finger from down to up
                key_report[0] = _KEY_LM_BIT;                      //Alt + tab
                key_report[2] = _KEY_TAB;
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                cleanKeyboardFlag = 1;
                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 0x14:                                              //triple finger from up to down but must triple finger triggle horizontal first
                key_report[0] = _KEY_LA_BIT;                  //WIN
                key_report[2] = _KEY_DOWN;
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));

                memset(key_report, 0x0, 8);
                key_report[0] = _KEY_LA_BIT;                  //WIN
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                break;
            case 0x15:
                key_report[0] = _KEY_LA_BIT;                  //WIN
                key_report[2] = _KEY_UP;
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));

                memset(key_report, 0x0, 8);
                key_report[0] = _KEY_LA_BIT;                  //WIN
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                break;
            case 0xF0:
                break;
            default:
                break;
					}
	}
    else if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_IOS)
    {
        switch (buf[1])
        {
            case 0x0:                                                           ///????,??????
								mouseBuff[1] = buf[3];
								mouseBuff[2] = buf[4];
                if (threeFingerFirstFlag)
                {
                    threeFingerFirstFlag = 0;
                    memset(key_report, 0x0, sizeof(key_report));
                    hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                }
                mouseSendFlag = 1;
                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 0x1:                                     //??    WIN + "+"
                key_report[0] |= _KEY_LM_BIT;
                key_report[2] = _KEY_KPPLUS;
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                twoFingerFlag = 1;
                cleanKeyboardFlag = 1;
                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 0x2:                                    //??    WIN + "-"
                key_report[0] |= _KEY_LM_BIT;
                key_report[2] = _KEY_KPMINUS;
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                twoFingerFlag = 1;
                cleanKeyboardFlag = 1;
                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 0x3:                                               //single finger click
                mouseBuff[0] |= 0x01;			                    //send left key of mouse
                mouseBuff[1] = buf[3];
                mouseBuff[2] = buf[4];
                mouseSendFlag = 1;
                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 0x4:                                                //single finger click
                mouseBuff[0] |= 0x02;			                    //send left key of mouse
                mouseBuff[1] = buf[3];
                mouseBuff[2] = buf[4];
                mouseSendFlag = 1;
                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 0x5:                                               //??????
                mouseBuff[0] |= 0x04;			                    //send left key of mouse
                mouseBuff[1] = buf[3];
                mouseBuff[2] = buf[4];
                mouseSendFlag = 1;
                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 6:                                                 //???????
                key_report[0] = _KEY_LM_BIT | _KEY_LS_BIT;                           //win + Shift
                key_report[2] = _KEY_TAB;
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));

                cleanKeyboardFlag = 1;
                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 7:                                                 //???????
                key_report[0] = _KEY_LM_BIT;                           //win
                key_report[2] = _KEY_TAB;                       //TAB
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                cleanKeyboardFlag = 1;
                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 8:                                                 //???????
                key_report[0] = 0x23;                           
                key_report[1] = 0x02;
								
                hids_device_send_consumer_report(0x10, key_report, 2);
                key_report[0] = 0;                          
                key_report[1] = 0;
                hids_device_send_consumer_report(0x10, key_report, 2);
//                delay_2ms(5);
                key_report[0] = 0x23;                         
                key_report[1] = 0x02;
                hids_device_send_consumer_report(0x10, key_report, 2);
                key_report[0] = 0;                           
                key_report[1] = 0;
                hids_device_send_consumer_report(0x10, key_report, 2);
                cleanKeyboardFlag = 1;
                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 9:                                                 //???????
                key_report[0] = _KEY_LM_BIT | _KEY_LA_BIT;                           //WIN + ALT + D
                key_report[2] = _KEY_D;
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                cleanKeyboardFlag = 1;
                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 0x0A:                                              //??????
                key_report[0] = _KEY_LM_BIT | _KEY_LS_BIT;                           //win +Shift
                key_report[2] = _KEY_3;
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                cleanKeyboardFlag = 1;
                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 0x10:                                              //??????
                if(threeFingerFirstFlag == 0)
                {
                    threeFingerFirstFlag = 1;
                    key_report[0] = _KEY_LM_BIT;             //WIN
                    key_report[2] = _KEY_TAB;                   //TAB
                }
                else
                {
                    key_report[0] = _KEY_LM_BIT;             //WIN
                    key_report[2] = _KEY_RIGHT;
                }
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));

                memset(key_report, 0x0, sizeof(key_report));
                key_report[0] = _KEY_LM_BIT;                 //WIN
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                break;
    // ////////////////////////////////////////////////////////////////////////////////////
    // ////////////////////////////////////////////////////////////////////////////////////
            case 0x11:                                              //??????
                if(threeFingerFirstFlag==0)
                {
                    threeFingerFirstFlag = 1;
                    key_report[0] = 0x0A;                       //WIN + SHIFT
                    key_report[2] = _KEY_TAB;                   //TAB
                }
                else
                {
                    key_report[0] = _KEY_LM_BIT;             //WIN
                    key_report[2] = _KEY_LEFT;
                }
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));

                memset(key_report, 0x0, sizeof(key_report));
                key_report[0] = _KEY_LM_BIT;                 //WIN
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 0x12:                                              //??????
                if(threeFingerFirstFlag==0)
                {
                    key_report[0] = 0x08;                            //win

                    hids_device_send_input_report(0x10, key_report, sizeof(key_report));
//                    delay_2ms(20);

                    key_report[0] = 0x08;                            //win
                    key_report[2] = _KEY_H;                          //D
                    hids_device_send_input_report(0x10, key_report, sizeof(key_report));
//                    delay_2ms(20);
                    memset(key_report, 0x0, sizeof(key_report));
                    key_report[0] = 0x08;                            //win

                    hids_device_send_input_report(0x10, key_report, sizeof(key_report));
//                    delay_2ms(20);
                    cleanKeyboardFlag = 1;
                }
                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 0x13:                                              //??????
                if(threeFingerFirstFlag==0)
                {
                    key_report[0] = 0x08;                            //win

                    hids_device_send_input_report(0x10, key_report, sizeof(key_report));
//                    delay_2ms(20);
                    key_report[0] = 0x08;                            //win
                    key_report[2] = _KEY_TAB;                        //TAB
                    hids_device_send_input_report(0x10, key_report, sizeof(key_report));
//                    delay_2ms(20);
                    memset(key_report, 0x0, sizeof(key_report));
                    key_report[0] = 0x08;                            //win

                    hids_device_send_input_report(0x10, key_report, sizeof(key_report));
//                    delay_2ms(20);
                    cleanKeyboardFlag = 1;
                }
                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 0x14:                                              //??????
                key_report[0] = _KEY_LM_BIT;                  //WIN
                key_report[2] = _KEY_DOWN;
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));

                memset(key_report, 0x0, sizeof(key_report));
                key_report[0] = _KEY_LM_BIT;                  //WIN
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                break;
            case 0x15:
                key_report[0] = _KEY_LM_BIT;                  //WIN
                key_report[2] = _KEY_UP;
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));

                memset(key_report, 0x0, sizeof(key_report));
                key_report[0] = _KEY_LM_BIT;                  //WIN
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                break;
            case 0xF0:
                break;
            default:
                break;
        }
    }
		
    else if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_ANDROID)
    {
        switch (buf[1])
        {
            case 0x0:                                                           ///????,??????
								mouseBuff[1] = buf[3];
								mouseBuff[2] = buf[4];
                if (threeFingerFirstFlag)
                {
                    threeFingerFirstFlag = 0;
                    memset(key_report, 0x0, 8);
                    hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                }
                mouseSendFlag = 1;
                break;
     //////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 0x1:
                key_report[0] |= _KEY_LC_BIT;
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                mouseBuff[0] = 0;
                mouseBuff[1] = 0;
                mouseBuff[2] = 0;
                mouseBuff[3] = 0x01;
                mouseBuff[4] = 0;
                mouseSendFlag = 1;
                twoFingerFlag = 1;
                cleanKeyboardFlag = 1;
                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 0x2:
                key_report[0] |= _KEY_LC_BIT;
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                mouseBuff[0] = 0;
                mouseBuff[1] = 0;
                mouseBuff[2] = 0;
                mouseBuff[3] = 0xFF;
                mouseBuff[4] = 0;
                mouseSendFlag = 1;
                twoFingerFlag = 1;
                cleanKeyboardFlag = 1;
                break;
     ////////////////////////////////////////////////////////////////////////////////////                       111
     ////////////////////////////////////////////////////////////////////////////////////
            case 0x3:                                               //??????
                mouseBuff[0] |= 0x01;			                    //send left key of mouse
                mouseBuff[1] = buf[3];
                mouseBuff[2] = buf[4];
                mouseSendFlag = 1;
                break;
//                break;
     ////////////////////////////////////////////////////////////////////////////////////                       111
     ////////////////////////////////////////////////////////////////////////////////////
            case 0x4:                                             
                mouseBuff[0] |= 0x02;			                    //send left key of mouse
                mouseBuff[1] = buf[3];
                mouseBuff[2] = buf[4];
                mouseSendFlag = 1;
                break;
//                break;
     ////////////////////////////////////////////////////////////////////////////////////                       111
     ////////////////////////////////////////////////////////////////////////////////////
//            case 0x5:                                               //??????
//                key_report[0] = 0x08;                               //win + S
//                key_report[2] = _KEY_S;
//                hid_report_send(KEYBOARD_REPORT_ID, key_report, 8);
//                cleanKeyboardFlag = 1;
//                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 6:                                                 //???????
                key_report[0] = _KEY_LA_BIT | _KEY_LS_BIT;                       //alt+shift + tab
                key_report[2] = _KEY_TAB;
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                cleanKeyboardFlag = 1;
                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 7:                                                 //???????
                key_report[0] = _KEY_LA_BIT;     //win +  +
                key_report[2] = _KEY_TAB;                         //Tab
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                cleanKeyboardFlag = 1;
                break;
//     ////////////////////////////////////////////////////////////////////////////////////
//     ////////////////////////////////////////////////////////////////////////////////////
//            case 8:                                                 //???????
//                key_report[0] = 0x08;                           //win +
//                key_report[2] = _KEY_DOWN;                      //DOWN
//                hid_report_send(KEYBOARD_REPORT_ID, key_report, 8);
//                cleanKeyboardFlag = 1;
//                break;
//     ////////////////////////////////////////////////////////////////////////////////////
//     ////////////////////////////////////////////////////////////////////////////////////
//            case 9:                                                 //???????
//                key_report[0] = 0x08;                           //WIN + B
//                key_report[2] = _KEY_B;
//                hid_report_send(KEYBOARD_REPORT_ID, key_report, 8);
//                cleanKeyboardFlag = 1;
//                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 0x0A:                                              //??????
                key_report[0] = 0;
                key_report[2] = _KEY_SYSRQ;
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                cleanKeyboardFlag = 1;
                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 0x10:                                              //??????
                if(threeFingerFirstFlag == 0)
                {
                    threeFingerFirstFlag = 1;
                    key_report[0] = _KEY_LA_BIT;             //WIN
                    key_report[2] = _KEY_TAB;                   //TAB
                }
                else
                {
                    key_report[0] = _KEY_LA_BIT;             //WIN
                    key_report[2] = _KEY_RIGHT;
                }
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));

                memset(key_report, 0x0, 8);
                key_report[0] = _KEY_LA_BIT;                 //WIN
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                break;
    // ////////////////////////////////////////////////////////////////////////////////////
    // ////////////////////////////////////////////////////////////////////////////////////
            case 0x11:                                              //??????
                if(threeFingerFirstFlag==0)
                {
                    threeFingerFirstFlag = 1;
                    key_report[0] = _KEY_LA_BIT | _KEY_LS_BIT; //ALT + SHIFT
                    key_report[2] = _KEY_TAB;                        //TAB
                }
                else
                {
                    key_report[0] = _KEY_LA_BIT;                   //ALT
                    key_report[2] = _KEY_LEFT;
                }
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));

                memset(key_report, 0x0, 8);
                key_report[0] = _KEY_LA_BIT;                       //ALT
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                break;
    ////////////////////////////////////////////////////////////////////////////////////
    ////////////////////////////////////////////////////////////////////////////////////
            case 0x12:                                              //??????
                key_report[0] = 0x24;                           //win
                key_report[1] = 0x02;

                hids_device_send_consumer_report(0x10, key_report, 2);
                key_report[0] = 0;                           //win
                key_report[1] = 0;
                hids_device_send_consumer_report(0x10, key_report, 2);
//                delay_2ms(5);
                cleanKeyboardFlag = 1;
                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 0x13:                                              //??????
                key_report[0] = _KEY_LA_BIT;                           //Alt + tab
                key_report[2] = _KEY_TAB;
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                cleanKeyboardFlag = 1;
                break;
     ////////////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////////////////////////////////////////////////////
            case 0x14:                                              //??????
                key_report[0] = _KEY_LA_BIT;                  //WIN
                key_report[2] = _KEY_DOWN;
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));

                memset(key_report, 0x0, 8);
                key_report[0] = _KEY_LA_BIT;                  //WIN
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                break;
            case 0x15:
                key_report[0] = _KEY_LA_BIT;                  //WIN
                key_report[2] = _KEY_UP;
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));

                memset(key_report, 0x0, 8);
                key_report[0] = _KEY_LA_BIT;                  //WIN
                hids_device_send_input_report(0x10, key_report, sizeof(key_report));
                break;
            case 0xF0:
                break;
            default:
                break;
        }
    }
		
		
	//////////////////////////////////////////////////////////////////////////////////////////////////2021-5-19
    if((buf[2] & 0x40) != 0)              //˫ָвЂ۬֯ìע0xFF
    {
        twoFingerTwheelCount++;
        if(twoFingerTwheelCount >= 2)
        {
            twoFingerTwheelCount = 0;
            twoFingerFlag = 1;
            mouseBuff[0] = 0;
            mouseBuff[1] = 0;
            mouseBuff[2] = 0;
            mouseBuff[4] = 0;
            mouseBuff[3] = 0-buf[5];
            mouseSendFlag = 1;
        }
    }
    else if((buf[2] & 0x80) != 0)       //˫ָвԒ۬֯ìע0x01
    {
        twoFingerTwheelCount++;
        if(twoFingerTwheelCount >= 3)
        {
            twoFingerTwheelCount = 0;
            twoFingerFlag = 1;
            mouseBuff[0] = 0;
            mouseBuff[1] = 0;
            mouseBuff[2] = 0;
//            if(keyboard_system == SYSTEM_ARD)
//            {
//                mouseBuff[4] = 0;
//                mouseBuff[3] = 0-buf[5];
//            }
//            else
            {
                mouseBuff[3] = 0;
                mouseBuff[4] = buf[5];
            }

            mouseSendFlag = 1;
        }
    }
//////////////////////////////////////////////////////////////////////˫ָ˖ˆּܡȥࠕ˖�?
//////////////////////////////////////////////////////////////////////
    if(twoFingerFlag)
    {
        memset(&buf, 0x0,sizeof(buf));
    }
//////////////////////////////////////////////////////////////////////سֵע̍˳Ҫݼֵ
//////////////////////////////////////////////////////////////////////
    if(mouseSendFlag)
    {
        mouseSendFlag = 0;
        mouse_report[0] = mouseBuff[0];
        mouse_report[1] = mouseBuff[1];
        mouse_report[2] = mouseBuff[2];
        mouse_report[3] = mouseBuff[3];
        mouse_report[4] = mouseBuff[4];
		
		hids_device_send_touch_report(0x10, mouse_report, sizeof(mouse_report));
    }
//////////////////////////////////////////////////////////////////////؅ճ̵СʱìҪȥࠕcontrol
//////////////////////////////////////////////////////////////////////
    if(cleanKeyboardFlag)
    {
        cleanKeyboardFlag = 0;
        memset(key_report, 0x0, sizeof(key_report));
        hids_device_send_input_report(0x10, key_report, sizeof(key_report));
    }
}


void soft_iic_init(void)
{

	xc_gpio_mux_ctl(CST128_SCL,GPIO_Mux0);  		//
	xc_gpio_it_config(CST128_SCL,NOT_INT);
	xc_gpio_fun_sel(CST128_SCL,GPIO_Dx);
    xc_gpio_direction_config(CST128_SCL,GPIO_DIR_OUTPUT);
	//xc_gpio_pull_config(CST128_SCL,GPIO_PULLDOWN);
	xc_gpio_write_pin(CST128_SCL,GPIO_PIN_SET);
	
	xc_gpio_mux_ctl(CST128_SDA,GPIO_Mux0);  		// 
	xc_gpio_it_config(CST128_SDA,NOT_INT);
	xc_gpio_fun_sel(CST128_SDA,GPIO_Dx);
    xc_gpio_direction_config(CST128_SDA,GPIO_DIR_OUTPUT);
	//xc_gpio_pull_config(CST128_SDA,GPIO_PULLDOWN);
	xc_gpio_write_pin(CST128_SDA,GPIO_PIN_SET);

		
	xc_gpio_mux_ctl(CST128_INT, GPIO_Mux0);  		//
    xc_gpio_fun_sel(CST128_INT,GPIO_Dx);			//
    xc_gpio_direction_config(CST128_INT,GPIO_DIR_INPUT); //
    xc_gpio_pull_config(CST128_INT,GPIO_PULLUP);
	xc_gpio_it_config(CST128_INT,FAIL_EDGE_INT);
	
	
	touchPaddelay(DELAY_TIME);
	touchPaddelay(DELAY_TIME);
	touchPaddelay(DELAY_TIME);
	touchPaddelay(DELAY_TIME);
	
}


void soft_iic_off(void)
{
	xc_gpio_mux_ctl(CST128_SCL,GPIO_Mux0);  		//
	xc_gpio_it_config(CST128_SCL,NOT_INT);
	xc_gpio_fun_sel(CST128_SCL,GPIO_Dx);
    xc_gpio_direction_config(CST128_SCL,GPIO_DIR_INPUT);
	xc_gpio_pull_config(CST128_SCL,GPIO_PULLDOWN);
	xc_gpio_direction_config(CST128_SCL,GPIO_DIR_OUTPUT);
	xc_gpio_write_pin(CST128_SCL,GPIO_PIN_RESET);
	
	xc_gpio_mux_ctl(CST128_SDA,GPIO_Mux0);  		// 
	xc_gpio_it_config(CST128_SDA,NOT_INT);
	xc_gpio_fun_sel(CST128_SDA,GPIO_Dx);
    xc_gpio_direction_config(CST128_SDA,GPIO_DIR_INPUT);
	xc_gpio_pull_config(CST128_SDA,GPIO_PULLDOWN);
	xc_gpio_direction_config(CST128_SDA,GPIO_DIR_OUTPUT);
	xc_gpio_write_pin(CST128_SDA,GPIO_PIN_RESET);

		
	xc_gpio_mux_ctl(CST128_INT, GPIO_Mux0);  		//
    xc_gpio_fun_sel(CST128_INT,GPIO_Dx);			//
    xc_gpio_direction_config(CST128_INT,GPIO_DIR_INPUT); //
    xc_gpio_pull_config(CST128_INT,GPIO_PULLDOWN);
	xc_gpio_direction_config(CST128_INT,GPIO_DIR_OUTPUT); //
	xc_gpio_write_pin(CST128_SDA,GPIO_PIN_RESET);
}


void touchPad_PowerOff(void)
{
	if (touchPadOFFFlag)
	{
		touchPadOFFFlag = 0;
		soft_iic_off();
	}

//	gpio_direction_input(CST128_POWER,GPIO_Mode_Input_Up);
//	gpio_direction_output(CST128_POWER);
//	gpio_output_high(CST128_POWER);
	DEBUG("touchPad_PowerOff\n");
	
}


void touchPad_PowerOn(void)
{
	touchPadOFFFlag = 1;
	soft_iic_init();
	DEBUG("touchPad_PowerOn\n");
	
}


#endif //TOUCHPAD_ENABLE


