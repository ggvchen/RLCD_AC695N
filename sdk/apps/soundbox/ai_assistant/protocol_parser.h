#ifndef PROTOCOL_PARSER_H
#define PROTOCOL_PARSER_H

#include "typedef.h"

#define PROTOCOL_MAGIC      0xAA
#define PROTOCOL_VERSION    0x01

#define MSG_TYPE_TEXT       0x01
#define MSG_TYPE_VOICE      0x02
#define MSG_TYPE_STATUS     0x03
#define MSG_TYPE_CMD        0x04
#define MSG_TYPE_TTS        0x05
#define MSG_TYPE_EVENT      0x06

#define CMD_START_REC       0x01
#define CMD_STOP_REC        0x02
#define CMD_PLAY_TTS        0x03
#define CMD_SET_VOLUME      0x04
#define CMD_GET_STATUS      0x05
#define CMD_RESET           0x06

#define STATUS_IDLE         0x00
#define STATUS_CONNECTED    0x01
#define STATUS_RECORDING    0x02
#define STATUS_PLAYING      0x03
#define STATUS_ERROR        0xFF

#define EVENT_BT_CONNECTED  0x01
#define EVENT_BT_DISCONNECTED 0x02
#define EVENT_BUTTON_PRESS  0x03
#define EVENT_TOUCH         0x04

typedef struct {
    u8 magic;
    u8 version;
    u8 type;
    u8 reserved;
    u16 len;
} protocol_header_t;

typedef struct {
    u8 cmd;
    u8 data[32];
} cmd_message_t;

typedef struct {
    u8 status;
    u8 battery;
    u8 volume;
} status_message_t;

typedef void (*protocol_text_cb_t)(char *text);
typedef void (*protocol_voice_cb_t)(u8 *data, u16 len);
typedef void (*protocol_cmd_cb_t)(u8 cmd, u8 *data, u16 len);
typedef void (*protocol_status_cb_t)(u8 status);

void protocol_parser_init(protocol_text_cb_t text_cb, protocol_voice_cb_t voice_cb,
                          protocol_cmd_cb_t cmd_cb, protocol_status_cb_t status_cb);
int protocol_parser_input(u8 *data, u16 len);
int protocol_send_text(char *text);
int protocol_send_voice(u8 *data, u16 len);
int protocol_send_status(u8 status, u8 battery, u8 volume);
int protocol_send_cmd(u8 cmd, u8 *data, u16 len);
int protocol_send_event(u8 event, u8 *data, u16 len);

#endif