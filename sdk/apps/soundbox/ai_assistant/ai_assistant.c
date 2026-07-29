#include "app_config.h"
#include "ai_assistant.h"
#include "bt_data_trans.h"
#include "protocol_parser.h"
#include "ble_data_trans.h"
#include "ai_assistant_ui.h"
#include "voice_assistant.h"
#include "string.h"
#include "system/timer.h"
#include "app_msg.h"
#include "app_task.h"
#include "key_event_deal.h"
#include "spi_lcd_st7305.h"
#include "asm/adc_api.h"
#include "asm/gpio.h"
#include "system/event.h"
#include "../touch/st3269.h"
#include "application/audio_dec_app.h"
#include "tone_player.h"
#include "application/audio_output_dac.h"
#include "asm/wdt.h"
#include "asm/audio_adc.h"
#include "system/os/os_api.h"

/* ADC句柄（在audio_enc.c中定义） */
extern struct audio_adc_hdl adc_hdl;
/* DAC句柄和默认通道（在audio_dec.c中定义） */
extern struct audio_dac_hdl dac_hdl;
extern struct audio_dac_channel default_dac;

#define LOG_TAG             "[AI_ASSISTANT]"
#define LOG_ERROR_ENABLE
#define LOG_DEBUG_ENABLE
#define LOG_INFO_ENABLE
#define LOG_CLI_ENABLE
#include "debug.h"

#define AI_ASSISTANT_TIMER_MS 100

static int ai_timer_handle = 0;

/* BLE 回调运行在 BT 栈上下文，不能直接操作 SPI LCD。
   将收到的文本暂存，由后台线程负责显示。 */
static volatile u8 text_pending = 0;
static char pending_text[256];

static void ai_assistant_on_text(char *text)
{
    log_info("AI text received: %s\n", text);
    strncpy(pending_text, text, sizeof(pending_text) - 1);
    pending_text[sizeof(pending_text) - 1] = '\0';
    text_pending = 1;
}

static void ai_assistant_on_voice(u8 *data, u16 len)
{
    log_info("AI voice data received: %d bytes\n", len);
    voice_assistant_play_tts(data, len);
    ai_assistant_ui_set_state(UI_STATE_PLAYING);
}

static void ai_assistant_on_cmd(u8 cmd, u8 *data, u16 len)
{
    log_info("AI command received: %d\n", cmd);
    
    switch (cmd) {
    case CMD_START_REC:
        voice_assistant_start_recording();
        ai_assistant_ui_set_state(UI_STATE_RECORDING);
        break;
        
    case CMD_STOP_REC:
        voice_assistant_stop_recording();
        ai_assistant_ui_set_state(UI_STATE_CONNECTED);
        break;
        
    case CMD_PLAY_TTS:
        break;
        
    case CMD_SET_VOLUME:
        break;
        
    case CMD_GET_STATUS:
        protocol_send_status(UI_STATE_CONNECTED, 100, 50);
        break;
        
    case CMD_RESET:
        ai_assistant_ui_clear();
        ai_assistant_ui_set_state(UI_STATE_IDLE);
        break;
        
    default:
        log_info("Unknown command: %d\n", cmd);
        break;
    }
}

static void ai_assistant_on_status(u8 status)
{
    log_info("AI status received: %d\n", status);
}

static void ai_assistant_on_recv_data(u8 *data, u16 len)
{
    log_info("AI recv data: %d bytes, cb=%p\n", len, protocol_parser_input);
    protocol_parser_input(data, len);
}

static void ai_assistant_on_voice_data(u8 *data, u16 len)
{
    protocol_send_voice(data, len);
}

static void ai_assistant_timer_handler(void *priv)
{
    static u8 last_connected = 0;
    u8 connected = bt_data_trans_is_connected() || ble_data_trans_is_connected();

    if (connected != last_connected) {
        last_connected = connected;
        if (connected) {
            log_info("Bluetooth connected\n");
            ai_assistant_ui_set_state(UI_STATE_CONNECTED);
            ai_assistant_ui_show_message("BLE connected", 0);
            protocol_send_event(EVENT_BT_CONNECTED, NULL, 0);
        } else {
            log_info("Bluetooth disconnected\n");
            ai_assistant_ui_set_state(UI_STATE_IDLE);
            ai_assistant_ui_show_message("BLE disconnected", 0);
            protocol_send_event(EVENT_BT_DISCONNECTED, NULL, 0);
        }
    }

    if (connected) {
        // ai_assistant_ui_update();  // 临时关闭定时刷新
    }
}

/* 扬声器测试：播放1kHz正弦波1秒 */
static int speaker_test_dec_evt_cb(void *priv, enum audio_dec_app_event event, int *param)
{
    struct audio_dec_sine_app_hdl *sine_dec = priv;
    switch (event) {
    case AUDIO_DEC_APP_EVENT_DEC_PROBE:
        audio_dec_sine_app_probe(sine_dec);
        if (!sine_dec->sin_maker) {
            return -ENOENT;
        }
        break;
    default:
        break;
    }
    return 0;
}

static void speaker_test(void)
{
    wdt_clear();
    struct audio_sin_param sin;
    sin.freq = 1000 * 512;   /* 1kHz = 1000 * 512 */
    sin.points = 16000;       /* 采样率16kHz, 1秒 */
    sin.win = 0;              /* 无正弦窗 */
    sin.decay = 100;          /* 100%音量 */

    /* 使能AXS2005B功放（PB0 = 低电平使能，SD引脚低电平有效） */
    gpio_set_direction(IO_PORTB_00, 0);  /* 输出模式 */
    gpio_set_output_value(IO_PORTB_00, 0); /* 低电平 = 使能 */

    /* 设置最大音量并取消静音 */
    audio_dac_vol_set(TYPE_DAC_AGAIN, BIT(0) | BIT(1), 30, 0);
    audio_dac_vol_set(TYPE_DAC_DGAIN, BIT(0) | BIT(1), 16384, 0);
    audio_dac_vol_mute(0, 0); /* 取消静音 */

    ai_assistant_ui_show_message("SPK TEST", 0);
    ai_assistant_ui_update();

    /* 使用抢占模式(mix=0)，让解码器自己管理DAC初始化 */
    struct audio_dec_sine_app_hdl *sine = audio_dec_sine_app_create_by_parm(&sin, 1, 0);
    wdt_clear();
    if (sine) {
        /* 设置事件回调，处理DEC_PROBE创建sin_maker */
        sine->dec->evt_cb = speaker_test_dec_evt_cb;
        sine->priv = sine;

        ai_assistant_ui_show_message("SPK OPEN", 0);
        ai_assistant_ui_update();
        audio_dec_sine_app_open(sine);

        /* 等待播放完成 */
        u32 wait = 0;
        while (sine->dec->decoder.state != DEC_STA_WAIT_STOP && wait < 200) {
            os_time_dly(1);
            wdt_clear();  /* 喂狗防止超时复位 */
            wait++;
        }
        audio_dec_sine_app_close(sine);
        ai_assistant_ui_show_message("SPK DONE", 0);
    } else {
        ai_assistant_ui_show_message("SPK FAIL", 0);
    }
    ai_assistant_ui_update();

    /* 关闭功放，恢复PB0为输入（高电平=关闭） */
    gpio_set_output_value(IO_PORTB_00, 1); /* 高电平 = 关闭 */
    gpio_set_direction(IO_PORTB_00, 1);  /* 输入模式 */
    wdt_clear();
}

/* 录音回放测试：录制MIC音频1.5秒后通过扬声器播放 */
#define REC_SAMPLE_RATE  16000
#define REC_DURATION_MS  1500  /* 1.5秒 */
#define REC_NUM_SAMPLES  (REC_SAMPLE_RATE * REC_DURATION_MS / 1000)
#define REC_BUF_SIZE     (REC_NUM_SAMPLES * sizeof(s16))

static s16 rec_buf[REC_NUM_SAMPLES];
static volatile u32 rec_write_idx;
static volatile u8 rec_complete;

static void rec_output_handler(void *priv, s16 *data, int len)
{
    int samples = len / sizeof(s16);
    /* 写入录音缓冲区，防止溢出 */
    for (int i = 0; i < samples && rec_write_idx < REC_NUM_SAMPLES; i++) {
        rec_buf[rec_write_idx++] = data[i];
    }
}

static void record_playback_test(void)
{
    wdt_clear();

    /* ---- 第一阶段：录音 ---- */
    struct adc_mic_ch mic_ch;
    struct audio_adc_output_hdl mic_output;
    memset(&mic_ch, 0, sizeof(mic_ch));
    memset(&mic_output, 0, sizeof(mic_output));
    rec_write_idx = 0;
    rec_complete = 0;

    ai_assistant_ui_show_message("REC START", 0);
    ai_assistant_ui_update();

    /* 打开MIC通道（右声道，MICR引脚） */
    u8 mic_buf[256 * 2 * 2];  /* 256 samples * 2 bytes * 2 buffers */
    int ret = audio_adc_mic_open(&mic_ch, AUDIO_ADC_MIC_R, &adc_hdl);
    if (ret) {
        ai_assistant_ui_show_message("REC FAIL", 0);
        ai_assistant_ui_update();
        return;
    }
    wdt_clear();
    audio_adc_mic_set_sample_rate(&mic_ch, REC_SAMPLE_RATE);
    audio_adc_mic_set_gain(&mic_ch, 5);
    audio_adc_mic_set_buffs(&mic_ch, (s16 *)mic_buf, 256 * 2, 2);

    mic_output.handler = rec_output_handler;
    mic_output.priv = NULL;
    audio_adc_add_output_handler(&adc_hdl, &mic_output);
    audio_adc_mic_start(&mic_ch);

    /* 等待录音完成 */
    u32 wait = 0;
    char line[32];
    while (rec_write_idx < REC_NUM_SAMPLES && wait < 200) {
        os_time_dly(1);
        wdt_clear();
        wait++;
        if (wait % 10 == 0) {
            snprintf(line, sizeof(line), "REC %d%%", rec_write_idx * 100 / REC_NUM_SAMPLES);
            ai_assistant_ui_show_message(line, 0);
            ai_assistant_ui_update();
        }
    }
    rec_complete = 1;

    /* 关闭MIC */
    audio_adc_mic_close(&mic_ch);
    audio_adc_del_output_handler(&adc_hdl, &mic_output);

    u32 recorded_samples = rec_write_idx;
    ai_assistant_ui_show_message("REC DONE", 0);
    ai_assistant_ui_update();
    wdt_clear();

    /* ---- 第二阶段：回放 ---- */
    ai_assistant_ui_show_message("PLAY START", 0);
    ai_assistant_ui_update();

    /* 使能AXS2005B功放 */
    gpio_set_direction(IO_PORTB_00, 0);
    gpio_set_output_value(IO_PORTB_00, 0);

    /* 打开DAC并启动输出 */
    audio_dac_vol_set(TYPE_DAC_AGAIN, BIT(0) | BIT(1), 30, 0);
    audio_dac_vol_set(TYPE_DAC_DGAIN, BIT(0) | BIT(1), 16384, 0);
    audio_dac_vol_mute(0, 0);
    dac_power_on();
    wdt_clear();
    app_audio_output_start();
    wdt_clear();

    /* 写入录音数据到DAC（分块写入，每块256样本） */
#define PLAY_CHUNK  256
    u32 written = 0;
    s16 play_chunk[PLAY_CHUNK];
    while (written < recorded_samples) {
        u32 chunk = recorded_samples - written;
        if (chunk > PLAY_CHUNK) chunk = PLAY_CHUNK;
        /* 复制到临时缓冲区（DAC需要持续写入） */
        memcpy(play_chunk, &rec_buf[written], chunk * sizeof(s16));
        int ret = audio_dac_write(&default_dac, play_chunk, chunk * sizeof(s16));
        if (ret > 0) {
            written += ret / sizeof(s16);
        }
        wdt_clear();
        /* 显示播放进度 */
        if (written % (REC_SAMPLE_RATE / 4) == 0) {
            snprintf(line, sizeof(line), "PLAY %d%%", written * 100 / recorded_samples);
            ai_assistant_ui_show_message(line, 0);
            ai_assistant_ui_update();
        }
    }

    /* 等待DAC播放完成 */
    os_time_dly(15);  /* 约150ms让DAC输出完 */

    ai_assistant_ui_show_message("PLAY DONE", 0);
    ai_assistant_ui_update();

    /* 关闭功放 */
    gpio_set_output_value(IO_PORTB_00, 1);
    gpio_set_direction(IO_PORTB_00, 1);
    wdt_clear();
}

static void ai_assistant_bg_thread(void *priv);

void ai_assistant_init(void)
{
    log_info("ai_assistant_init\n");
    
    sys_key_event_enable();  /* 启用按键事件，防止任务切换时被禁用 */

    bt_data_trans_init(ai_assistant_on_recv_data);
    ble_data_trans_set_recv_cb(ai_assistant_on_recv_data);
    protocol_parser_init(ai_assistant_on_text, ai_assistant_on_voice,
                        ai_assistant_on_cmd, ai_assistant_on_status);
    ai_assistant_ui_init();
    voice_assistant_init(ai_assistant_on_voice_data);
    
#if TCFG_TOUCH_ST3269_ENABLE
    {
        int ret = st3269_init();  /* 初始化触控IC */
        if (ret == 0) {
            u8 chip_id = st3269_get_chip_id();
            char msg[32];
            if (chip_id != 0 && chip_id != 0xFF) {
                snprintf(msg, sizeof(msg), "TP ID=0x%02X", chip_id);
            } else {
                snprintf(msg, sizeof(msg), "TP OK no ID");
            }
            ai_assistant_ui_show_message(msg, 0);
        } else {
            ai_assistant_ui_show_message("TP FAIL", 0);
        }
        ai_assistant_ui_update();
    }
#endif
    
    /* 启动后台线程负责 BLE 消息显示和 UI 刷新，不占用 APP_BT_TASK。
       优先级设为 1（与 app_core 同级），避免抢占蓝牙协议栈任务。 */
    os_task_create(ai_assistant_bg_thread, NULL, 1, 4096, 64, "ai_assist");

    ai_timer_handle = sys_timer_add(NULL, ai_assistant_timer_handler, AI_ASSISTANT_TIMER_MS);
    
    ai_assistant_ui_set_state(UI_STATE_IDLE);
    ai_assistant_ui_update();  /* 显示初始界面 */
}

void ai_assistant_deinit(void)
{
    log_info("ai_assistant_deinit\n");
    
    sys_timer_del(ai_timer_handle);
    voice_assistant_deinit();
    ai_assistant_ui_deinit();
    protocol_parser_init(NULL, NULL, NULL, NULL);
    bt_data_trans_deinit();
}

/* 后台线程：独立运行 AI 助手 UI 刷新和 BLE 文本显示，
   不再依赖 APP_AI_ASSISTANT_TASK，让 APP_BT_TASK 正常运行蓝牙协议栈。 */
static void ai_assistant_bg_thread(void *priv)
{
    int counter = 0;

    while (1) {
        /* BLE 回调中暂存的文本消息，在线程中安全显示 */
        if (text_pending) {
            text_pending = 0;
            log_info("AI thread: showing text='%s'\n", pending_text);
            ai_assistant_ui_show_message(pending_text, 0);
        }

        /* 每 50ms 读取触控坐标 */
        counter++;
        if (counter % 5 == 0) {
            u16 touch_x = 0, touch_y = 0;
            int ret = st3269_read_touch(&touch_x, &touch_y);
            if (ret > 0) {
                ai_assistant_ui_show_touch(touch_x, touch_y);
            }
        }

        os_time_dly(1);  /* ~10ms */
    }
}

void ai_assistant_main_loop(void)
{
    int msg[16];
    int counter = 0;
    while (1) {
        app_task_get_msg(msg, ARRAY_SIZE(msg), 1);  /* 直接返回，不阻塞 */
        switch (msg[0]) {
        case APP_MSG_SYS_EVENT: {
            struct sys_event *event = (struct sys_event *)(&msg[1]);
            if (event->type == SYS_KEY_EVENT && !event->consumed) {
                struct key_event *key = &event->u.key;
                const char *name = "?";
                switch (key->event) {
                case KEY_MUSIC_PP:   name = "PWR"; break;
                case KEY_VOL_UP:     name = "V+"; break;
                case KEY_VOL_DOWN:   name = "V-"; break;
                case KEY_POWER_ON:   name = "PWR_ON"; break;
                case KEY_POWEROFF:   name = "PWR_OFF"; break;
                }
                char key_msg[64];
                snprintf(key_msg, sizeof(key_msg), "%s v=%d e=%d", name, key->value, key->event);
                ai_assistant_ui_show_message(key_msg, 0);
                /* 电源键→扬声器测试，音量+→录音回放测试 */
                if (key->event == KEY_VOL_UP) {
                    /* record_playback_test disabled */
                } else {
                    /* speaker_test disabled */
                }
            }
            app_common_key_msg_deal(event);
            break;
        }
        default:
            break;
        }
        /* 阻止任务切换：防止系统切到休眠任务导致关机 */
        if (app_task_exitting()) {
            app_curr_task = APP_AI_ASSISTANT_TASK;
        }
        os_time_dly(1);  /* ~10ms */
    }
}

void ai_assistant_send_text(char *text)
{
    protocol_send_text(text);
}

void ai_assistant_send_voice(u8 *data, u16 len)
{
    protocol_send_voice(data, len);
}