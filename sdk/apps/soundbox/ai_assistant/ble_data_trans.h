#ifndef BLE_DATA_TRANS_H
#define BLE_DATA_TRANS_H

#include "typedef.h"

typedef void (*ble_data_recv_cb_t)(u8 *data, u16 len);

void ble_data_trans_hw_init(void);
void ble_data_trans_set_recv_cb(ble_data_recv_cb_t recv_cb);
int ble_data_trans_send(u8 *data, u16 len);
u8 ble_data_trans_is_connected(void);

#endif