#ifndef BT_DATA_TRANS_H
#define BT_DATA_TRANS_H

#include "typedef.h"

#define BT_TRANS_MAX_DATA_LEN    1024

typedef void (*bt_data_recv_cb_t)(u8 *data, u16 len);

void bt_data_trans_init(bt_data_recv_cb_t recv_cb);
int bt_data_trans_send(u8 *data, u16 len);
u8 bt_data_trans_is_connected(void);
void bt_data_trans_deinit(void);

#endif