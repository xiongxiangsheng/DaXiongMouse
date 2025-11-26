/**
 ****************************************************************************************
 *
 * @file app_task.c
 *
 * @brief RW APP Task implementation
 *
 * Copyright (C) RivieraWaves 2009-2015
 *
 *
 ****************************************************************************************
 */
#include "rwip_config.h"
#include "app_task.h" // Application Manager Task API
#include "app_sec.h"
#include "lld_int.h"

extern struct lld_env_tag lld_env;

#if (APP_ADV_TYPE_DIRECT_EN)
bool ble_adv_direct_exit_flag = false;
#endif

/// Application Task Descriptor
const struct ke_task_desc TASK_DESC_APP;
/// Application Environment Structure
struct app_env_tag app_env = {
    .adv_actv_idx     = INVALID_DATA,
    .slave_conidx     = INVALID_DATA,
    .slave_connected  = false,
    .pair_cmp         = false,
    .encrypt_cmp = false,   
    .hid_notify_cmp = true,
};
static uint8_t adv_data[] = {
    0x03,0x03,0x12,0x18,0x03,0x19,0xc2,0x03,
    // complete name
    // length of this data
    9,  GAP_AD_TYPE_COMPLETE_NAME, 'b', 'y', '-', 'M', 'o', 'u', 's', 'e',
};

static uint8_t scan_rsp_data[] = {
    // Manufacturer specific data
    // length of this data
    3,
    GAP_AD_TYPE_MANU_SPECIFIC_DATA,
    0x12,
    0x19,
};
extern uint8_t app_sleep_mode;

struct app_env_tag *get_app_env(void) { return &app_env; }

static uint8_t gapc_callback(ke_msg_id_t const msgid, void const *param,
                             ke_task_id_t const dest_id,
                             ke_task_id_t const src_id);

static uint8_t gapm_callback(ke_msg_id_t const msgid, void const *param,
                             ke_task_id_t const dest_id,
                             ke_task_id_t const src_id);

extern bool app_sec_get_bond_status(void);
extern void ke_timer_clear(ke_msg_id_t const timerid, ke_task_id_t const task);
extern void ke_timer_set(ke_msg_id_t const timer_id, ke_task_id_t const task, uint32_t delay_ms);
							 
void app_init()
{
    // Reset the application manager environment
    memset(&app_env, 0, sizeof(app_env));
    // Create APP task
    ke_task_create(TASK_APP, &TASK_DESC_APP);
    // Initialize Task state
    ke_state_set(TASK_APP, APP_INIT);
#if (NVDS_SUPPORT)
    // Get the Device Name to add in the Advertising Data (Default one or NVDS
    // one)
    // app_env.dev_name_len = APP_DEVICE_NAME_MAX_LEN;
    // if (nvds_get(NVDS_TAG_DEVICE_NAME, &(app_env.dev_name_len),
    // app_env.dev_name) != NVDS_OK)
#endif //(NVDS_SUPPORT)
    {
        // Get default Device Name (No name if not enough space)
        memcpy(app_env.dev_name, APP_DFLT_DEVICE_NAME,
               APP_DFLT_DEVICE_NAME_LEN);
        app_env.dev_name_len = APP_DFLT_DEVICE_NAME_LEN;
    }
    app_batt_init();
    app_dis_init();
    xc_ble_gapm_reset();
}

uint8_t app_get_dev_name(uint8_t *name)
{
    if ((app_env.dev_name_len > 0) &&
        (app_env.dev_name_len <= APP_DEVICE_NAME_MAX_LEN) && (name != NULL)) {
        // copy name to provided pointer
        memcpy(name, app_env.dev_name, APP_DFLT_DEVICE_NAME_LEN);
        // return name length
        return app_env.dev_name_len;
    } else {
        return 0;
    }
}

void app_set_dev_name(uint8_t *name, uint8_t name_len)
{
    if ((name_len > 0) && (name_len <= APP_DEVICE_NAME_MAX_LEN) &&
        (name != NULL)) {
        memcpy(app_env.dev_name, name, name_len);
        app_env.dev_name_len = name_len;
    }
}

void app_create_advertising(void)
{
		printf("create_advertising\r\n");
	
    if (app_env.adv_state == APP_ADV_STATE_IDLE) {
        struct gapm_activity_create_adv_cmd param = {0};
        param.own_addr_type                       = GAPM_STATIC_ADDR;
        param.adv_param.type                      = GAPM_ADV_TYPE_LEGACY;
        param.adv_param.disc_mode                 = GAPM_ADV_MODE_GEN_DISC;
        param.adv_param.prop                  = GAPM_ADV_PROP_UNDIR_CONN_MASK;
        param.adv_param.max_tx_pwr            = APP_MAX_TX_POWER;
        param.adv_param.filter_pol            = ADV_ALLOW_SCAN_ANY_CON_ANY;
        param.adv_param.prim_cfg.adv_intv_min = APP_ADV_INT_MIN;
        param.adv_param.prim_cfg.adv_intv_max = APP_ADV_INT_MAX;
        param.adv_param.prim_cfg.chnl_map     = APP_ADV_CHMAP;
        param.adv_param.prim_cfg.phy          = GAP_PHY_1MBPS;

		app_env.adv_type = APP_ADV_TYPE_UNDIR;
		app_env.adv_state = APP_ADV_STATE_STARTING;
		#if APP_ADV_TYPE_DIRECT_EN
		if (app_sec_get_bond_status())
        {

            uint8_t length = NVDS_LEN_PEER_BD_ADDRESS;
            gap_bdaddr_t peer_bd_addr;
            // Get the BD Address of the peer device in NVDS
            if (nvds_get(NVDS_TAG_PEER_BD_ADDRESS, &length, (uint8_t *)&peer_bd_addr) != NVDS_OK)
            {
                // The address of the bonded peer device should be present in the database
                ASSERT_ERR(0);
            }
            if(peer_bd_addr.addr_type == 0)
            {
                param.adv_param.prop = GAPM_ADV_PROP_DIR_CONN_MASK;
                param.adv_param.disc_mode = GAPM_ADV_MODE_NON_DISC;
                param.adv_param.prim_cfg.adv_intv_min = APP_ADV_FAST_INT;
                param.adv_param.prim_cfg.adv_intv_max = APP_ADV_FAST_INT;
                memcpy((uint8_t *)&param.adv_param.peer_addr, (uint8_t *)&peer_bd_addr, NVDS_LEN_PEER_BD_ADDRESS);
                LOGI("direct adv\r\n");
								app_env.adv_type = APP_ADV_TYPE_DIRECT;
								app_env.adv_state = APP_ADV_STATE_STOPPED;	
								ke_timer_clear(APP_EXIT_ADV_TYPE_DIRECT_TIMER,TASK_APP);
								ke_timer_set(APP_EXIT_ADV_TYPE_DIRECT_TIMER, TASK_APP, 5000);
            }
            
        }
		#endif
        xc_ble_advertise_create(&param);
        
    }
}

#if APP_ADV_TYPE_DIRECT_EN
void app_exit_direct_adv_create_advertising(void)
{
	LOGI("%s %d\r\n",__func__,__LINE__);
    if (app_env.adv_state == APP_ADV_STATE_IDLE) {
        struct gapm_activity_create_adv_cmd param = {0};
        param.own_addr_type                       = GAPM_STATIC_ADDR;
        param.adv_param.type                      = GAPM_ADV_TYPE_LEGACY;
        param.adv_param.disc_mode                 = GAPM_ADV_MODE_GEN_DISC;
        param.adv_param.prop                  = GAPM_ADV_PROP_UNDIR_CONN_MASK;
        param.adv_param.max_tx_pwr            = APP_MAX_TX_POWER;
        param.adv_param.filter_pol            = ADV_ALLOW_SCAN_ANY_CON_ANY;
        param.adv_param.prim_cfg.adv_intv_min = APP_ADV_INT_MIN;
        param.adv_param.prim_cfg.adv_intv_max = APP_ADV_INT_MAX;
        param.adv_param.prim_cfg.chnl_map     = APP_ADV_CHMAP;
        param.adv_param.prim_cfg.phy          = GAP_PHY_1MBPS;

		app_env.adv_type = APP_ADV_TYPE_UNDIR;
        app_env.adv_state = APP_ADV_STATE_STARTING;

        xc_ble_advertise_create(&param);
    }
}
#endif


void app_set_adv_data(void)
{
    if (app_env.adv_state == APP_ADV_STATE_STARTING) {
        xc_ble_set_adv_data(app_env.adv_actv_idx, sizeof(adv_data), adv_data);
        app_env.adv_state = APP_ADV_STATE_SETTING_ADV_DATA;
    }
}

void app_set_scan_rsp_data(void)
{
    if (app_env.adv_state == APP_ADV_STATE_SETTING_ADV_DATA) {
        xc_ble_set_scan_rsp_data(app_env.adv_actv_idx, sizeof(scan_rsp_data),
                                 scan_rsp_data);
        app_env.adv_state = APP_ADV_STATE_SETTING_SCAN_RSP_DATA;
    }
}

void app_start_advertising(void)
{
	printf("start_advertising\r\n");
    if (app_env.adv_state == APP_ADV_STATE_SETTING_ADV_DATA ||
        app_env.adv_state == APP_ADV_STATE_SETTING_SCAN_RSP_DATA ||
        app_env.adv_state == APP_ADV_STATE_STOPPED) {
        struct gapm_activity_start_cmd param = {0};
        param.actv_idx                       = app_env.adv_actv_idx;
        param.u_param.adv_add_param.duration = ADV_DURATION;

        xc_ble_advertise_start(&param);
        app_env.adv_state = APP_ADV_STATE_STARTING;
    }
}

void app_stop_advertising(void)
{
		printf("stop_advertising\r\n");
    if (app_env.adv_state == APP_ADV_STATE_STARTING) {
        xc_ble_activity_stop(app_env.adv_actv_idx);
        app_env.adv_state = APP_ADV_STATE_STOPPING;
    }
}
void app_delete_advertising(void)
{   
    if (app_env.adv_state == APP_ADV_STATE_STOPPED) {
        printf("app_delete_advertising\r\n");
        xc_ble_activity_delete(app_env.adv_actv_idx);
        app_env.adv_state = APP_ADV_STATE_IDLE;
    }
}

static uint8_t
app_get_handler(const struct app_subtask_handlers *handler_list_desc,
                ke_msg_id_t msgid, void *p_param, ke_task_id_t src_id)
{
    // Counter
    uint8_t counter;
    // Get the message handler function by parsing the message table
    for (counter = handler_list_desc->msg_cnt; 0 < counter; counter--) {
        struct ke_msg_handler handler = (struct ke_msg_handler)(
            *(handler_list_desc->p_msg_handler_tab + counter - 1));
        if ((handler.id == msgid) || (handler.id == KE_MSG_DEFAULT_HANDLER)) {
            // If handler is NULL, message should not have been received in this
            // state
            ASSERT_ERR(handler.func);
            return (uint8_t)(handler.func(msgid, p_param, TASK_APP, src_id));
        }
    }

    // If we are here no handler has been found, drop the message
    return (KE_MSG_CONSUMED);
}

/**
 ****************************************************************************************
 * @brief Handles reception of all messages sent from the lower layers to the
 *application
 * @param[in] msgid     Id of the message received.
 * @param[in] p_param   Pointer to the parameters of the message.
 * @param[in] dest_id   ID of the receiving task instance
 * @param[in] src_id    ID of the sending task instance.
 *
 * @return If the message was consumed or not.
 ****************************************************************************************
 */
static int app_msg_handler(ke_msg_id_t const msgid, void *p_param,
                           ke_task_id_t const dest_id,
                           ke_task_id_t const src_id)
{
    // Retrieve identifier of the task from received message
    ke_task_id_t src_task_id = MSG_T(msgid);
    // Message policy
    uint8_t msg_pol          = KE_MSG_CONSUMED;
    switch (src_task_id) {
    case TASK_ID_GAPM: {
        msg_pol = gapm_callback(msgid, p_param, dest_id, src_id);
    } break;
    case TASK_ID_GAPC: {
        if ((msgid >= GAPC_BOND_CMD) &&
                (msgid <= GAPC_BOND_DATA_UPDATE_IND))
            {
            // Call the Security Module
            msg_pol =
                app_get_handler(&app_sec_handlers, msgid, p_param, src_id);
        } else {
            msg_pol = gapc_callback(msgid, p_param, dest_id, src_id);
        }
    } break;
    case TASK_ID_GATT: {

    } break;
    case (TASK_ID_BASS): {
        // Call the Device Information Module
        msg_pol = app_get_handler(&app_batt_handlers, msgid, p_param, src_id);
    } break;

    case (TASK_ID_DISS): {
        // Call the Device Information Module
        msg_pol = app_get_handler(&app_dis_handlers, msgid, p_param, src_id);
    } break;
    case (TASK_ID_HOGPD): {
        // Call the HID Module
      //  msg_pol = app_get_handler(&app_hid_handlers, msgid, p_param, src_id);
    } break;

    default:
    	if(msgid==APP_CON_PARAM_UPDATE_TIMER)
    	{
    		LOGI("APP_CON_PARAM_UPDATE_TIMER\r\n");
			xc_ble_update_param(app_env.slave_conidx, 6, 6, 40, 200);
		}else if(msgid == APP_DEEP_SLEEP_TIMER)
		{
			app_sleep_mode=APP_DEEP_SLEEP;
		}
#if (APP_ADV_TYPE_DIRECT_EN)
    else if(msgid == APP_EXIT_ADV_TYPE_DIRECT_TIMER){
		if (app_env.slave_connected == false)
		{
			app_stop_advertising();
			app_delete_advertising();
			ble_adv_direct_exit_flag = true;

		}
     }
#endif // (APP_ADV_TYPE_DIRECT_EN)
		        
			break;
    }
    return (msg_pol);
}

/**
 ****************************************************************************************
 * @brief Handles GAP manager command complete events.
 *
 * @param[in] msgid     Id of the message received.
 * @param[in] p_param   Pointer to the parameters of the message.
 * @param[in] dest_id   ID of the receiving task instance (TASK_GAP).
 * @param[in] src_id    ID of the sending task instance.
 ****************************************************************************************
 */
#include "rwip_int.h"
extern struct rwip_env_tag        rwip_env;
static void gapm_cmp_evt(ke_msg_id_t const msgid,
                         struct gapm_cmp_evt const *p_param,
                         ke_task_id_t const dest_id, ke_task_id_t const src_id)
{
    LOGI(" app gapm_cmp_evt operation:0x%02x, status :0x%02x\r\n",
         p_param->operation, p_param->status);
    if (p_param->status == GAP_ERR_NO_ERROR) {
        switch (p_param->operation) {
        // Reset completed
        case GAPM_RESET: {
            struct gapm_set_dev_config_cmd cfg_param = {
                .role                  = GAP_ROLE_PERIPHERAL,
                .sugg_max_tx_octets = BLE_MAX_OCTETS,
                // .sugg_max_tx_time   = BLE_MAX_TIME,
                .sugg_max_tx_time   = 2120,
//                .pairing_mode       = GAPM_PAIRING_DISABLE,    
				
				#if (BLE_SEC_CON)
				.pairing_mode = GAPM_PAIRING_SEC_CON ,
				#else // (BLE_SEC_CON)
				.pairing_mode = GAPM_PAIRING_LEGACY ,
				#endif // (BLE_SEC_CON)
				
				
			};
            xc_ble_set_dev_config(&cfg_param);
			app_sec_init();
            // ((*(volatile uint32_t *)(0x53000050)) = (1<<15) | (0x7<<8) | (1 << 7) | (0x3 << 0));
            //((*(volatile uint32_t *)(0x53000050)) = (1<<15) | (0x3<<8) | (1 << 7) | ( 0x1b<< 0));
            //  ((*(volatile uint32_t *)(0x53000050)) = (1<<15) | (0x5<<8) | (1 << 7) | (0x5 << 0));
            rwip_env.lp_cycle_wakeup_delay = 40;
            lld_env.dft_slave_md = 0;
            printf("rwip_env.lp_cycle_wakeup_delay =%d\r\n", rwip_env.lp_cycle_wakeup_delay );
            ((*(volatile uint32_t *)(0x53000050)) = (1<<15) | (0x3<<8) | (1 << 7) | ( 0x7<< 0));
        } break;
        case GAPM_SET_DEV_CONFIG: {
            xc_ble_gen_random_nb();
            xc_ble_gen_random_nb();
        } break;
        
        case GAPM_GEN_RAND_NB: {
            if (app_env.rand_cnt == 2) {
                gap_sec_key_t irk = {0};
                memcpy(&irk.key[0], &app_env.loc_irk[0], GAP_KEY_LEN);
                xc_ble_set_irk(&irk);
                app_env.rand_cnt = 0;
                //custom_svc_add();
                app_batt_add_bas();
                app_dis_add_dis();
                hid_svc_add();
                app_create_advertising();
            }
        } break;
        case GAPM_SET_ADV_DATA: {
            // uint8_t test_addr[] = {0xac, 0xab, 0xad, 0xaa, 0xaa, 0x01};
            // bt_set_adv_addr(test_addr, app_env.adv_actv_idx);
            app_start_advertising();
        } break;
        case GAPM_STOP_ACTIVITY:
        {
           app_delete_advertising();
        }break;
        case GAPM_DELETE_ACTIVITY:
        {
#if (APP_ADV_TYPE_DIRECT_EN)
				if (ble_adv_direct_exit_flag)
				{
					ke_timer_clear(APP_EXIT_ADV_TYPE_DIRECT_TIMER,TASK_APP);
					ble_adv_direct_exit_flag = false;
					app_exit_direct_adv_create_advertising();
				}
#endif
        }
         break;
        case GAPM_CREATE_ADV_ACTIVITY:
        break;
        default:
            break;
        }
    } else {
        ASSERT_ERR(0);
    }
}

static void gapc_get_device_info_req_ind(
    ke_msg_id_t const msgid, struct gapc_get_dev_info_req_ind const *param,
    ke_task_id_t const dest_id, ke_task_id_t const src_id)
{
    uint8_t conidx                   = KE_IDX_GET(src_id);
    struct gapc_get_dev_info_cfm cfm = {0};
    switch (param->req) {
    case GAPC_DEV_NAME: {
        cfm.req                    = param->req;
        cfm.token                  = param->token;
        cfm.status                 = GAP_ERR_NO_ERROR;
        cfm.info.name.value_length = app_get_dev_name(cfm.info.name.value);
        xc_ble_get_dev_info_cfm(conidx, &cfm);
    } break;

    case GAPC_DEV_APPEARANCE: {
        cfm.req             = param->req;
        cfm.info.appearance = DEV_APPEARANCE;
        cfm.token           = param->token;
        cfm.status          = GAP_ERR_NO_ERROR;
        xc_ble_get_dev_info_cfm(conidx, &cfm);
    } break;

    case GAPC_DEV_SLV_PREF_PARAMS: {
        cfm.req                                = param->req;
        cfm.info.slv_pref_params.con_intv_min  = BLE_UAPDATA_MIN_INTVALUE;
        // Slave preferred Connection interval Max
        cfm.info.slv_pref_params.con_intv_max  = BLE_UAPDATA_MAX_INTVALUE;
        // Slave preferred Connection latency
        cfm.info.slv_pref_params.slave_latency = BLE_UAPDATA_LATENCY;
        // Slave preferred Link supervision timeout
        cfm.info.slv_pref_params.conn_timeout  = BLE_UAPDATA_TIMEOUT;
        cfm.token                              = param->token;
        cfm.status                             = GAP_ERR_NO_ERROR;
        xc_ble_get_dev_info_cfm(conidx, &cfm);
    } break;
    default:
        break;
    }
}

static void gapm_profile_add_ind(ke_msg_id_t const msgid, void const *param,
                                 ke_task_id_t const dest_id,
                                 ke_task_id_t const src_id)
{
    struct gapm_profile_added_ind *p_param =
        (struct gapm_profile_added_ind *)param;
    // Current State
    ke_state_t state = ke_state_get(dest_id);
    LOGI("gapm_profile_add_ind profile_task_id:0x%x, "
         "prf_task_nb:0x%x,state=0x%x\r\n",
         p_param->prf_task_id, p_param->prf_task_nb, state);
    switch (p_param->prf_task_id) {
    case TASK_ID_BASS: {
        struct gapm_profile_added_ind *bass_ind_t = get_bass_ind();
        bass_ind_t->prf_task_id                   = p_param->prf_task_id;
        bass_ind_t->prf_task_nb                   = p_param->prf_task_nb;
        bass_ind_t->start_hdl                     = p_param->start_hdl;
    } break;
    case TASK_ID_DISS: {
        struct gapm_profile_added_ind *diss_ind_t = get_diss_ind();
        diss_ind_t->prf_task_id                   = p_param->prf_task_id;
        diss_ind_t->prf_task_nb                   = p_param->prf_task_nb;
        diss_ind_t->start_hdl                     = p_param->start_hdl;
    } break;
    case TASK_ID_HOGPD: {

    } break;
    case TASK_ID_BASC: {

    } break;
    default:
        break;
    }
}

static void gapm_activity_created_ind(ke_msg_id_t const msgid,
                                      void const *param,
                                      ke_task_id_t const dest_id,
                                      ke_task_id_t const src_id)
{
    struct gapm_activity_created_ind *p_param =
        (struct gapm_activity_created_ind *)param;
    LOGI(" gapm_activity_created_ind  actv_idx = %d,actv_type = %d \r\n",
         p_param->actv_idx, p_param->actv_type);
    switch (p_param->actv_type) {
    case GAPM_ACTV_TYPE_ADV: {
		if(app_env.adv_type == APP_ADV_TYPE_DIRECT)
		{
			app_start_advertising();
		}else
		{
	        app_env.adv_actv_idx = p_param->actv_idx;
	        app_set_adv_data();
		}
    } break;
    default:
        break;
    }
}

static void gapm_activity_stop_ind(ke_msg_id_t const msgid, void const *param,
                                   ke_task_id_t const dest_id,
                                   ke_task_id_t const src_id)
{
    struct gapm_activity_stopped_ind *p_param =
        (struct gapm_activity_stopped_ind *)param;
    LOGI(" actv_id=%d   actv_type=%d, reason=0x%x\r\n", p_param->actv_idx,
         p_param->actv_type, p_param->reason);
    if (p_param->actv_idx == app_env.adv_actv_idx) {
        app_env.adv_state = APP_ADV_STATE_STOPPED;
    }
}

static uint8_t gapm_callback(ke_msg_id_t const msgid, void const *param,
                             ke_task_id_t const dest_id,
                             ke_task_id_t const src_id)
{
    switch (msgid) {
    case GAPM_CMP_EVT:
        gapm_cmp_evt(msgid, param, dest_id, src_id);
        break;
    case GAPM_DEV_BDADDR_IND:
        LOGI("GAPM_DEV_BDADDR_IND\r\n");
        break;
    case GAPM_GEN_RAND_NB_IND: {
        struct gapm_gen_rand_nb_ind *p_param =
            (struct gapm_gen_rand_nb_ind *)param;
        // First part of IRK
        if (app_env.rand_cnt == 0) {
            memcpy(&app_env.loc_irk[0], &p_param->randnb.nb[0], 8);
        }
        // Second part of IRK
        else if (app_env.rand_cnt == 1) {
            memcpy(&app_env.loc_irk[8], &p_param->randnb.nb[0], 8);
        }
        app_env.rand_cnt++;
    } break;
    case GAPM_ACTIVITY_CREATED_IND: {
        gapm_activity_created_ind(msgid, param, dest_id, src_id);
    } break;
    case GAPM_ACTIVITY_STOPPED_IND: {
        gapm_activity_stop_ind(msgid, param, dest_id, src_id);
    } break;
    case GAPM_SCAN_REQUEST_IND:
        LOGI("GAPM_SCAN_REQUEST_IND\r\n");
        break;
    case GAPM_PROFILE_ADDED_IND: {
        gapm_profile_add_ind(msgid, param, dest_id, src_id);
    }
    default:
        break;
    }
    return (KE_MSG_CONSUMED);
}

static uint8_t gapc_callback(ke_msg_id_t const msgid, void const *param,
                             ke_task_id_t const dest_id,
                             ke_task_id_t const src_id)
{
    uint8_t conidx = KE_IDX_GET(src_id);
	extern uint8_t latency_status;
    switch (msgid) {
    case GAPC_CMP_EVT: {
        struct gapc_cmp_evt const *p_param = (struct gapc_cmp_evt const *)param;
        LOGI("GAPC_CMP_EVT   operation = 0x%x, status = 0x%x   conidx = "
             "0x%x\r\n",
             p_param->operation, p_param->status, conidx);
    } break;
    case GAPC_CONNECTION_REQ_IND: {
        struct gapc_connection_req_ind *p_param =
            (struct gapc_connection_req_ind *)param;
        // Check if the received connection index is valid
        if (conidx != GAP_INVALID_CONIDX) {
            struct gapc_connection_cfm cfm = {0};
            cfm.pairing_lvl                = GAP_PAIRING_UNAUTH;
            xc_ble_conn_cfm(conidx, &cfm);
        }
        LOGI(" GAPC_CONNECTION_REQ_IND conhdl = x%x,  conidx = 0x%x ",
             p_param->conhdl, conidx);
        LOGI("conn_intv:%d, role=%d   addr: ", p_param->con_interval,
             p_param->role);
//        DUMP_DATA_PRINTF(&(p_param->peer_addr.addr[0]), GAP_BD_ADDR_LEN);
        // device as slave
        if (p_param->role == GAPM_ROLE_SLAVE) {
            app_env.slave_conidx    = conidx;
            app_env.slave_connected = true;
        }
        // Enable Battery Service
//		#if (BLE_SEC_CON)
//		xc_ble_req_security(conidx, GAP_AUTH_REQ_SEC_CON_BOND);
//		#else // (BLE_SEC_CON)
		xc_ble_req_security(conidx, GAP_AUTH_REQ_NO_MITM_BOND);
//		#endif // (BLE_SEC_CON)
		app_batt_enable_prf(conidx);
//        app_hid_enable_prf(conidx);
        app_batt_send_lvl(0,BATT_LVL);
        // xc_ble_set_pkt_size(conidx, 251, 2120);
		#if (APP_ADV_TYPE_DIRECT_EN)
        ke_timer_clear(APP_EXIT_ADV_TYPE_DIRECT_TIMER,TASK_APP);
		#endif // (APP_ADV_TYPE_DIRECT_EN)
    } break;
    case GAPC_DISCONNECT_IND: {
        struct gapc_disconnect_ind *p_param =
            (struct gapc_disconnect_ind *)param;
        LOGI("GAPC_DISCONNECT_IND  conidx = 0x%x, reason = 0x%x\r\n", conidx,
             p_param->reason);
extern uint8_t report_map_rd_cnt;
				report_map_rd_cnt = 0;
				xc_timer_start(TIMER1_IDX);	
        if (conidx == app_env.slave_conidx) {
            app_env.slave_conidx    = INVALID_DATA;
            app_env.slave_connected = false;
            
            // //test addr.
            // uint8_t test_addr[] = {0xac, 0xab, 0xad, 0xaa, 0xaa, 0x02};
            // {
            //     static uint8_t count = 0;
            //     count++;
            //     if(count == 2){
            //         test_addr[5] = 0x1;
            //     }
            // }
            // bt_set_adv_addr(test_addr, app_env.adv_actv_idx);
			#if (APP_ADV_TYPE_DIRECT_EN)
				app_stop_advertising();
				app_delete_advertising();
				ble_adv_direct_exit_flag = false;
				app_create_advertising();
				ke_timer_clear(APP_EXIT_ADV_TYPE_DIRECT_TIMER,TASK_APP);
				ke_timer_set(APP_EXIT_ADV_TYPE_DIRECT_TIMER, TASK_APP, 5000);
			#else
					app_start_advertising();
			#endif // (APP_ADV_TYPE_DIRECT_EN)
        }

				app_env.pair_cmp       = false;
        app_env.hid_notify_cmp = true;
    } break;
    case GAPC_GET_DEV_INFO_REQ_IND: {
        gapc_get_device_info_req_ind(msgid, param, dest_id, src_id);
    } break;
    case GAPC_SET_DEV_INFO_REQ_IND: {
        struct gapc_set_dev_info_req_ind *p_param =
            (struct gapc_set_dev_info_req_ind *)param;
        struct gapc_set_dev_info_cfm cfm = {0};
        LOGI("GAPC_SET_DEV_INFO_REQ_IND  param->req=0x%x,conidx=0x%x\r\n",
             p_param->req, conidx);
        xc_ble_set_dev_info_cfm(conidx, &cfm);
    } break;
    case GAPC_PARAM_UPDATE_REQ_IND: {
        struct gapc_param_update_req_ind *p_param =
            (struct gapc_param_update_req_ind *)param;
        struct gapc_param_update_cfm cfm = {0};
        LOGI("GAPC_PARAM_UPDATE_REQ_IND  "
             "conidx=0x%x,intv_max=0x%x,intv_min=0x%x",
             conidx, p_param->intv_max, p_param->intv_min);
        LOGI("latency=0x%x,time_out=0x%x\r\n", p_param->latency,
             p_param->time_out);
        // Check if the received Connection Handle was valid
        if (app_env.conidx != GAP_INVALID_CONIDX) {
            cfm.accept     = true;
            cfm.ce_len_min = CE_LEN_MIN;
            cfm.ce_len_max = CE_LEN_MAX;
			
            xc_ble_param_update_cfm(conidx, &cfm);
        }
    } break;
    case GAPC_PARAM_UPDATED_IND: {
        struct gapc_param_updated_ind *p_param =
            (struct gapc_param_updated_ind *)param;
        LOGI("GAPC_PARAM_UPDATED_IND "
             "conidx=0x%x,con_interval=0x%x,con_latency=0x%x ",
             conidx, p_param->con_interval, p_param->con_latency);
        LOGI("sup_to=0x%x\r\n", p_param->sup_to);
		if(latency_status==0)
		{
			extern void rom_lld_disable_latency(uint8_t conidx);
			rom_lld_disable_latency(0);
		}

    } break;
    case GAPC_LE_PKT_SIZE_IND: {
        struct gapc_le_pkt_size_ind *p_param =
            (struct gapc_le_pkt_size_ind *)param;
        LOGI("GAPC_LE_PKT_SIZE_IND "
             "conidx=0x%x, max_rx_octets:%d",
             conidx, p_param->max_rx_octets);
        LOGI("max_rx_time:%d,max_tx_octets:%d, "
             "max_tx_time :%d\r\n",
             p_param->max_rx_time, p_param->max_tx_octets,
             p_param->max_tx_time);
    } break;
    case GAPC_CON_RSSI_IND: {
        struct gapc_con_rssi_ind *p_param = (struct gapc_con_rssi_ind *)param;
        LOGI("GAPC_CON_RSSI_IND conidx=0x%x,rssi = %d\r\n", conidx,
             p_param->rssi);
    } break;
    case GAPC_LE_PHY_IND: {
        struct gapc_le_phy_ind *p_param = (struct gapc_le_phy_ind *)param;
        LOGI("GAPC_LE_PHY_IND conidx=0x%x  tx phy:%d  rx phy:%d \r\n", conidx,
             p_param->tx_phy, p_param->rx_phy);
    } break;
    case GAPC_BOND_REQ_IND:
        // gapc_bond_req_ind_handler(msgid, p_param, dest_id,src_id)
        break;
    case GAPC_BOND_IND:
        // gapc_bond_ind_handler(msgid, p_param, dest_id,src_id)
        break;
    case GAPC_SECURITY_IND:
        // gapc_security_ind_handler(msgid, p_param, dest_id,src_id)
        break;
    case GAPC_ENCRYPT_REQ_IND:
        // gapc_encrypt_req_ind_handler(msgid, p_param, dest_id,src_id)
        break;
    case GAPC_ENCRYPT_IND:
        // gapc_encrypt_ind_handler(msgid, p_param, dest_id,src_id)
        break;
    default:
        break;
    }
    return (KE_MSG_CONSUMED);
}

/* Default State handlers definition. */
KE_MSG_HANDLER_TAB(app){
    {KE_MSG_DEFAULT_HANDLER, (ke_msg_func_t)app_msg_handler},
};

/* Defines the place holder for the states of all the task instances. */
ke_state_t app_state[APP_IDX_MAX];

// Application task descriptor
const struct ke_task_desc TASK_DESC_APP = {app_msg_handler_tab, app_state,
                                           APP_IDX_MAX,
                                           ARRAY_LEN(app_msg_handler_tab)};

/// @} APPTASK
