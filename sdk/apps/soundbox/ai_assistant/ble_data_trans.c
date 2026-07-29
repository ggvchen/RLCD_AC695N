#include "app_config.h"
#include "ble_data_trans.h"
#include "system/includes.h"
#include "btstack/btstack_task.h"
#include "btstack/bluetooth.h"
#include "bt_common.h"
#include "le_common.h"
#include "btcontroller_modules.h"

#if TCFG_USER_BLE_ENABLE

#define LOG_TAG             "[BLE_TRANS]"
#define LOG_ERROR_ENABLE
#define LOG_INFO_ENABLE
#define LOG_CLI_ENABLE
#include "debug.h"

static const uint8_t profile_data[] = {
    0x0a,0x00,0x02,0x00, 0x01,0x00, 0x00,0x28, 0x00,0x18,
    0x0d,0x00,0x02,0x00, 0x02,0x00, 0x03,0x28, 0x0a,0x03,0x00, 0x00,0x2A,
    0x08,0x00,0x0a,0x01, 0x03,0x00, 0x00,0x2A,
    0x0a,0x00,0x02,0x00, 0x04,0x00, 0x00,0x28, 0xE0,0xFF,
    0x0d,0x00,0x02,0x00, 0x05,0x00, 0x03,0x28, 0x0A,0x06,0x00, 0xE1,0xFF,
    0x08,0x00,0x0A,0x01, 0x06,0x00, 0xE1,0xFF,
    0x0d,0x00,0x02,0x00, 0x07,0x00, 0x03,0x28, 0x10,0x08,0x00, 0xE2,0xFF,
    0x08,0x00,0x10,0x00, 0x08,0x00, 0xE2,0xFF,
    0x0a,0x00,0x0a,0x01, 0x09,0x00, 0x02,0x29, 0x00,0x00,
};

#define BLE_RX_H  6
#define BLE_TX_H  8

static ble_data_recv_cb_t ble_recv_cb = NULL;
static u8 ble_connected = 0;
static hci_con_handle_t ble_conn = 0;

extern void le_device_db_init(void);

static u16 ble_att_read_cbk(u16 con_handle, u16 attribute_handle, u16 offset, u8 *buffer, u16 buffer_size) { return 0; }

static int ble_att_write_cbk(u16 con_handle, u16 attribute_handle, u16 transaction_mode, u16 offset, u8 *buffer, u16 buffer_size)
{
    log_info("BLE write: handle=%d size=%d cb=%p\n", attribute_handle, buffer_size, ble_recv_cb);
    if (attribute_handle == BLE_RX_H && ble_recv_cb && buffer_size > 0) {
        ble_recv_cb(buffer, buffer_size);
    } else if (attribute_handle != BLE_RX_H) {
        log_info("BLE write handle mismatch: expect=%d\n", BLE_RX_H);
    }
    return 0;
}

static void ble_conn_handler(uint8_t type, uint16_t ch, uint8_t *pkt, uint16_t sz)
{
    if (type != HCI_EVENT_PACKET) return;
    switch (hci_event_packet_get_type(pkt)) {
    case HCI_EVENT_LE_META:
        if (hci_event_le_meta_get_subevent_code(pkt) == HCI_SUBEVENT_LE_CONNECTION_COMPLETE) {
            ble_connected = 1;
            ble_conn = little_endian_read_16(pkt, 4);
        }
        break;
    case HCI_EVENT_DISCONNECTION_COMPLETE:
        ble_connected = 0;
        ble_conn = 0;
        break;
    }
}

void ble_data_trans_hw_init(void)
{
    log_info("ble_data_trans_hw_init\n");

    /* ble_recv_cb 不清除，保留 ai_assistant_init() 中设置的回调 */
    ble_connected = 0;
    ble_conn = 0;

    le_device_db_init();
    ble_sm_setup_init(IO_CAPABILITY_NO_INPUT_NO_OUTPUT, SM_AUTHREQ_BONDING, 7, 0);
    att_server_init(profile_data, ble_att_read_cbk, ble_att_write_cbk);
    att_server_register_packet_handler(ble_conn_handler);
    hci_event_callback_set(&ble_conn_handler);
    le_l2cap_register_packet_handler(&ble_conn_handler);
    bt_ble_adv_enable(1);
}

int ble_data_trans_send(u8 *data, u16 len)
{
    if (!ble_conn || !data || len == 0) return -1;
    att_server_notify(ble_conn, BLE_TX_H, data, len);
    return 0;
}

u8 ble_data_trans_is_connected(void) { return ble_connected; }

void ble_data_trans_set_recv_cb(ble_data_recv_cb_t recv_cb) { ble_recv_cb = recv_cb; }

#endif
