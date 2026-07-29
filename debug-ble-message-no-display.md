# Debug Session: ble-message-no-display

## Symptom
BLE 已连接，设备屏幕能显示连接状态，但浏览器发送文本消息后屏幕不显示消息。

## Hypotheses
1. BLE 写入回调 `ble_att_write_cbk` 未被触发（handle/特征错误）
2. 协议解析器收到数据但未成功调用 `text_cb`（协议格式/长度检查问题）
3. `ai_assistant_on_text` 未正确设置 `text_pending` 标志
4. 主循环未检测到 `text_pending`（被阻塞或错过）
5. UI 刷新函数被调用但 LCD 操作失败

## Status
[CLOSED - FIXED]

用户确认：BLE 文本消息已能在设备屏幕上正常显示。

## Evidence
- 连接后发送文本，屏幕显示 `D W=1 R=1 T=1 L=0`（每次发送 W/R/T 各加 1，L 始终为 0）
- 结论 1：BLE 写入、数据接收、协议解析文本均正常。
- 结论 2：主循环从未被调度；[app_main.c](file:///e:/AI/rlcd/RLCD_AC695N/sdk/apps/soundbox/app_main.c) 启动时把 `app_curr_task` 设成了 `APP_BT_TASK`，导致 `ai_assistant_main_loop` 根本没进入。

## Fix
- [app_main.c](file:///e:/AI/rlcd/RLCD_AC695N/sdk/apps/soundbox/app_main.c) 保持启动任务为 `APP_BT_TASK`，让蓝牙协议栈正常初始化、BLE 广播正常开启。
- [ai_assistant.c](file:///e:/AI/rlcd/RLCD_AC695N/sdk/apps/soundbox/ai_assistant/ai_assistant.c) 在 `ai_assistant_init()` 中创建后台线程 `ai_assistant_bg_thread`，独立处理 BLE 文本显示和 UI 刷新，避免与蓝牙任务抢占/阻塞。
- [ai_assistant.c](file:///e:/AI/rlcd/RLCD_AC695N/sdk/apps/soundbox/ai_assistant/ai_assistant.c) 后台线程轮询 `text_pending` 并调用 `ai_assistant_ui_show_message()`，将 BLE 中断上下文收到的文本安全地显示到 LCD。
- [protocol_parser.c](file:///e:/AI/rlcd/RLCD_AC695N/sdk/apps/soundbox/ai_assistant/protocol_parser.c) 使用静态缓冲区 `text_buf[256]` 接收文本，避免 BT 栈上下文中的大数组导致栈溢出。

## Notes
- 串口波特率：1000000（TCFG_UART0_BAUDRATE）
- uart0 未引出，调试阶段改用屏幕显示关键计数
- 关键发现：`app_main.c` 启动任务为 `APP_BT_TASK`，导致 `ai_assistant_main_loop()` 从未被调度；解决方式不是切到 AI 助手任务（会破坏蓝牙初始化），而是新增独立后台线程负责 UI 刷新

## Instrumentation (已清理)
调试期间曾在以下位置插入计数/屏幕调试，验证后已全部移除：
- `ble_data_trans.c`: `ble_att_write_cbk` 递增 `dbg_ble_write_cnt`
- `ai_assistant.c`: `ai_assistant_on_recv_data` 递增 `dbg_recv_data_cnt`
- `protocol_parser.c`: `MSG_TYPE_TEXT` 分支递增 `dbg_text_cb_cnt`
- `ai_assistant.c`: 定时器 `ai_assistant_timer_handler` 显示 `D W= R= T= L=`
