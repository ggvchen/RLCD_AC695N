#include "app_config.h"
#include "voice_assistant.h"
#include "system/includes.h"
#include "system/timer.h"
#include "string.h"

#define LOG_TAG             "[VOICE]"
#define LOG_ERROR_ENABLE
#define LOG_DEBUG_ENABLE
#define LOG_INFO_ENABLE
#define LOG_CLI_ENABLE
#include "debug.h"

#define REC_BUFFER_SIZE     2048
#define REC_SAMPLE_RATE     16000
#define REC_CHANNELS        1
#define REC_BITS            16

static voice_data_cb_t data_cb = NULL;
static u8 is_recording = 0;
static u8 is_playing = 0;
static u8 rec_buffer[REC_BUFFER_SIZE];
static int rec_timer_handle = 0;

/* TODO: 音频录制和播放的桩函数，后续接入SDK音频框架 */
static int audio_rec_start(void) { return 0; }
static int audio_rec_stop(void) { return 0; }
static int audio_rec_read(u8 *buf, int len) { return 0; }

static void voice_rec_timer_handler(void *priv)
{
    if (!is_recording || !data_cb) return;
    
    int bytes_read = audio_rec_read(rec_buffer, REC_BUFFER_SIZE);
    if (bytes_read > 0) {
        data_cb(rec_buffer, bytes_read);
    }
}

void voice_assistant_init(voice_data_cb_t cb)
{
    log_info("voice_assistant_init\n");
    data_cb = cb;
    is_recording = 0;
    is_playing = 0;
}

void voice_assistant_deinit(void)
{
    voice_assistant_stop_recording();
    voice_assistant_stop_playback();
    data_cb = NULL;
}

int voice_assistant_start_recording(void)
{
    if (is_recording) return 0;
    
    log_info("voice_assistant_start_recording\n");
    
    audio_rec_start();
    is_recording = 1;
    
    rec_timer_handle = sys_timer_add(NULL, voice_rec_timer_handler, 100);
    
    return 0;
}

int voice_assistant_stop_recording(void)
{
    if (!is_recording) return 0;
    
    log_info("voice_assistant_stop_recording\n");
    
    is_recording = 0;
    sys_timer_del(rec_timer_handle);
    audio_rec_stop();
    
    return 0;
}

int voice_assistant_play_tts(u8 *data, u16 len)
{
    if (!data || len == 0) return -1;
    
    log_info("voice_assistant_play_tts: %d bytes\n", len);
    
    is_playing = 1;
    
    return 0;
}

int voice_assistant_stop_playback(void)
{
    log_info("voice_assistant_stop_playback\n");
    is_playing = 0;
    return 0;
}

u8 voice_assistant_is_recording(void)
{
    return is_recording;
}

u8 voice_assistant_is_playing(void)
{
    return is_playing;
}