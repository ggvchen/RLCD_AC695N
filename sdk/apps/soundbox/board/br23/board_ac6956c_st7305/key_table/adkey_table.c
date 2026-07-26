#include "key_event_deal.h"
#include "key_driver.h"
#include "app_config.h"
#include "board_config.h"
#include "app_task.h"

#ifdef CONFIG_BOARD_AC6956C_ST7305
/***********************************************************
 *  AC6956C_ST7305 ADKEY 表
 *  PA3 + 100K 上拉，3 键识别：
 *    KEY_AD0 (0Ω)    -> 电源/播放暂停
 *    KEY_AD1 (50KΩ)  -> 音量+
 *    KEY_AD2 (100KΩ) -> 音量-
 ***********************************************************/

#if TCFG_APP_BT_EN
const u16 bt_key_ad_table[KEY_AD_NUM_MAX][KEY_EVENT_MAX] = {
    // AD值偏移：实际测得AD值=1/2/3对应电源/音量+/音量-
    [0] = { KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
    // value=1  电源键   短按=播放暂停/挂断   长按=关机
    [1] = {
        KEY_MUSIC_PP,		KEY_POWEROFF,		KEY_POWEROFF_HOLD,	KEY_NULL,	KEY_CALL_LAST_NO,	KEY_NULL
    },
    // value=2  音量+    短按=音量+    长按=音量持续+
    [2] = {
        KEY_VOL_UP,			KEY_VOL_UP,			KEY_VOL_UP,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    // value=3  音量-    短按=音量-    长按=音量持续-
    [3] = {
        KEY_VOL_DOWN,		KEY_VOL_DOWN,		KEY_VOL_DOWN,		KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [4] = { KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
};
#endif

#if TCFG_APP_FM_EN
const u16 fm_key_ad_table[KEY_AD_NUM_MAX][KEY_EVENT_MAX] = {
    [0] = {
        KEY_MUSIC_PP,		KEY_POWEROFF,		KEY_POWEROFF_HOLD,	KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [1] = {
        KEY_VOL_UP,			KEY_VOL_UP,			KEY_VOL_UP,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [2] = {
        KEY_VOL_DOWN,		KEY_VOL_DOWN,		KEY_VOL_DOWN,		KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [3] = { KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
    [4] = { KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
};
#endif

#if TCFG_APP_LINEIN_EN
const u16 linein_key_ad_table[KEY_AD_NUM_MAX][KEY_EVENT_MAX] = {
    [0] = {
        KEY_MUSIC_PP,		KEY_POWEROFF,		KEY_POWEROFF_HOLD,	KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [1] = {
        KEY_VOL_UP,			KEY_VOL_UP,			KEY_VOL_UP,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [2] = {
        KEY_VOL_DOWN,		KEY_VOL_DOWN,		KEY_VOL_DOWN,		KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [3] = { KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
    [4] = { KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
};
#endif

#if TCFG_APP_MUSIC_EN
const u16 music_key_ad_table[KEY_AD_NUM_MAX][KEY_EVENT_MAX] = {
    [0] = {
        KEY_MUSIC_PP,		KEY_POWEROFF,		KEY_POWEROFF_HOLD,	KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [1] = {
        KEY_VOL_UP,			KEY_VOL_UP,			KEY_VOL_UP,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [2] = {
        KEY_VOL_DOWN,		KEY_VOL_DOWN,		KEY_VOL_DOWN,		KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [3] = { KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
    [4] = { KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
};
#endif

#if TCFG_APP_RECORD_EN
const u16 record_key_ad_table[KEY_AD_NUM_MAX][KEY_EVENT_MAX] = {
    [0] = {
        KEY_MUSIC_PP,		KEY_POWEROFF,		KEY_POWEROFF_HOLD,	KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [1] = {
        KEY_VOL_UP,			KEY_VOL_UP,			KEY_VOL_UP,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [2] = {
        KEY_VOL_DOWN,		KEY_VOL_DOWN,		KEY_VOL_DOWN,		KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [3] = { KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
    [4] = { KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
};
#endif

#if TCFG_APP_RTC_EN
const u16 rtc_key_ad_table[KEY_AD_NUM_MAX][KEY_EVENT_MAX] = {
    [0] = {
        KEY_MUSIC_PP,		KEY_POWEROFF,		KEY_POWEROFF_HOLD,	KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [1] = {
        KEY_VOL_UP,			KEY_VOL_UP,			KEY_VOL_UP,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [2] = {
        KEY_VOL_DOWN,		KEY_VOL_DOWN,		KEY_VOL_DOWN,		KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [3] = { KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
    [4] = { KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
};
#endif

const u16 ai_assistant_key_ad_table[KEY_AD_NUM_MAX][KEY_EVENT_MAX] = {
    [0] = { KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },  // value=0, 未使用
    [1] = { // power button (0Ω), key->value=1
        KEY_MUSIC_PP,		KEY_POWEROFF,		KEY_POWEROFF_HOLD,	KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [2] = { // volume+ (50KΩ), key->value=2
        KEY_VOL_UP,			KEY_VOL_UP,			KEY_VOL_UP,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [3] = { // volume- (100KΩ), key->value=3
        KEY_VOL_DOWN,		KEY_VOL_DOWN,		KEY_VOL_DOWN,		KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [4] = { KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
};

const u16 idle_key_ad_table[KEY_AD_NUM_MAX][KEY_EVENT_MAX] = {
    [0] = { KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
    [1] = {
        KEY_NULL,			KEY_POWER_ON,		KEY_POWER_ON_HOLD,	KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [2] = { KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
    [3] = { KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
    [4] = { KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
};

#endif /* CONFIG_BOARD_AC6956C_ST7305 */
