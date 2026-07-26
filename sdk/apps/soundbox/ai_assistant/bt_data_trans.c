#include "app_config.h"
#include "bt_data_trans.h"
#include "spp_trans_data.h"
#include "spp_user.h"
#include "bt_common.h"
#include "circular_buf.h"

#if TRANS_DATA_EN

#define LOG_TAG             "[BT_TRANS]"
#define LOG_ERROR_ENABLE
#define LOG_DEBUG_ENABLE
#define LOG_INFO_ENABLE
#define LOG_CLI_ENABLE
#include "debug.h"

static struct spp_operation_t *spp_api = NULL;
static u8 spp_state = 0;
static bt_data_recv_cb_t data_recv_cb = NULL;

static void transport_spp_state_cbk(u8 state)
{
    spp_state = state;
    switch (state) {
    case SPP_USER_ST_CONNECT:
        log_info("SPP connected\n");
        break;
    case SPP_USER_ST_DISCONN:
        log_info("SPP disconnected\n");
        break;
    default:
        break;
    }
}

static void transport_spp_recieve_cbk(void *priv, u8 *buf, u16 len)
{
    clear_sniff_cnt();
    if (data_recv_cb && len > 0) {
        data_recv_cb(buf, len);
    }
}

void bt_data_trans_init(bt_data_recv_cb_t recv_cb)
{
    log_info("bt_data_trans_init\n");
    data_recv_cb = recv_cb;
    spp_get_operation_table(&spp_api);
    if (spp_api) {
        spp_api->regist_recieve_cbk(0, transport_spp_recieve_cbk);
        spp_api->regist_state_cbk(0, transport_spp_state_cbk);
    }
}

int bt_data_trans_send(u8 *data, u16 len)
{
    if (spp_api && (spp_state == SPP_USER_ST_CONNECT)) {
        return spp_api->send_data(NULL, data, len);
    }
    return -1;
}

u8 bt_data_trans_is_connected(void)
{
    return (spp_state == SPP_USER_ST_CONNECT) ? 1 : 0;
}

void bt_data_trans_deinit(void)
{
    data_recv_cb = NULL;
}

#endif