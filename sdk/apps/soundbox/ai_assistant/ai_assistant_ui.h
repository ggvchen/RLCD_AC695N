#ifndef AI_ASSISTANT_UI_H
#define AI_ASSISTANT_UI_H

#include "typedef.h"

#define UI_MAX_LINES        15
#define UI_LINE_WIDTH       25
#define UI_FONT_HEIGHT      16
#define UI_FONT_WIDTH       12

#define UI_COLOR_WHITE      0xFF
#define UI_COLOR_BLACK      0x00

typedef enum {
    UI_STATE_IDLE,
    UI_STATE_CONNECTING,
    UI_STATE_CONNECTED,
    UI_STATE_RECORDING,
    UI_STATE_PLAYING,
    UI_STATE_ERROR,
} ui_state_t;

void ai_assistant_ui_init(void);
void ai_assistant_ui_deinit(void);
void ai_assistant_ui_set_state(ui_state_t state);
void ai_assistant_ui_show_message(char *text, u8 is_user);
void ai_assistant_ui_clear(void);
void ai_assistant_ui_update(void);
void ai_assistant_ui_show_touch(u16 x, u16 y);

#endif