#ifndef AI_ASSISTANT_H
#define AI_ASSISTANT_H

#include "typedef.h"

void ai_assistant_init(void);
void ai_assistant_deinit(void);
void ai_assistant_main_loop(void);
void ai_assistant_send_text(char *text);
void ai_assistant_send_voice(u8 *data, u16 len);

#endif