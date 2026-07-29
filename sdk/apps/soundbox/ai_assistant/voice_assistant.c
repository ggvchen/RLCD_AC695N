#include "app_config.h"
#include "voice_assistant.h"
#include "system/includes.h"
#include "system/timer.h"
#include "string.h"
#include "asm/adc_api.h"
#include "asm/audio_adc.h"
#include "dac.h"
#include "asm/wdt.h"
#include "application/audio_dec_app.h"

#define LOG_TAG             "[VOICE]"
#define LOG_ERROR_ENABLE
#define LOG_INFO_ENABLE
#define LOG_CLI_ENABLE
#include "debug.h"

extern struct audio_adc_hdl adc_hdl;
extern struct audio_dac_hdl dac_hdl;
extern struct audio_dac_channel default_dac;

/* forwards */
static void voice_rec_timer_handler(void *priv);
static void tts_timer_handler(void *priv);

#define REC_SAMPLE_RATE     16000
#define REC_CHUNK_MS        100
#define REC_CHUNK_SAMPLES   (REC_SAMPLE_RATE * REC_CHUNK_MS / 1000)

static voice_data_cb_t data_cb = NULL;
static u8 is_recording = 0;
static u8 is_playing = 0;
static int rec_timer_handle = 0;

static s16 adc_dma_buf[REC_CHUNK_SAMPLES * 2];
static s16 rec_ring[REC_CHUNK_SAMPLES];
static volatile u32 rec_wr;

static struct adc_mic_ch mic_ch;
static struct audio_adc_output_hdl mic_out;
static u8 mic_open = 0;

static void rec_handler(void *priv, s16 *data, int len)
{
    int n = len / sizeof(s16);
    for (int i = 0; i < n && rec_wr < REC_CHUNK_SAMPLES; i++)
        rec_ring[rec_wr++] = data[i];
}

static int aud_rec_start(void)
{
    if (mic_open) return 0;
    memset(&mic_ch, 0, sizeof(mic_ch));
    memset(&mic_out, 0, sizeof(mic_out));
    rec_wr = 0;
    if (audio_adc_mic_open(&mic_ch, AUDIO_ADC_MIC_R, &adc_hdl)) return -1;
    audio_adc_mic_set_sample_rate(&mic_ch, REC_SAMPLE_RATE);
    audio_adc_mic_set_gain(&mic_ch, 5);
    audio_adc_mic_set_buffs(&mic_ch, adc_dma_buf, REC_CHUNK_SAMPLES, 2);
    mic_out.handler = rec_handler;
    audio_adc_add_output_handler(&adc_hdl, &mic_out);
    audio_adc_mic_start(&mic_ch);
    mic_open = 1;
    return 0;
}

static int aud_rec_stop(void)
{
    if (!mic_open) return 0;
    audio_adc_mic_close(&mic_ch);
    audio_adc_del_output_handler(&adc_hdl, &mic_out);
    mic_open = 0;
    return 0;
}

static int aud_rec_read(u8 *buf, int max_len)
{
    if (!mic_open || rec_wr == 0) return 0;
    int bytes = rec_wr * sizeof(s16);
    if (bytes > max_len) bytes = max_len;
    memcpy(buf, (u8 *)rec_ring, bytes);
    rec_wr = 0;
    return bytes;
}

static void voice_rec_timer_handler(void *priv)
{
    if (!is_recording || !data_cb) return;
    u8 chunk[REC_CHUNK_SAMPLES * sizeof(s16)];
    int n = aud_rec_read(chunk, sizeof(chunk));
    if (n > 0) data_cb(chunk, n);
}

#define TTS_BUF_MAX  4096
static u8 tts_buf[TTS_BUF_MAX];
static volatile u16 tts_wr, tts_rd;
static int tts_timer_handle = 0;

static void tts_timer_handler(void *priv)
{
    if (!is_playing) return;
    u16 avail;
    local_irq_disable();
    if (tts_rd <= tts_wr) avail = tts_wr - tts_rd;
    else avail = TTS_BUF_MAX - tts_rd + tts_wr;
    local_irq_enable();
    if (avail == 0) return;
    u16 c = avail > 1024 ? 1024 : avail;
    u8 t[1024];
    for (u16 i = 0; i < c; i++) { t[i] = tts_buf[tts_rd]; tts_rd = (tts_rd + 1) % TTS_BUF_MAX; }
    audio_dac_write(&default_dac, t, c);
    wdt_clear();
}

void voice_assistant_init(voice_data_cb_t cb)
{
    data_cb = cb;
    is_recording = is_playing = 0;
    mic_open = 0;
    tts_wr = tts_rd = 0;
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
    aud_rec_start();
    is_recording = 1;
    rec_timer_handle = sys_timer_add(NULL, voice_rec_timer_handler, 100);
    return 0;
}

int voice_assistant_stop_recording(void)
{
    if (!is_recording) return 0;
    is_recording = 0;
    sys_timer_del(rec_timer_handle); rec_timer_handle = 0;
    aud_rec_stop();
    return 0;
}

int voice_assistant_play_tts(u8 *data, u16 len)
{
    if (!data || len == 0) return -1;
    local_irq_disable();
    for (u16 i = 0; i < len; i++) {
        u16 n = (tts_wr + 1) % TTS_BUF_MAX;
        if (n == tts_rd) break;
        tts_buf[tts_wr] = data[i]; tts_wr = n;
    }
    local_irq_enable();
    if (!is_playing) {
        is_playing = 1;
        dac_power_on();
        app_audio_output_start();
        tts_timer_handle = sys_timer_add(NULL, tts_timer_handler, 10);
    }
    return 0;
}

int voice_assistant_stop_playback(void)
{
    is_playing = 0;
    if (tts_timer_handle) { sys_timer_del(tts_timer_handle); tts_timer_handle = 0; }
    tts_wr = tts_rd = 0;
    return 0;
}

u8 voice_assistant_is_recording(void) { return is_recording; }
u8 voice_assistant_is_playing(void)  { return is_playing; }
