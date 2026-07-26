#ifndef VOICE_ASSISTANT_H
#define VOICE_ASSISTANT_H

#include "typedef.h"

typedef void (*voice_data_cb_t)(u8 *data, u16 len);

void voice_assistant_init(voice_data_cb_t data_cb);
void voice_assistant_deinit(void);
int voice_assistant_start_recording(void);
int voice_assistant_stop_recording(void);
int voice_assistant_play_tts(u8 *data, u16 len);
int voice_assistant_stop_playback(void);
u8 voice_assistant_is_recording(void);
u8 voice_assistant_is_playing(void);

#endif