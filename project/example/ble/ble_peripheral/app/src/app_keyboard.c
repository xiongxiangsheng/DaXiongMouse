#include "app_sys_config.h"
#include "app_user_2_4g.h"
#include "app_task.h"
#include "app_hid.h"
#include "xc_drv_wdt.h"
//#include "ota_m4.h"

extern void wdt_reset_system(void);
extern void all_key_up(void);
extern void hids_device_send_input_report(uint8_t att_idx, uint8_t *data, uint8_t len);
extern void hids_device_send_consumer_report(uint8_t att_idx, uint8_t *data, uint8_t len);

extern volatile uint8_t ChannelSwitchIndex;

extern uint8_t testFlag;
extern uint8_t keyboard_key_flag;
flash_buff_t flash_buff;
uint8_t consumerSendFlag = 0;

uint8_t Break_mod = 0;
uint8_t Modify_key = 0;
uint8_t BEP1_KEY = 0;
uint8_t BEP2_KEY = 0;
uint8_t HID_Key_Send_Buff[8] = {0x00};
uint8_t M_keybuff[6]  = {0x00};
uint8_t Normal_key[6]  = {0x00};

uint32_t key_value = 0;

uint8_t fn_press_flag = 0;




//const uint32_t bitmapkey[]=
//{
//    _KEY_CUSTOM_CTRL_HOME,      		//主页
//    _KEY_CUSTOM_CTRL_BACK,      		//返回
//    _KEY_CUSTOM_CTRL_FORWARD,
//    _KEY_CUSTOM_CTRL_SEARCH,   		    //搜索
//    _KEY_CUSTOM_CTRL_MUSIC,  		    //音乐播放器
//    _KEY_CUSTOM_CTRL_BROWSER	,			//
//    _KEY_CUSTOM_CTRL_EMAIL		,		//邮件
//    _KEY_CUSTOM_IOS16_LOCK_SCREEN, 		//IOS 16.0锁屏

//    _KEY_CUSTOM_CTRL_COMPUTER	,		//我的电脑
//    _KEY_CUSTOM_CTRL_BOOKMARKS	,		//收藏夹
//    _KEY_CUSTOM_CTRL_NEXT_MUSIC,		//下一曲
//    _KEY_CUSTOM_CTRL_START_MUSIC,    	//播放
//    _KEY_CUSTOM_CTRL_PRE_MUSIC,		  //上一曲
//    _KEY_CUSTOM_CTRL_STOP,				//停止播放
//    _KEY_CUSTOM_CTRL_MUTE	,			//静音
//    _KEY_CUSTOM_CTRL_VOL_DOWN,  		//音量-

//    _KEY_CUSTOM_CTRL_VOL_UP,			//音量+
//    _KEY_CUSTOM_CTRL_BRIGHTNESSINC,		//亮度-
//    _KEY_CUSTOM_CTRL_BRIGHTNESSDEC		,//亮度+
//    _KEY_CUSTOM_LOCK_SCREEN,			//power
//    _KEY_CUSTOM_CTRL_IOSKEYBOARD,		//IOS键盘
//    _KEY_CUSTOM_CTRL_SUMSKEYBOARD,		//android键盘


//};



#if XINCHIP_KEY_DEBUG_PIN
uint8_t rpin[8] = {

    GPIO_17,//R0
    GPIO_31,//R1 GPIO_18
    GPIO_16,//R2
    GPIO_25,//R3
    GPIO_14,//R4
    GPIO_15,//R5
    GPIO_32,//R6 GPIO_19
    GPIO_0,//R7
};
uint8_t cpin[18] = {
    GPIO_26,//C0
    GPIO_29,//C1
    GPIO_30,//C2
    GPIO_10,//C3
    GPIO_28,//C4
    GPIO_27,//C5
    GPIO_8,//C6
    GPIO_7,//C7
    GPIO_9,//C8
    GPIO_21,//C9
    GPIO_6,//C10
    GPIO_5,//C11
    GPIO_4,//C12
    GPIO_3,//C13
    GPIO_1,//C14
    GPIO_34,//C15
	  GPIO_20,//C16
	  GPIO_2,//C17
};
#else
uint8_t rpin[8] = {

    GPIO_17,//R0
    GPIO_18,//R1
    GPIO_16,//R2
    GPIO_25,//R3
    GPIO_14,//R4
    GPIO_15,//R5
    GPIO_19,//R6
    GPIO_0,//R7
};
uint8_t cpin[18] = {
    GPIO_26,//C0
    GPIO_29,//C1
    GPIO_30,//C2
    GPIO_10,//C3
    GPIO_28,//C4
    GPIO_27,//C5
    GPIO_8,//C6
    GPIO_7,//C7
    GPIO_9,//C8
    GPIO_21,//C9
    GPIO_6,//C10
    GPIO_5,//C11
    GPIO_4,//C12
    GPIO_3,//C13
    GPIO_1,//C14
    GPIO_34,//C15
	  GPIO_20,//C16
	  GPIO_2,//C17
};
#endif
uint8_t keymap[] =
{
//C0
    0,							//R0
    0,							//R1
    0,						//R2
    0,			//R3
    _KEY_RC,						//R4
    0,			//R5
    _KEY_LC,						//R6
    _KEY_F5,							//R7

    /*C1*/
    _KEY_Q,				//R0
    _KEY_TAB,			//R1
    _KEY_A,				//R2
    _KEY_ESC,			//R3
    _KEY_Z,				//R4
    0,						//R5
    _KEY_GRAVE,		//R6
    _KEY_1,				//R7

    /*C2*/
    _KEY_W,				//R0
    _KEY_CAPSLOCK,//R1
    _KEY_S,				//R2
    0,						//R3
    _KEY_X,				//R4
    0,						//R5
    _KEY_F1,			//R6
    _KEY_2,			  //R7

    /*C3*/
    _KEY_E,				//R0
    _KEY_F3,			//R1
    _KEY_D,				//R2
    _KEY_F4,			//R3
    _KEY_C,				//R4
    0,						//R5
    _KEY_F2,			//F6
    _KEY_3,				//R7

    /*C4*/
    _KEY_R,				//R0
    _KEY_T,				//R1
    _KEY_F,				//R2
    _KEY_G,				//R3
    _KEY_V,				//R4
    _KEY_B,				//R5
    _KEY_5,				//R6
    _KEY_4,				//R7

    /*C5*/
    _KEY_U,				//R0
    _KEY_Y,				//R1
    _KEY_J,				//R2
    _KEY_H,				//R3
    _KEY_M,				//R4
    _KEY_N,				//R5
    _KEY_6,				//R6
    _KEY_7,				//R7

    /*C6*/
    _KEY_I,					//R0
    0,//R1
    _KEY_K,					//R2
    _KEY_F6,				//R3
    _KEY_COMMA,			//R4
    0,							//R5
    _KEY_EQUAL,			//R6
    _KEY_8,					//R7

    /*C7*/
    _KEY_O,							//R0
    _KEY_F7,							//R1
    _KEY_L,						//R2
    0,				//R3
    _KEY_DOT,							//R4
    0,				//R5
    _KEY_F8,							//R6
    _KEY_9,				//R7

    /*C8*/
    _KEY_P,					//R0
    _KEY_LEFTBRACE,	//R1
    0,	//R2
    0,//R3
    0,							//R4
    _KEY_SLASH,			//R5
    _KEY_MINUS,			//R6
    _KEY_0,					//R7

    /*C9*/
    0,							//R0
    0,	//R1
    0xDF,	//R2
    _KEY_LA,							//R3
    0,			//R4
    _KEY_RA,							//R5
    0,				//R6
    0,				//R7

    /*C10*/
    0,							//R0
    _KEY_BACKSPACE,				//R1
    _KEY_BACKSLASH,				//R2
    _KEY_F11,							//R3
    _KEY_ENTER,							//R4
    _KEY_F12,							//R5
    _KEY_F9,						//R6
    _KEY_F10,							//R7

    /*C11*/
    _KEY_KP7,							//R0
    _KEY_KP4,							//R1
    _KEY_KP1,				//R2
    _KEY_SPACE,			//R3
    _KEY_NUMLOCK,				//R4
    _KEY_DOWN,			//R5
    _KEY_DELETE,		//R6
    0,							//R7

    /*C12*/
    _KEY_KP8,							//R0
    _KEY_KP5,							//R1
    _KEY_KP2,							//R2
    _KEY_KP0,							//R3
    _KEY_KPSLASH,							//R4
    _KEY_RIGHT,			//R5
    0,							//R6
    0,					//R7

    /*C13*/
    _KEY_KP9,							//R0
    _KEY_KP6,							//R1
    _KEY_KP3,							//R2
    _KEY_KPDOT,				//R3
    _KEY_KPASTERISK,							//R4
    _KEY_KPMINUS,			//R5
    0,							//R6
    0,							//R7

    /*C14*/
    _KEY_KPPLUS,					//R0
    0,				//R1
    _KEY_KPENTER,					//R2
    _KEY_UP,							//R3
    0,				//R4
    _KEY_LEFT,			//R5
    0,				//R6
    0,					//R7

    /*C15*/
    0,							//R0
    _KEY_LS,				//R1
    _KEY_RS,							//R2
    0,							//R3
    0,							//R4
    0,							//R5
    0,							//R6
    0,							//R7
		
		/*C16*/
    0,							//R0
    _KEY_LM,				//R1
    0,							//R2
    0,							//R3
    0,							//R4
    0,							//R5
    0,							//R6
    0,							//R7
		
		/*C17*/
    0,							//R0
    0,				//R1
    0,							//R2
    0,							//R3
    0,							//R4
    0,							//R5
    0,							//R6
    0,							//R7
};



matrix_t matrix = {
    .row_qty = sizeof(rpin),//8,
    .col_qty = sizeof(cpin),//18,
    .row_table = rpin,
    .col_table = cpin,
    .map = keymap
};
uint8_t UDFTable_StdandStd[4] =
{
    0x4D,   //[0x0]
    0x4A,   //[0x1]
    0x4e,   //[0x2]
    0x4b,   //[0x3]
};
#define CPR_AOCLKEN_GRCTL              ((volatile unsigned *)(0x40002400 + 0x7C))
void gpio_deep_sleep_direction_output_cancel(void)
{
    __write_hw_reg32(CPR_CTLAPBCLKEN_GRCTL, 0x20002);
    __write_hw_reg32(CPR_AOCLKEN_GRCTL, 0x20002); //rtc工作时钟使能
    __write_hw_reg32(PWKEYIO_OUT_ENABLE,0);
    __write_hw_reg32(PWKEY_EDGE, 0);
    __write_hw_reg32(PWKEY_EN, 0);
    __write_hw_reg32(PWRKEY_CTRL2, 0);
    __write_hw_reg32(PWRKEY_OUT2,0);
    __write_hw_reg32(CPR_CTLAPBCLKEN_GRCTL, 0x20000);
    __write_hw_reg32(CPR_AOCLKEN_GRCTL, 0x20000); //rtc工作时钟关闭
}

void gpio_deep_sleep_direction_output(uint8_t num, uint8_t pull_up_type)
{
    uint32_t reg_vl = 0;

    __write_hw_reg32(CPR_CTLAPBCLKEN_GRCTL, 0x20002);
    __write_hw_reg32(CPR_AOCLKEN_GRCTL, 0x20002); //rtc工作时钟使能

    if(num < 32)
    {
        __read_hw_reg32(PWKEYIO_OUT_ENABLE,reg_vl);
        reg_vl = reg_vl | (1 << num);
        __write_hw_reg32(PWKEYIO_OUT_ENABLE,reg_vl | (1 << num));


        __read_hw_reg32(PWKEYIO_OUT_VALUE,reg_vl);
        if(0 == pull_up_type)
            reg_vl = reg_vl | (1 << num);   //high
        else
            reg_vl = reg_vl & (~(1 << num));    //low

        __write_hw_reg32(PWKEYIO_OUT_VALUE,reg_vl);
    }
    else
    {
        __read_hw_reg32(PWRKEY_OUT2,reg_vl);
        reg_vl = reg_vl | (1 << (num-32+8));  //config enable
        if(0 == pull_up_type)
            reg_vl = reg_vl | (1 << (num-32));   //high
        else
            reg_vl = reg_vl & (~(1 << (num-32)));    //low

        __write_hw_reg32(PWRKEY_OUT2,reg_vl);
    }
}

inline void init_keyboard(matrix_t* matrix)
{
    for(uint8_t i = 0; i < sizeof(rpin); i++)
    {
        if(rpin[i] > 31)
        {
            xc_gpio_mux_ctl(rpin[i],GPIO_Mux0);
        }
        else 
				{
            if((rpin[i]==12)||(rpin[i]==13))
            {
                xc_gpio_mux_ctl(rpin[i],GPIO_Mux1);
            }
            else
                xc_gpio_mux_ctl(rpin[i],GPIO_Mux0);
        }
        xc_gpio_fun_sel(rpin[i],GPIO_Dx);                    
    }
    for(uint8_t i = 0; i < sizeof(cpin); i++)
    {
        if(cpin[i] > 31)
        {
            xc_gpio_mux_ctl(cpin[i],GPIO_Mux0);
        }
        else 
				{
            if((cpin[i]==12)||(cpin[i]==13))
            {
                xc_gpio_mux_ctl(cpin[i],GPIO_Mux1);
            }
            else
                xc_gpio_mux_ctl(cpin[i],GPIO_Mux0);
        }
        xc_gpio_fun_sel(cpin[i],GPIO_Dx);
    }
}

static void handle_super_key(matrix_t* matrix)
{
    uint8_t i;

    for(i = 0; i < 8; ++i)
    {
        if(get_key(Buff_data, 0xE0 + i))
        {
            key_up(Buff_data, 0xE0 + i);
            matrix->send[0] |= 1 << i;
        }
    }
}


void build_keycode(matrix_t* matrix)
{
    uint8_t t_buff[sizeof(keymap)] = {0x00};
    uint8_t i, q = 0x00, index = 2;

    handle_super_key(matrix);
    q = get_key_down_list(Buff_data, t_buff, sizeof(t_buff));
    for(i = 0; i < q && index < 8; ++i)
    {
        matrix->send[index++] = t_buff[i];
    }
    key_clear(Buff_data);
}

/////////////////////////////////////////////////////////////////////////////////////////////

uint8_t holdConsumerFlag = 0;
uint8_t holdConsumerTimeCount = 0;
uint8_t holdWinTimeCount = 0;
uint8_t holdWinFlag = 0;
uint8_t holdCtrFlag = 0;
uint8_t holdAltFlag = 0;

uint32_t keyValueBuff = 0;

uint8_t keyReportSendFlag = 0;
uint8_t keyReportHaveSentFlag = 0;
uint8_t keyConsumerSendFlag = 0;
uint8_t keyConsumerHaveSentFlag = 0;
uint8_t languagePressFlag = 0;
volatile uint8_t ChannelSwitchIndex = 0;
void SwitchLanguageHoldWinTimeOut(void)
{
#if(DEBUG_ON == 1)
    printf("time out!!!\r\n");
#endif
    uint8_t report_array[8] = {0};
    holdWinFlag = 0;
    holdCtrFlag = 0;
    holdAltFlag = 0;
    //report_array[0] = 0;
    //report_array[2] = 0;
    hids_device_send_input_report(KEYBOARD_INPUT_REPORT_VAL, report_array, sizeof(report_array));
}

#define IOS_HOLD_TIME 30
void ConsumerTimeOut(void)
{
    uint8_t report_array[2] = {0};
    holdConsumerFlag = 0;
    report_array[0] = 0;
    report_array[1] = 0;
    hids_device_send_consumer_report(KEYBOARD_INPUT_REPORT_VAL, report_array, sizeof(report_array));
}

////////////////////////////////////////////////////////////LanguageSwitchKey(&key_send_buff[0], &key_send_buff[Circle], &haveNoneConsumerKeyCount);
////////////////////////////////////////////////////////////
void LanguageSwitchKey(uint8_t *data1, uint8_t *data2, uint8_t *data3)
{
    holdWinTimeCount = 0;
    uint8_t key_report[8] = {0};
    if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS )
    {
//		printf("hold win begin\n");
        holdWinFlag = 1;
        key_report[0] = _KEY_LM_BIT;							///先发WIN键，这样子在抬起时不会发WIN键
        //key_report[2] = 0;
        //sendchar('O');
        hids_device_send_input_report(KEYBOARD_INPUT_REPORT_VAL, key_report, sizeof(key_report));
        *data1 = _KEY_LM_BIT;							///先发WIN键，这样子在抬起时不会发WIN键
    }
    else
    {
        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_IOS||flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_MAC)
        {
            holdCtrFlag = 1;
            *data1 |= _KEY_LC_BIT;
        }
        else if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_ANDROID)
        {
            *data1 |= _KEY_LS_BIT;
        }
    }
    *data2 = _KEY_SPACE;
    *data3 = *data3+1;
}
////////////////////////////////////////////////////////////SelectAll(&key_report[0], &key_report[Circle], &haveNoneConsumerKeyCount);
////////////////////////////////////////////////////////////
void SelectAll(uint8_t	*data1, uint8_t *data2, uint8_t *data3)
{
    if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_IOS ||flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_MAC)
    {
        *data1 |= _KEY_LM_BIT;
    }
    else
    {
        *data1 |= _KEY_LC_BIT;
    }
    *data2 = _KEY_A;
    *data3 = *data3+1;
}
////////////////////////////////////////////////////////////CopyKey(&key_report[0], &key_report[Circle], &haveNoneConsumerKeyCount);
////////////////////////////////////////////////////////////
void CopyKey(uint8_t *data1, uint8_t *data2, uint8_t *data3)
{
    if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_IOS ||flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_MAC)
    {
        *data1 |= _KEY_LM_BIT;
    }
    else
    {
        *data1 |= _KEY_LC_BIT;
    }
    *data2 = _KEY_C;
    *data3 = *data3+1;
}
////////////////////////////////////////////////////////////PasteKey(&key_report[0], &key_report[Circle], &haveNoneConsumerKeyCount);
////////////////////////////////////////////////////////////
void PasteKey(uint8_t *data1, uint8_t *data2, uint8_t *data3)
{
    if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_IOS||flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_MAC )
    {
        *data1 |= _KEY_LM_BIT;
    }
    else
    {
        *data1 |= _KEY_LC_BIT;
    }
    *data2 = _KEY_V;
    *data3 = *data3+1;
}
////////////////////////////////////////////////////////////CutKey(&key_report[0], &key_report[Circle], &haveNoneConsumerKeyCount);
////////////////////////////////////////////////////////////
void CutKey(uint8_t *data1, uint8_t *data2, uint8_t *data3)
{
    if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_IOS ||flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_MAC)
    {
        *data1 |= _KEY_LM_BIT;
    }
    else
    {
        *data1 |= _KEY_LC_BIT;
    }
    *data2 = _KEY_X;
    *data3 = *data3+1;
}
void Systeam_Switcher(uint8_t sys)//系统切换
{
    if(g_conn_stat)
    {
        //fmc_flash_later_sector_erase(FLASH_RAMDOM_MAC);//移植暂时屏蔽的
        Flash_Update_State = FLASH_WRITE;
        flash_buff.systemBuff[flash_buff.channelBuff] = sys;
        LED_display_flag = 1;
#if MULTI_CHANNEL
        Channel_Switcher_led();
#else

#endif

    }
}
void Channel_Switcher(uint8_t Channel)//通道切换
{
    extern uint8_t bd_mac_addr[6];
    LED_display_flag = 1;
    for(uint8_t i = 0; i<6; i++)
    {
        bd_mac_addr[i] = flash_buff.bleAddressBuff[Channel][i];
    }
    ble_flash_later_page_erase(FLASH_RAMDOM_MAC);////移植暂时屏蔽的
    Flash_Update_State = FLASH_WRITE;
//    my_gap_advertisements(bd_mac_addr);

#if MULTI_CHANNEL

#ifdef 	PAIR_LED
    LedDispalyClose(PAIR_LED);
#endif
#ifdef 	PAIR_LED1
    LedDispalyClose(PAIR_LED1);
#endif
#ifdef 	PAIR_LED2
    LedDispalyClose(PAIR_LED2);
#endif

    Channel_Switcher_led();
#else

#endif
}




/*modkey键处理*/
void stdRptProcEvtModKey(uint8_t upDownFlag, uint8_t translationCode)
{
    if(upDownFlag) //down
    {
        if(!(Modify_key & translationCode))
        {
            Modify_key |= translationCode ;
            BEP1_KEY = 1;
        }
    }
    else
    {
        if(Modify_key & translationCode)
        {
            Modify_key &= ~translationCode;
            BEP1_KEY = 1;
        }
    }

}
/*modkey键处理*/
void HandleModifykey(uint8_t modkey)
{
    if(modkey & 0x01)
    {
        stdRptProcEvtModKey(1, 0x01);
    }
    else if(Break_mod & 0x01)
    {
        stdRptProcEvtModKey(0, 0x01);
    }

    if(modkey & 0x02)
    {
        stdRptProcEvtModKey(1, 0x02);
    }
    else if(Break_mod & 0x02)
    {
        stdRptProcEvtModKey(0, 0x02);
    }

    if(modkey & 0x04)
    {
        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_IOS||flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_MAC)
            stdRptProcEvtModKey(1, 0x08);
        else
            stdRptProcEvtModKey(1, 0x04);
    }
    else if(Break_mod & 0x04)
    {
        stdRptProcEvtModKey(0, 0x0c);
    }

    if(modkey & 0x08)
    {
        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_IOS||flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_MAC)
            stdRptProcEvtModKey(1, 0x04);
        else
            stdRptProcEvtModKey(1, 0x08);
    }
    else if(Break_mod & 0x08)
    {
        stdRptProcEvtModKey(0, 0x0c);
    }

    if(modkey & 0x10)
    {
        stdRptProcEvtModKey(1, 0x10);
    }
    else if(Break_mod & 0x10)
    {
        stdRptProcEvtModKey(0, 0x10);
    }

    if(modkey & 0x20)
    {
        stdRptProcEvtModKey(1, 0x20);
    }
    else if(Break_mod & 0x20)
    {
        stdRptProcEvtModKey(0, 0x20);
    }

    if(modkey & 0x40)
    {
        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_IOS||flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_MAC)
            stdRptProcEvtModKey(1, 0x80);
        else
            stdRptProcEvtModKey(1, 0x40);
    }
    else if(Break_mod & 0x40)
    {
        stdRptProcEvtModKey(0, 0xC0);
    }

    if(modkey & 0x80)
    {
        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_IOS||flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_MAC)
            stdRptProcEvtModKey(1, 0x40);
        else
            stdRptProcEvtModKey(1, 0x80);
    }
    else if(Break_mod & 0x80)
    {
        stdRptProcEvtModKey(0, 0xC0);
    }
    BEP1_KEY = 1;
    Break_mod = modkey;
}
/*检测按键是否被按下*/
static uint8_t Check_key(uint8_t x, uint8_t *p, uint8_t len)
{
    uint8_t i;

    if(x == 0)
    {
        return KEYEVM;
    }

    for (i = 0 ; i < len ; i++)
    {
        if(p[i] != 0)
        {
            if (p[i] == x )
            {
                return KEYFINDED;
            }
        }
    }
    return KEYNOTFIND;
}
/*标准键处理*/
void stdRptProcEvtKey(uint8_t upDownFlag, uint8_t translationCode)
{
    uint8_t a, b;
    if(translationCode == _FN_KEY)
    {
        return;
    }
    if(upDownFlag)                                 //Make
    {
        for(a = 0; a < KS_BUFF_POLL_LEN; a++)
        {
            if(Normal_key[a] == 0)
            {
                Normal_key[a] = translationCode;   //Insert make code to EP1 buffer
                BEP1_KEY = 1;
                return;
            }

            if(Normal_key[a] == translationCode)
            {
                return;
            }
        }
    }
    else                                //Break
    {
        for(a = 0; a < KS_BUFF_POLL_LEN; a++)
        {
            if(Normal_key[a] == translationCode)
            {
                if(a < KS_BUFF_POLL_LEN - 1)
                {
                    for(b = a; b < (KS_BUFF_POLL_LEN - 1); b++)
                    {
                        Normal_key[b] = Normal_key[b + 1];
                    }
                }
                Normal_key[KS_BUFF_POLL_LEN - 1] = 0; //Release the last Key code
                BEP1_KEY = 1;
                return;
            }
        }
    }
}
/*多媒体键处理*/
void bitRptProcEvtKey(uint8_t upDownFlag, uint32_t translationCode)
{
    //uint8_t q = 0;
    uint32_t keycode;
    keycode = translationCode;

    if(upDownFlag)
    {
        if(key_value != keycode)
        {
            key_value = keycode;
            BEP2_KEY = 1;
        }
    }
    else
    {
        if(key_value == keycode)
        {
            key_value = 0;
            BEP2_KEY = 1;
        }
    }

}
/*按键发送处理*/
void Proc_Key_Data(void)
{
    extern char g_conn_stat;
    memset(HID_Key_Send_Buff,0,sizeof(HID_Key_Send_Buff));
    if(BEP1_KEY || BEP2_KEY )
    {
        if(!g_conn_stat)
        {
            return;
        }
    }
    if(BEP1_KEY)
    {
        BEP1_KEY = 0;
        HID_Key_Send_Buff[0] = Modify_key;
        HID_Key_Send_Buff[1] = 0;
        memcpy(&HID_Key_Send_Buff[2], Normal_key, KS_BUFF_POLL_LEN);
        hids_device_send_input_report(KEYBOARD_INPUT_REPORT_VAL, HID_Key_Send_Buff, sizeof(HID_Key_Send_Buff));
    }
    else if(BEP2_KEY)
    {
        BEP2_KEY = 0;
        HID_Key_Send_Buff[0] = key_value & 0xffff;
        HID_Key_Send_Buff[1] = (key_value >> 8) & 0xffff;
        HID_Key_Send_Buff[2] = (key_value >> 16) & 0xffff;
        HID_Key_Send_Buff[3] = (key_value >> 24) & 0xffff;
        hids_device_send_consumer_report(KEYBOARD_INPUT_REPORT_VAL, (uint8_t*)&HID_Key_Send_Buff[0], 4);
    }
}
/*同时抬起或按下标准键和控制键*/
void rele_combykey(uint8_t * stdkey, uint8_t modkey, uint8_t keycode, uint8_t mkey)
{
    stdRptProcEvtModKey(0, RELES_MOD(mkey, modkey));
    if(Check_key(keycode, stdkey, KS_BUFF_POLL_LEN) == KEYNOTFIND)
    {
        stdRptProcEvtKey(0, keycode);
    }
}
/*按键处理*/
void KeyHandle(uint8_t BKEY_MB, uint8_t * stdkey, uint8_t keycode, uint8_t modkey)
{
    if(keycode == _FN_KEY)
    {
        if(BKEY_MB)
        {
            fn_press_flag = 1;
        }
        else
        {
            fn_press_flag = 0 ;
        }
    }
    if(Break_mod != modkey) //modifier key
    {
        HandleModifykey(modkey);
    }
    if(keycode == 0)
    {
        return ;
    }

    if(BKEY_MB)//DOWN 按键按下
    {
        if((keycode >= 0x04) && (keycode <= 0xa4))    //标准键
        {
            if((keycode >= 0x4F) && (keycode <= 0x52)) // up down left right
            {
                if(fn_press_flag)
                {
                    if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_IOS||flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_MAC)
                    {
                        stdRptProcEvtModKey(BKEY_MB, 0x08);
                        stdRptProcEvtKey(BKEY_MB, keycode);
                        Proc_Key_Data();
                    }
                    else
                    {
                        stdRptProcEvtKey(BKEY_MB, UDFTable_StdandStd[keycode-0x4F]);//UDFTable_StdandStd[]
                        Proc_Key_Data();
                    }
                    return;
                }
            }
            if(fn_press_flag)
            {
                /*多通道*/
#if MULTI_CHANNEL
                if(keycode == _KEY_A)
                {
                    if(flash_buff.channelBuff != 0)
                    {
                        flash_buff.channelBuff = 0;
                        Channel_Switcher(flash_buff.channelBuff);
                        return;
                    }

                }
                else if(keycode == _KEY_S)
                {
                    if(flash_buff.channelBuff != 1)
                    {
                        flash_buff.channelBuff = 1;
                        Channel_Switcher(flash_buff.channelBuff);
                        return;
                    }
                }
                else if(keycode == _KEY_D)
                {
                    if(flash_buff.channelBuff != 2)
                    {
                        flash_buff.channelBuff = 2;
                        Channel_Switcher(flash_buff.channelBuff);
                        return;
                    }
                }
#endif
                switch (keycode)
                {
                case 0x35:
                    if(modkey & 0x02)
                    {
                        stdRptProcEvtModKey(0, 0x02);
                        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS)
                        {
                            bitRptProcEvtKey(BKEY_MB, _KEY_CUSTOM_CTRL_HOME);
                            Proc_Key_Data();
                        }
                        else
                        {
                            stdRptProcEvtKey(BKEY_MB, _KEY_ESC);
                        }
                    }
                    else
                    {
                        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS)
                        {
                            stdRptProcEvtKey(BKEY_MB, _KEY_ESC);
                        }
                        else
                        {
                            if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_ANDROID)
                            {
                                bitRptProcEvtKey(BKEY_MB, _KEY_CUSTOM_CTRL_HOME);
                                Proc_Key_Data();
                            }
                            else
                            {
                                stdRptProcEvtModKey(BKEY_MB, 0x08);
                                stdRptProcEvtKey(BKEY_MB, _KEY_H);
                            }
                        }
                    }

                    break;
                case _KEY_1:
                    if(modkey & 0x02)
                    {
                        stdRptProcEvtModKey(0, 0x02);
                        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS)
                        {
                            bitRptProcEvtKey(BKEY_MB, _KEY_CUSTOM_CTRL_SEARCH);
                            Proc_Key_Data();
                        }
                        else
                        {
                            stdRptProcEvtKey(BKEY_MB, _KEY_F1);
                        }
                    }
                    else
                    {
                        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS)
                        {
                            stdRptProcEvtKey(BKEY_MB, _KEY_F1);
                        }
                        else
                        {
                            bitRptProcEvtKey(BKEY_MB, _KEY_CUSTOM_CTRL_SEARCH);
                            Proc_Key_Data();
                        }
                    }

                    break;
                case _KEY_2:
                    if(modkey & 0x02)
                    {
                        stdRptProcEvtModKey(0, 0x02);
                        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS)
                        {
                            stdRptProcEvtModKey(BKEY_MB, 0x01);
                            stdRptProcEvtKey(BKEY_MB, _KEY_A);
                        }
                        else
                        {
                            stdRptProcEvtKey(BKEY_MB, _KEY_F2);
                        }
                    }
                    else
                    {
                        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS)
                        {
                            stdRptProcEvtKey(BKEY_MB, _KEY_F2);
                        }
                        else
                        {
                            if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_ANDROID)
                            {
                                stdRptProcEvtModKey(BKEY_MB, 0x01);
                            }
                            else
                            {
                                stdRptProcEvtModKey(BKEY_MB, 0x08);
                            }
                            stdRptProcEvtKey(BKEY_MB, _KEY_A);
                        }
                    }
                    Proc_Key_Data();
                    break;
                case _KEY_3:
                    if(modkey & 0x02)
                    {
                        stdRptProcEvtModKey(0, 0x02);
                        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS)
                        {
                            stdRptProcEvtModKey(1, 0x01);
                            Proc_Key_Data();
                            stdRptProcEvtKey(BKEY_MB, _KEY_C);
                        }
                        else
                        {
                            stdRptProcEvtKey(BKEY_MB, _KEY_F3);
                        }
                    }
                    else
                    {
                        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS)
                        {
                            stdRptProcEvtKey(BKEY_MB, _KEY_F3);
                        }
                        else
                        {
                            if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_ANDROID)
                            {
                                stdRptProcEvtModKey(1, 0x01);
                            }
                            else
                            {
                                stdRptProcEvtModKey(1, 0x08);
                            }
                            Proc_Key_Data();
                            stdRptProcEvtKey(BKEY_MB, _KEY_C);
                        }
                    }
                    break;
                case _KEY_4:
                    if(modkey & 0x02)
                    {
                        stdRptProcEvtModKey(0, 0x02);
                        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS)
                        {
                            stdRptProcEvtModKey(1, 0x01);
                            Proc_Key_Data();
                            stdRptProcEvtKey(BKEY_MB, _KEY_V);
                        }
                        else
                        {
                            stdRptProcEvtKey(BKEY_MB, _KEY_F4);
                        }
                    }
                    else
                    {
                        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS)
                        {
                            stdRptProcEvtKey(BKEY_MB, _KEY_F4);
                        }
                        else
                        {
                            if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_ANDROID)
                            {
                                stdRptProcEvtModKey(1, 0x01);
                            }
                            else
                            {
                                stdRptProcEvtModKey(1, 0x08);
                            }
                            Proc_Key_Data();
                            stdRptProcEvtKey(BKEY_MB, _KEY_V);
                        }
                    }
                    break;
                case _KEY_5:
                    if(modkey & 0x02)
                    {
                        stdRptProcEvtModKey(0, 0x02);
                        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS)
                        {
                            stdRptProcEvtModKey(1, 0x01);
                            Proc_Key_Data();
                            stdRptProcEvtKey(BKEY_MB, _KEY_X);
                        }
                        else
                        {
                            stdRptProcEvtKey(BKEY_MB, _KEY_F5);
                        }
                    }
                    else
                    {
                        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS)
                        {
                            stdRptProcEvtKey(BKEY_MB, _KEY_F5);
                        }
                        else
                        {
                            if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_ANDROID)
                            {
                                stdRptProcEvtModKey(1, 0x01);
                            }
                            else
                            {
                                stdRptProcEvtModKey(1, 0x08);
                            }
                            Proc_Key_Data();
                            stdRptProcEvtKey(BKEY_MB, _KEY_X);
                        }
                    }
                    break;
                case _KEY_6:
                    if(modkey & 0x02)
                    {
                        stdRptProcEvtModKey(0, 0x02);
                        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS)
                        {
                            bitRptProcEvtKey(BKEY_MB, _KEY_CUSTOM_CTRL_PRE_MUSIC);
                            Proc_Key_Data();
                        }
                        else
                        {
                            stdRptProcEvtKey(BKEY_MB, _KEY_F6);
                        }
                    }
                    else
                    {
                        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS)
                        {
                            stdRptProcEvtKey(BKEY_MB, _KEY_F6);
                        }
                        else
                        {
                            bitRptProcEvtKey(BKEY_MB, _KEY_CUSTOM_CTRL_PRE_MUSIC);
                            Proc_Key_Data();
                        }
                    }
                    break;
                case _KEY_7:
                    if(modkey & 0x02)
                    {
                        stdRptProcEvtModKey(0, 0x02);
                        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS)
                        {
                            bitRptProcEvtKey(BKEY_MB, _KEY_CUSTOM_CTRL_START_MUSIC);
                            Proc_Key_Data();
                        }
                        else
                        {
                            stdRptProcEvtKey(BKEY_MB, _KEY_F7);
                        }
                    }
                    else
                    {
                        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS)
                        {
                            stdRptProcEvtKey(BKEY_MB, _KEY_F7);
                        }
                        else
                        {
                            bitRptProcEvtKey(BKEY_MB, _KEY_CUSTOM_CTRL_START_MUSIC);
                            Proc_Key_Data();
                        }
                    }
                    break;
                case _KEY_8:
                    if(modkey & 0x02)
                    {
                        stdRptProcEvtModKey(0, 0x02);
                        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS)
                        {
                            bitRptProcEvtKey(BKEY_MB, _KEY_CUSTOM_CTRL_NEXT_MUSIC);
                            Proc_Key_Data();
                        }
                        else
                        {
                            stdRptProcEvtKey(BKEY_MB, _KEY_F8);
                        }
                    }
                    else
                    {
                        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS)
                        {
                            stdRptProcEvtKey(BKEY_MB, _KEY_F8);
                        }
                        else
                        {
                            bitRptProcEvtKey(BKEY_MB, _KEY_CUSTOM_CTRL_NEXT_MUSIC);
                            Proc_Key_Data();
                        }
                    }
                    break;
                case _KEY_9:
                    if(modkey & 0x02)
                    {
                        stdRptProcEvtModKey(0, 0x02);
                        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS)
                        {
                            bitRptProcEvtKey(BKEY_MB, _KEY_CUSTOM_CTRL_MUTE);
                            Proc_Key_Data();
                        }
                        else
                        {
                            stdRptProcEvtKey(BKEY_MB, _KEY_F9);
                        }
                    }
                    else
                    {
                        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS)
                        {
                            stdRptProcEvtKey(BKEY_MB, _KEY_F9);
                        }
                        else
                        {
                            bitRptProcEvtKey(BKEY_MB, _KEY_CUSTOM_CTRL_MUTE);
                            Proc_Key_Data();
                        }
                    }
                    break;
                case _KEY_0:
                    if(modkey & 0x02)
                    {
                        stdRptProcEvtModKey(0, 0x02);
                        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS)
                        {
                            bitRptProcEvtKey(BKEY_MB, _KEY_CUSTOM_CTRL_VOL_DOWN);
                            Proc_Key_Data();
                        }
                        else
                        {
                            stdRptProcEvtKey(BKEY_MB, _KEY_F10);
                        }
                    }
                    else
                    {
                        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS)
                        {
                            stdRptProcEvtKey(BKEY_MB, _KEY_F10);
                        }
                        else
                        {
                            bitRptProcEvtKey(BKEY_MB, _KEY_CUSTOM_CTRL_VOL_DOWN);
                            Proc_Key_Data();
                        }
                    }
                    break;
                case 0x2d:
                    if(modkey & 0x02)
                    {
                        stdRptProcEvtModKey(0, 0x02);
                        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS)
                        {
                            bitRptProcEvtKey(BKEY_MB, _KEY_CUSTOM_CTRL_VOL_UP);
                            Proc_Key_Data();
                        }
                        else
                        {
                            stdRptProcEvtKey(BKEY_MB, _KEY_F11);
                        }
                    }
                    else
                    {
                        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS)
                        {
                            stdRptProcEvtKey(BKEY_MB, _KEY_F11);
                        }
                        else
                        {
                            bitRptProcEvtKey(BKEY_MB, _KEY_CUSTOM_CTRL_VOL_UP);
                            Proc_Key_Data();
                        }
                    }
                    Proc_Key_Data();
                    break;
                case 0x2e:
                    if(modkey & 0x02)
                    {
                        stdRptProcEvtModKey(0, 0x02);
                        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS)
                        {
                            stdRptProcEvtModKey(1, 0x08);
                            Proc_Key_Data();
                            stdRptProcEvtKey(BKEY_MB, _KEY_L);
                        }
                        else
                        {
                            stdRptProcEvtKey(BKEY_MB, _KEY_F12);
                        }
                    }
                    else
                    {
                        if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS)
                        {
                            stdRptProcEvtKey(BKEY_MB, _KEY_F12);
                        }
                        else
                        {
                            if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_ANDROID)
                            {
                                bitRptProcEvtKey(BKEY_MB, _KEY_CUSTOM_LOCK_SCREEN);
                            }
                            else
                            {
                                bitRptProcEvtKey(BKEY_MB, _KEY_CUSTOM_IOS16_LOCK_SCREEN);

                            }
                            Proc_Key_Data();
                        }
                    }
                    break;
                case _KEY_BACKSPACE:
                    stdRptProcEvtKey(BKEY_MB, _KEY_DELETE);
                    break;
                default:
                    stdRptProcEvtKey(BKEY_MB, keycode);
                    break;
                }
            }
            else
            {
                stdRptProcEvtKey(BKEY_MB, keycode);
                return ;
            }
        }
    }
    else//弹起
    {
        if((keycode >= 0x04) && (keycode <= 0xa4))
        {
            if((keycode >= 0x4F) && (keycode <= 0x52)) // up down left right
            {
                stdRptProcEvtModKey(BKEY_MB, 0x08);
                Proc_Key_Data();
                stdRptProcEvtKey(BKEY_MB, keycode);
                stdRptProcEvtKey(BKEY_MB, UDFTable_StdandStd[keycode - 0x4F]);

            }
            switch(keycode)
            {
            case 0x35:
                bitRptProcEvtKey(BKEY_MB, _KEY_CUSTOM_CTRL_HOME);
                stdRptProcEvtKey(BKEY_MB, _KEY_ESC);
                rele_combykey(stdkey, modkey, _KEY_H, 0x08);
                break;
            case _KEY_1:
                bitRptProcEvtKey(BKEY_MB, _KEY_CUSTOM_CTRL_SEARCH);
                stdRptProcEvtKey(BKEY_MB, _KEY_F1);

                break;
            case _KEY_2:
                rele_combykey(stdkey, modkey, _KEY_A, 0x09);
                stdRptProcEvtKey(BKEY_MB, _KEY_F2);
                break;
            case _KEY_3:
                rele_combykey(stdkey, modkey, _KEY_C, 0x09);
                stdRptProcEvtKey(BKEY_MB, _KEY_F3);
                break;
            case _KEY_4:
                rele_combykey(stdkey, modkey, _KEY_V, 0x09);
                stdRptProcEvtKey(BKEY_MB, _KEY_F4);
                break;
            case _KEY_5:
                rele_combykey(stdkey, modkey, _KEY_X, 0x09);
                stdRptProcEvtKey(BKEY_MB, _KEY_F5);
                break;
            case _KEY_6:
                bitRptProcEvtKey(BKEY_MB, _KEY_CUSTOM_CTRL_PRE_MUSIC);
                stdRptProcEvtKey(BKEY_MB, _KEY_F6);
                break;
            case _KEY_7:
                bitRptProcEvtKey(BKEY_MB,_KEY_CUSTOM_CTRL_START_MUSIC);
                stdRptProcEvtKey(BKEY_MB, _KEY_F7);
                break;
            case _KEY_8:
                bitRptProcEvtKey(BKEY_MB, _KEY_CUSTOM_CTRL_NEXT_MUSIC);
                stdRptProcEvtKey(BKEY_MB, _KEY_F8);
                break;
            case _KEY_9:
                bitRptProcEvtKey(BKEY_MB, _KEY_CUSTOM_CTRL_MUTE);
                stdRptProcEvtKey(BKEY_MB, _KEY_F9);
                break;
            case _KEY_0:
                bitRptProcEvtKey(BKEY_MB, _KEY_CUSTOM_CTRL_VOL_DOWN);
                stdRptProcEvtKey(BKEY_MB, _KEY_F10);
                break;
            case _KEY_MINUS:
                bitRptProcEvtKey(BKEY_MB, _KEY_CUSTOM_CTRL_VOL_UP);
                stdRptProcEvtKey(BKEY_MB, _KEY_F11);
                break;
            case _KEY_EQUAL:
                rele_combykey(stdkey, modkey, _KEY_L, 0x08);
                bitRptProcEvtKey(BKEY_MB, _KEY_POWER);
                stdRptProcEvtKey(BKEY_MB, _KEY_F12);
                bitRptProcEvtKey(BKEY_MB, _KEY_CUSTOM_LOCK_SCREEN);
                bitRptProcEvtKey(BKEY_MB, _KEY_CUSTOM_IOS16_LOCK_SCREEN);
                break;
            case _KEY_BACKSPACE:
                stdRptProcEvtKey(BKEY_MB, _KEY_DELETE);
                break;
            default:
                stdRptProcEvtKey(BKEY_MB, keycode);
                break;
            }
            stdRptProcEvtKey(BKEY_MB, keycode);
        }
    }
}
void Ugenerate_Keycode(uint8_t modkey, uint8_t * std_key)
{
    uint8_t i;
    uint8_t keyflag = 0;
    uint8_t _keycode = 0;
    if(Break_mod != modkey)
    {
        KeyHandle(0, std_key, 0, modkey);
    }
//处理按键按下和抬起时的功能
    for(i = 0; i < 6; i++) // check key up
    {
        keyflag = Check_key(M_keybuff[i], std_key, KS_BUFF_POLL_LEN);
        _keycode = M_keybuff[i];
        if(keyflag == KEYNOTFIND)
        {
            M_keybuff[i] = 0;
            KeyHandle(0, std_key, _keycode, modkey);
        }
    }
    for(i = 0; i < KS_BUFF_POLL_LEN; i++) //key down
    {
        keyflag = Check_key(std_key[i], M_keybuff, KS_BUFF_POLL_LEN);
        _keycode = std_key[i];
        if(keyflag == KEYNOTFIND)  //KEY DOWN
        {
            KeyHandle(1, std_key, _keycode, modkey);
        }
    }
    memcpy(M_keybuff, std_key, KS_BUFF_POLL_LEN);
}



void send_keycode(matrix_t* matrix )
{
    static uint8_t flag = 0;
    uint8_t circleFlag = 0;

    if(matrix->ghost == 0x01)
    {
        matrix->ghost = 0x00;
        if(flag == 0)			//第一次触发鬼键
        {

        }
        flag = 1;
    }
    else
    {
        flag = 0;
    }
    if(memcmp(matrix->send_last, matrix->send, sizeof(matrix->send)) != 0 && flag == 0)
    {
        keyboard_key_flag = 1;

        //memcpy(HID_Key_Send_Buff, matrix->send, sizeof(HID_Key_Send_Buff));
        memcpy(matrix->send_last, matrix->send, sizeof(matrix->send_last));
        //Ugenerate_Keycode(matrix->send[0],&matrix->send[2]);
        //Proc_Key_Data();
        //return;
        //uint8_t haveRightAltPress = 0;
        uint8_t Circle = 2;
        uint8_t clearConsunmerFlag = 0;
        uint8_t haveNoneConsumerKeyCount = 0;
        languagePressFlag = 0;

        memcpy(HID_Key_Send_Buff, matrix->send, sizeof(HID_Key_Send_Buff));
        memcpy(matrix->send_last, matrix->send, sizeof(matrix->send_last));

        if(Break_mod != HID_Key_Send_Buff[0]) //modifier key
        {
            HandleModifykey(HID_Key_Send_Buff[0]);
        }
/////////////////////////////////////////////////判断FN键是否按下
        if(HID_Key_Send_Buff[0] == _KEY_LS_BIT||HID_Key_Send_Buff[0] == _KEY_RS_BIT)
        {
            matrix->shift_key_flag = 1;
        }
        else
        {
            matrix->shift_key_flag = 0;
        }
        for(Circle=2; Circle < 8; Circle++)
        {
            ///if(HID_Key_Send_Buff[Circle] == 0xA5)
            if(HID_Key_Send_Buff[Circle] == 0xDF)
            {
                HID_Key_Send_Buff[Circle] = 0;
                matrix->fn_press_flag = 1;
                break;
            }
            else
            {
                matrix->fn_press_flag = 0;
            }

        }
        for(Circle=2; Circle < 8; Circle++)
        {
///////////////////////////////////////////////FN组合键
            if(matrix->fn_press_flag == 1)
            {
                switch(HID_Key_Send_Buff[Circle])
                {
                    /*多通道*/
#if MULTI_CHANNEL
                case _KEY_A:
                    if(MODE_2_4G == rf_switch_mode)
                    {
                        rf_switch_mode = MODE_BLE;
                        flash_buff.channelBuff = 0;
                        printf("switch to ble\r\n");
                        ble_2_4_switch_save_flash(rf_switch_mode);
                    }
                    if(flash_buff.channelBuff != 0)
                    {
                        flash_buff.channelBuff = 0;
                        ChannelSwitchIndex = CHANNLE_SWITCH_DOING;
                        Channel_Switcher(flash_buff.channelBuff);
                    }
                    return;;
                case _KEY_S:

                    if(MODE_2_4G == rf_switch_mode)
                    {
                        flash_buff.channelBuff = 1;
                        rf_switch_mode = MODE_BLE;
                        printf("switch to ble\r\n");
                        ble_2_4_switch_save_flash(rf_switch_mode);
                    }

                    if(flash_buff.channelBuff != 1)
                    {
                        flash_buff.channelBuff = 1;
                        ChannelSwitchIndex = CHANNLE_SWITCH_DOING;
                        Channel_Switcher(flash_buff.channelBuff);
                    }

                    return;;
                case _KEY_D:     //SWITCH TO 2.4G

#if KEYBOARD_MODE_2_4G_EN
                    if(MODE_2_4G == rf_switch_mode)
                    {
                        printf("It's already 2.4g\r\n");
                    }
                    else
                    {
                        rf_switch_mode = MODE_2_4G;
                        printf("switch to 2.4g\r\n");
                        ble_2_4_switch_save_flash(rf_switch_mode);
                    }
#endif
                    return;
#endif
                    /*多系统*/

#if KEYBOARD_MODE_2_4G_EN
                case _KEY_E:
                    if((MODE_2_4G == rf_switch_mode)&&(g_2_4.search_mode != PAIR_MODE)) {
                        printf("pair key press \r\n");
                        g_2_4.func_key_index = 1;
                    }
                    return;
#endif

                    /*FN + 方向键*/
                case _KEY_UP:
                    if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_IOS )
                        HID_Key_Send_Buff[0] |= _KEY_LM_BIT;
                    else
                        HID_Key_Send_Buff[Circle] = _KEY_PAGEUP;
                    haveNoneConsumerKeyCount++;
                    break;
                case _KEY_DOWN:
                    if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_IOS )
                        HID_Key_Send_Buff[0] |= _KEY_LM_BIT;
                    else
                        HID_Key_Send_Buff[Circle] = _KEY_PAGEDOWN;
                    haveNoneConsumerKeyCount++;
                    break;
                case _KEY_LEFT:
                    if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_IOS )
                        HID_Key_Send_Buff[0] |= _KEY_LM_BIT;
                    else
                        HID_Key_Send_Buff[Circle] = _KEY_HOME;
                    haveNoneConsumerKeyCount++;
                    break;
                case _KEY_RIGHT:
                    if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_IOS )
                        HID_Key_Send_Buff[0] |= _KEY_LM_BIT;
                    else
                        HID_Key_Send_Buff[Circle] = _KEY_END;
                    haveNoneConsumerKeyCount++;
                    break;
                case 0x35:
                    if(matrix->shift_key_flag == 0)
                    {

                        if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS )
                        {
                            HID_Key_Send_Buff[Circle] = _KEY_ESC;
                        }
                        else
                        {
                            if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_MAC)
                            {
                                HID_Key_Send_Buff[0] |= _KEY_LM_BIT;
                                HID_Key_Send_Buff[Circle] = _KEY_H;
                                haveNoneConsumerKeyCount++;
                            }
                            else
                            {
                                key_value = _KEY_CUSTOM_CTRL_HOME;
                                keyConsumerSendFlag = 1;
                            }
                        }
                    }
                    else
                    {
                        HID_Key_Send_Buff[0] = 0;
                        BEP1_KEY = 0;
                        if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS )
                        {
                            key_value = _KEY_CUSTOM_CTRL_HOME;
                            keyConsumerSendFlag = 1;
                        }
                        else
                        {
                            HID_Key_Send_Buff[Circle] = _KEY_ESC;
                        }
                    }
                    break;

                case _KEY_1:
                    if(matrix->shift_key_flag == 0)
                    {

                        if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS )
                        {
                            HID_Key_Send_Buff[Circle] = _KEY_F1;
                        }
                        else
                        {
                            key_value = _KEY_CUSTOM_CTRL_SEARCH;
                            keyConsumerSendFlag = 1;
                        }
                    }
                    else
                    {
                        Modify_key = 0;
                        if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS )
                        {
                            key_value = _KEY_CUSTOM_CTRL_SEARCH;
                            keyConsumerSendFlag = 1;
                        }
                        else
                        {
                            HID_Key_Send_Buff[Circle] = _KEY_F1;
                        }
                    }
                    break;
                case _KEY_2:
                    if(matrix->shift_key_flag == 0)
                    {

                        if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS )
                        {
                            HID_Key_Send_Buff[Circle] = _KEY_F2;
                        }
                        else
                        {
                            if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_ANDROID)
                            {
                                Modify_key = _KEY_LC_BIT;
                            }
                            else
                            {
                                Modify_key = _KEY_LM_BIT;
                            }
                            HID_Key_Send_Buff[Circle] = _KEY_A;
                            haveNoneConsumerKeyCount++;
                        }
                    }
                    else
                    {
                        Modify_key = 0;
                        if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS )
                        {
                            Modify_key = _KEY_LC_BIT;
                            HID_Key_Send_Buff[Circle] = _KEY_A;
                            haveNoneConsumerKeyCount++;
                        }
                        else
                        {
                            HID_Key_Send_Buff[Circle] = _KEY_F2;
                        }
                    }
                    break;
                case _KEY_3:
                    if(matrix->shift_key_flag == 0)
                    {

                        if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS )
                        {
                            HID_Key_Send_Buff[Circle] = _KEY_F3;
                        }
                        else
                        {
                            if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_ANDROID)
                            {
                                Modify_key = _KEY_LC_BIT;
                            }
                            else
                            {
                                Modify_key = _KEY_LM_BIT;
                            }
                            HID_Key_Send_Buff[Circle] = _KEY_C;
                            haveNoneConsumerKeyCount++;
                        }
                    }
                    else
                    {
                        Modify_key = 0;
                        if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS )
                        {
                            Modify_key = _KEY_LC_BIT;
                            HID_Key_Send_Buff[Circle] = _KEY_C;
                            haveNoneConsumerKeyCount++;
                        }
                        else
                        {
                            HID_Key_Send_Buff[Circle] = _KEY_F3;
                        }
                    }
                    break;
                case _KEY_4:
                    if(matrix->shift_key_flag == 0)
                    {

                        if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS )
                        {
                            HID_Key_Send_Buff[Circle] = _KEY_F4;
                        }
                        else
                        {
                            if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_ANDROID)
                            {
                                Modify_key = _KEY_LC_BIT;
                            }
                            else
                            {
                                Modify_key = _KEY_LM_BIT;
                            }
                            HID_Key_Send_Buff[Circle] = _KEY_V;
                            haveNoneConsumerKeyCount++;
                        }
                    }
                    else
                    {
                        Modify_key = 0;
                        if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS )
                        {
                            Modify_key = _KEY_LC_BIT;
                            HID_Key_Send_Buff[Circle] = _KEY_V;
                            haveNoneConsumerKeyCount++;
                        }
                        else
                        {
                            HID_Key_Send_Buff[Circle] = _KEY_F4;
                        }
                    }
                    break;
                case _KEY_5:
                    if(matrix->shift_key_flag == 0)
                    {

                        if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS )
                        {
                            HID_Key_Send_Buff[Circle] = _KEY_F5;
                        }
                        else
                        {
                            if(flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_ANDROID)
                            {
                                Modify_key = _KEY_LC_BIT;
                            }
                            else
                            {
                                Modify_key = _KEY_LM_BIT;
                            }
                            HID_Key_Send_Buff[Circle] = _KEY_X;
                            haveNoneConsumerKeyCount++;
                        }
                    }
                    else
                    {
                        Modify_key = 0;
                        if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS )
                        {
                            Modify_key = _KEY_LC_BIT;
                            HID_Key_Send_Buff[Circle] = _KEY_X;
                            haveNoneConsumerKeyCount++;
                        }
                        else
                        {
                            HID_Key_Send_Buff[Circle] = _KEY_F5;
                        }
                    }
                    break;
                case _KEY_6:
                    if(matrix->shift_key_flag == 0)
                    {

                        if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS )
                        {
                            HID_Key_Send_Buff[Circle] = _KEY_F6;
                        }
                        else
                        {
                            key_value = _KEY_CUSTOM_CTRL_PRE_MUSIC;
                            keyConsumerSendFlag = 1;
                        }
                    }
                    else
                    {
                        Modify_key = 0;
                        if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS )
                        {
                            key_value = _KEY_CUSTOM_CTRL_PRE_MUSIC;
                            keyConsumerSendFlag = 1;
                        }
                        else
                        {
                            HID_Key_Send_Buff[Circle] = _KEY_F6;
                        }
                    }
                    break;
                case _KEY_7:
                    if(matrix->shift_key_flag == 0)
                    {

                        if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS )
                        {
                            HID_Key_Send_Buff[Circle] = _KEY_F7;
                        }
                        else
                        {
                            key_value = _KEY_CUSTOM_CTRL_START_MUSIC;
                            keyConsumerSendFlag = 1;
                        }
                    }
                    else
                    {
                        Modify_key = 0;
                        if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS )
                        {
                            key_value = _KEY_CUSTOM_CTRL_START_MUSIC;
                            keyConsumerSendFlag = 1;
                        }
                        else
                        {
                            HID_Key_Send_Buff[Circle] = _KEY_F7;
                        }
                    }
                    break;
                case _KEY_8:
                    if(matrix->shift_key_flag == 0)
                    {

                        if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS )
                        {
                            HID_Key_Send_Buff[Circle] = _KEY_F8;
                        }
                        else
                        {
                            key_value = _KEY_CUSTOM_CTRL_NEXT_MUSIC;
                            keyConsumerSendFlag = 1;
                        }
                    }
                    else
                    {
                        Modify_key = 0;
                        if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS )
                        {
                            key_value = _KEY_CUSTOM_CTRL_NEXT_MUSIC;
                            keyConsumerSendFlag = 1;
                        }
                        else
                        {
                            HID_Key_Send_Buff[Circle] = _KEY_F8;
                        }
                    }
                    break;
                case _KEY_9:
                    if(matrix->shift_key_flag == 0)
                    {

                        if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS )
                        {
                            HID_Key_Send_Buff[Circle] = _KEY_F9;
                        }
                        else
                        {
                            key_value = _KEY_CUSTOM_CTRL_MUTE;
                            keyConsumerSendFlag = 1;
                        }
                    }
                    else
                    {
                        Modify_key = 0;
                        if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS )
                        {
                            key_value = _KEY_CUSTOM_CTRL_MUTE;
                            keyConsumerSendFlag = 1;
                        }
                        else
                        {
                            HID_Key_Send_Buff[Circle] = _KEY_F9;
                        }
                    }
                    break;
                case _KEY_0:
                    if(matrix->shift_key_flag == 0)
                    {

                        if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS )
                        {
                            HID_Key_Send_Buff[Circle] = _KEY_F10;
                        }
                        else
                        {
                            key_value = _KEY_CUSTOM_CTRL_VOL_DOWN;
                            keyConsumerSendFlag = 1;
                        }
                    }
                    else
                    {
                        Modify_key = 0;
                        if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS )
                        {
                            key_value = _KEY_CUSTOM_CTRL_VOL_DOWN;
                            keyConsumerSendFlag = 1;
                        }
                        else
                        {
                            HID_Key_Send_Buff[Circle] = _KEY_F10;
                        }
                    }
                    break;
                case 0X2D:
                    if(matrix->shift_key_flag == 0)
                    {

                        if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS )
                        {
                            HID_Key_Send_Buff[Circle] = _KEY_F11;
                        }
                        else
                        {
                            key_value = _KEY_CUSTOM_CTRL_VOL_UP;
                            keyConsumerSendFlag = 1;
                        }
                    }
                    else
                    {
                        Modify_key = 0;
                        if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS )
                        {
                            key_value = _KEY_CUSTOM_CTRL_VOL_UP;
                            keyConsumerSendFlag = 1;
                        }
                        else
                        {
                            HID_Key_Send_Buff[Circle] = _KEY_F11;
                        }
                    }
                    break;
                case 0X2E:
                    if(matrix->shift_key_flag == 0)
                    {

                        if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS )
                        {
                            HID_Key_Send_Buff[Circle] = _KEY_F12;
                        }
                        else
                        {
                            if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_IOS||flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_MAC)
                            {
                                uint16_t clearConsumerBuff = 0;				///BLE 用的
                                if(holdConsumerFlag != 0)
                                    hids_device_send_consumer_report(KEYBOARD_INPUT_REPORT_VAL, (uint8_t*)&clearConsumerBuff, 2);
                                holdConsumerTimeCount = 0;
                                holdConsumerFlag = 1;
                                key_value = _KEY_CUSTOM_IOS16_LOCK_SCREEN;
                            }
                            else
                            {
                                key_value = _KEY_CUSTOM_LOCK_SCREEN;
                            }
                            keyConsumerSendFlag = 1;
                        }
                    }
                    else
                    {
                        Modify_key = 0;
                        if( flash_buff.systemBuff[flash_buff.channelBuff] == SYSTEM_WINDOWS )
                        {
                            Modify_key = _KEY_LM_BIT;
                            HID_Key_Send_Buff[Circle] = _KEY_L;
                        }
                        else
                        {
                            HID_Key_Send_Buff[Circle] = _KEY_F12;
                        }
                    }
                    break;
                case _KEY_BACKSPACE:
                    HID_Key_Send_Buff[Circle] = _KEY_DELETE;
                    break;
                default:
                    haveNoneConsumerKeyCount++;     ///6个按键，一个没有+1
                    break;
                }
            }
            else if(testFlag == 0)
            {
                switch(HID_Key_Send_Buff[Circle])
                {
                default:
                    haveNoneConsumerKeyCount++;     ///6个按键，一个没有+1
                    break;
                }
            }

///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////如果多媒体键值跟上一个一样的话，直接取消多媒体标志位
            if(key_value == keyValueBuff && keyConsumerSendFlag)
            {
                keyConsumerSendFlag = 0;
                HID_Key_Send_Buff[Circle] = 0;
            }
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
//			info_printf("%d!!!\r\n",keyConsumerSendFlag);
//			info_printf("keyValueBuff = %x    keyValue = %x!!!\r\n",keyValueBuff,key_value);

            if(keyConsumerSendFlag && circleFlag ==0)     ///多媒体发送标志位
            {
                circleFlag = 1;
                if(keyValueBuff != key_value)
                {
                    keyValueBuff = key_value;
//                    uint32_t clearConsumerBuff = 0;
//                    uint8_t USBclearConsumerBuff[3] = {0};		///USB 用的
//                    USBclearConsumerBuff[0] = 0x03;
//                    USBclearConsumerBuff[1] = key_value;
//                    USBclearConsumerBuff[2] = key_value>>8;
                    hids_device_send_consumer_report(KEYBOARD_INPUT_REPORT_VAL, (uint8_t*)&key_value, 4);
                    consumerSendFlag = 1;
                }
                keyConsumerHaveSentFlag = 1;
                keyConsumerSendFlag = 0;
                HID_Key_Send_Buff[Circle] = 0;
            }
            else if(keyConsumerSendFlag)
            {
                HID_Key_Send_Buff[Circle] = 0;
            }
///////////////////////////////////////////////////////////////如果扫描到的6个按键都没有特殊按键，清除多媒体
            if(haveNoneConsumerKeyCount >= 6)
            {
                clearConsunmerFlag = 1;         ///清除多媒体标志位
            }
///////////////////////////////////////////////////////////////在测试模式以及清除多媒体标志位置 1 时
            if(clearConsunmerFlag)
            {
                if(keyConsumerHaveSentFlag)     ///清除多媒体时先判断是否发过多媒体
                {
                    keyValueBuff = 0;
                    keyConsumerHaveSentFlag = 0;
                    uint32_t clearConsumerBuff = 0;				///BLE 用的
//                    uint8_t USBclearConsumerBuff[3] = {0};		///USB 用的
//                    USBclearConsumerBuff[0] = 0x03;
                    if(holdConsumerFlag == 0)
                        hids_device_send_consumer_report(KEYBOARD_INPUT_REPORT_VAL, (uint8_t*)&clearConsumerBuff, 4);
                    else if(holdConsumerFlag == 1)
                    {

                        if(holdConsumerTimeCount < IOS_HOLD_TIME)
                            holdConsumerFlag = 2;
                        else
                        {
                            holdConsumerFlag = 0;
                            hids_device_send_consumer_report(KEYBOARD_INPUT_REPORT_VAL, (uint8_t*)&clearConsumerBuff, 4);
                        }
                    }
/////////////////////////////////////////////////////////////////////////////////20220103
                    consumerSendFlag = 1;
                }
            }
        }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////hold 按键，比如，切换语言，Windows会hold住win键一段时间
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        if(holdWinFlag)
        {
            for(uint8_t i = 0; i<8; i++)
            {
                if(HID_Key_Send_Buff[i] != 0 && languagePressFlag == 0)
                {
                    uint8_t cleanHoldWinBuff[8] = {0};

                    hids_device_send_input_report(KEYBOARD_INPUT_REPORT_VAL, cleanHoldWinBuff, sizeof(cleanHoldWinBuff));
                    HID_Key_Send_Buff[0] &= ~_KEY_LM_BIT;
                    holdWinFlag = 0;
                    break;
                }
                HID_Key_Send_Buff[0] |= _KEY_LM_BIT;
            }
        }
        else if(holdCtrFlag)
        {
            for(uint8_t i = 0; i<8; i++)
            {
                if(HID_Key_Send_Buff[i] != 0 && languagePressFlag == 0)
                {
                    uint8_t cleanHoldWinBuff[8] = {0};
                    hids_device_send_input_report(KEYBOARD_INPUT_REPORT_VAL, cleanHoldWinBuff, sizeof(cleanHoldWinBuff));
                    HID_Key_Send_Buff[0] &= ~_KEY_LC_BIT;
                    holdCtrFlag = 0;
                    break;
                }
                HID_Key_Send_Buff[0] |= _KEY_LC_BIT;
            }
        }
        else if(holdAltFlag)
        {
            for(uint8_t i = 0; i<8; i++)
            {
                if(HID_Key_Send_Buff[i] != 0 && languagePressFlag == 0)
                {
                    uint8_t cleanHoldWinBuff[8] = {0};
                    hids_device_send_input_report(KEYBOARD_INPUT_REPORT_VAL, cleanHoldWinBuff, sizeof(cleanHoldWinBuff));
                    //ble_mainloop();													///如果时间发送时间相隔太短，则需要mainloop一下，否则发送不成功。

                    HID_Key_Send_Buff[0] &= ~_KEY_LA_BIT;
                    holdAltFlag = 0;
                    break;
                }
                HID_Key_Send_Buff[0] |= _KEY_LA_BIT;
            }
        }

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//		if(consumerSendFlag == 0)
        HID_Key_Send_Buff[0] = Modify_key;
        hids_device_send_input_report(KEYBOARD_INPUT_REPORT_VAL, HID_Key_Send_Buff, sizeof(HID_Key_Send_Buff));
    }
    if(holdWinFlag || holdCtrFlag || holdAltFlag)
    {
        if(languagePressFlag)
        {
            holdWinTimeCount = 0;
        }
        if(holdWinTimeCount>=50)
        {
//			printf("hold win end\n");
            SwitchLanguageHoldWinTimeOut();
        }
    }
    if(holdConsumerFlag == 2)
    {
        if(holdConsumerTimeCount>=IOS_HOLD_TIME)
        {
            ConsumerTimeOut();
        }
    }
    memset(matrix->send, 0x00, sizeof(matrix->send));
    consumerSendFlag = 0;
}








