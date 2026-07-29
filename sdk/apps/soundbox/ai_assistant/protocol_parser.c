#include "app_config.h"
#include "protocol_parser.h"
#include "bt_data_trans.h"
#include "string.h"

#define LOG_TAG             "[PROTOCOL]"
#define LOG_ERROR_ENABLE
#define LOG_DEBUG_ENABLE
#define LOG_INFO_ENABLE
#define LOG_CLI_ENABLE
#include "debug.h"

static protocol_text_cb_t text_cb = NULL;
static protocol_voice_cb_t voice_cb = NULL;
static protocol_cmd_cb_t cmd_cb = NULL;
static protocol_status_cb_t status_cb = NULL;


#define BUFFER_SIZE 2048
static u8 recv_buffer[BUFFER_SIZE];
static u16 recv_len = 0;

void protocol_parser_init(protocol_text_cb_t t_cb, protocol_voice_cb_t v_cb,
                          protocol_cmd_cb_t c_cb, protocol_status_cb_t s_cb)
{
    text_cb = t_cb;
    voice_cb = v_cb;
    cmd_cb = c_cb;
    status_cb = s_cb;
    recv_len = 0;
    memset(recv_buffer, 0, BUFFER_SIZE);
}

static int protocol_build_packet(u8 type, u8 *payload, u16 payload_len, u8 *out_buf, u16 *out_len)
{
    if (!payload || !out_buf || !out_len) return -1;
    
    protocol_header_t *hdr = (protocol_header_t *)out_buf;
    hdr->magic = PROTOCOL_MAGIC;
    hdr->version = PROTOCOL_VERSION;
    hdr->type = type;
    hdr->reserved = 0;
    hdr->len = payload_len;
    
    if (payload_len > 0 && payload) {
        memcpy(out_buf + sizeof(protocol_header_t), payload, payload_len);
    }
    
    *out_len = sizeof(protocol_header_t) + payload_len;
    return 0;
}

int protocol_send_text(char *text)
{
    if (!text || !bt_data_trans_is_connected()) return -1;
    
    u8 buf[1024];
    u16 len;
    protocol_build_packet(MSG_TYPE_TEXT, (u8 *)text, strlen(text), buf, &len);
    return bt_data_trans_send(buf, len);
}

int protocol_send_voice(u8 *data, u16 len)
{
    if (!data || !bt_data_trans_is_connected()) return -1;
    
    u8 buf[1024];
    u16 out_len;
    protocol_build_packet(MSG_TYPE_VOICE, data, len > 999 ? 999 : len, buf, &out_len);
    return bt_data_trans_send(buf, out_len);
}

int protocol_send_status(u8 status, u8 battery, u8 volume)
{
    if (!bt_data_trans_is_connected()) return -1;
    
    status_message_t msg = {status, battery, volume};
    u8 buf[64];
    u16 len;
    protocol_build_packet(MSG_TYPE_STATUS, (u8 *)&msg, sizeof(msg), buf, &len);
    return bt_data_trans_send(buf, len);
}

int protocol_send_cmd(u8 cmd, u8 *data, u16 len)
{
    if (!bt_data_trans_is_connected()) return -1;
    
    u8 payload[64];
    payload[0] = cmd;
    if (data && len > 0) {
        memcpy(payload + 1, data, len > 62 ? 62 : len);
    }
    
    u8 buf[128];
    u16 out_len;
    protocol_build_packet(MSG_TYPE_CMD, payload, len + 1, buf, &out_len);
    return bt_data_trans_send(buf, out_len);
}

int protocol_send_event(u8 event, u8 *data, u16 len)
{
    if (!bt_data_trans_is_connected()) return -1;
    
    u8 payload[64];
    payload[0] = event;
    if (data && len > 0) {
        memcpy(payload + 1, data, len > 62 ? 62 : len);
    }
    
    u8 buf[128];
    u16 out_len;
    protocol_build_packet(MSG_TYPE_EVENT, payload, len + 1, buf, &out_len);
    return bt_data_trans_send(buf, out_len);
}

static void protocol_process_packet(u8 *data, u16 len)
{
    if (len < sizeof(protocol_header_t)) return;
    
    protocol_header_t *hdr = (protocol_header_t *)data;
    if (hdr->magic != PROTOCOL_MAGIC || hdr->version != PROTOCOL_VERSION) {
        log_info("Invalid protocol packet\n");
        return;
    }
    
    u8 *payload = data + sizeof(protocol_header_t);
    u16 payload_len = hdr->len;
    
    switch (hdr->type) {
    case MSG_TYPE_TEXT:
        if (text_cb && payload_len > 0) {
            /* 使用全局缓冲区而非局部数组，避免 BT 栈上下文溢出 */
            static char text_buf[256];
            if (payload_len < sizeof(text_buf)) {
                memcpy(text_buf, payload, payload_len);
                text_buf[payload_len] = '\0';
                text_cb(text_buf);
            }
        }
        break;
        
    case MSG_TYPE_VOICE:
        if (voice_cb && payload_len > 0) {
            voice_cb(payload, payload_len);
        }
        break;
        
    case MSG_TYPE_CMD:
        if (cmd_cb && payload_len > 0) {
            u8 cmd = payload[0];
            cmd_cb(cmd, payload + 1, payload_len - 1);
        }
        break;
        
    case MSG_TYPE_STATUS:
        if (status_cb && payload_len >= sizeof(status_message_t)) {
            status_message_t *status = (status_message_t *)payload;
            status_cb(status->status);
        }
        break;
        
    default:
        log_info("Unknown message type: %d\n", hdr->type);
        break;
    }
}

int protocol_parser_input(u8 *data, u16 len)
{
    if (!data || len == 0) return -1;

    for (u16 i = 0; i < len; i++) {
        if (recv_len >= BUFFER_SIZE) {
            recv_len = 0;
        }
        recv_buffer[recv_len++] = data[i];

        while (recv_len >= sizeof(protocol_header_t)) {
            protocol_header_t *hdr = (protocol_header_t *)recv_buffer;
            u16 total_len = sizeof(protocol_header_t) + hdr->len;

            if (hdr->magic != PROTOCOL_MAGIC || hdr->version != PROTOCOL_VERSION) {
                memmove(recv_buffer, recv_buffer + 1, --recv_len);
                continue;
            }

            if (recv_len >= total_len) {
                protocol_process_packet(recv_buffer, total_len);
                memmove(recv_buffer, recv_buffer + total_len, recv_len - total_len);
                recv_len -= total_len;
            } else {
                break;
            }
        }
    }

    return 0;
}