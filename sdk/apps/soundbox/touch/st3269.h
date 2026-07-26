#ifndef _ST3269_H_
#define _ST3269_H_

#include "typedef.h"

/* 触摸IC初始化，返回0成功 */
int st3269_init(void);

/* 读取触摸数据，返回触摸点数（0=无触摸），x/y为坐标 */
int st3269_read_touch(u16 *x, u16 *y);

/* 获取状态信息 */
u8 st3269_get_initialized(void);
u8 st3269_get_chip_id(void);
u8 *st3269_get_reg_dump(void);
u8 st3269_get_touch_points(void);

#endif