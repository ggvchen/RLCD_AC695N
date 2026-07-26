/*
 * CST836U 触摸IC驱动
 * I2C地址: 0x15
 * 寄存器布局 (Hynitron CST8xx系列):
 *   0x01: 手势ID
 *   0x02: 触摸点数
 *   0x03: 触摸1 X高位
 *   0x04: 触摸1 X低位
 *   0x05: 触摸1 Y高位
 *   0x06: 触摸1 Y低位
 *   0x09: 触摸2 X高位
 *   0x0A: 触摸2 X低位
 *   0x0B: 触摸2 Y高位
 *   0x0C: 触摸2 Y低位
 */

#include "app_config.h"
#include "asm/gpio.h"
#include "asm/iic_soft.h"
#include "os/os_api.h"
#include "st3269.h"

#define CST836U_I2C_ADDR  0x15

/* 触摸寄存器地址 */
#define REG_GESTURE_ID    0x01
#define REG_TOUCH_POINTS  0x02
#define REG_TP1_X_H       0x03
#define REG_TP1_X_L       0x04
#define REG_TP1_Y_H       0x05
#define REG_TP1_Y_L       0x06
#define REG_TP2_X_H       0x09
#define REG_TP2_X_L       0x0A
#define REG_TP2_Y_H       0x0B
#define REG_TP2_Y_L       0x0C

/* 静态变量 */
static u16 touch_x, touch_y;
static u8 touch_points;
static u8 tp_initialized = 0;
static u8 tp_chip_id = 0;
static u8 tp_reg_dump[16];

/* I2C读写函数 */
static u8 cst836u_write_reg(u8 reg, u8 val)
{
    soft_iic_start(0);
    u8 ret = soft_iic_tx_byte(0, (CST836U_I2C_ADDR << 1) | 0);
    if (!ret) { soft_iic_stop(0); return 1; }
    ret = soft_iic_tx_byte(0, reg);
    if (!ret) { soft_iic_stop(0); return 1; }
    ret = soft_iic_tx_byte(0, val);
    if (!ret) { soft_iic_stop(0); return 1; }
    soft_iic_stop(0);
    return 0;
}

static u8 cst836u_read_reg(u8 reg, u8 *data)
{
    soft_iic_start(0);
    u8 ret = soft_iic_tx_byte(0, (CST836U_I2C_ADDR << 1) | 0);
    if (!ret) { soft_iic_stop(0); return 1; }
    ret = soft_iic_tx_byte(0, reg);
    if (!ret) { soft_iic_stop(0); return 1; }
    soft_iic_start(0);
    ret = soft_iic_tx_byte(0, (CST836U_I2C_ADDR << 1) | 1);
    if (!ret) { soft_iic_stop(0); return 1; }
    *data = soft_iic_rx_byte(0, 0);
    soft_iic_stop(0);
    return 0;
}

/* 连续读取多个寄存器 */
static void cst836u_read_multi(u8 start_reg, u8 *buf, u8 len)
{
    if (len == 0) return;
    for (u8 i = 0; i < len; i++) {
        if (cst836u_read_reg(start_reg + i, &buf[i])) {
            buf[i] = 0xFF;  /* 读取失败标记 */
        }
    }
}

/* 初始化触摸IC */
int st3269_init(void)
{
    /* 配置INT引脚为输入（PC7） */
    gpio_set_direction(IO_PORTC_07, 1);

    /* 初始化I2C设备（索引0对应 soft_iic_cfg[] 数组第0组） */
    soft_iic_init(0);

    /* 硬件复位：通过PB11（与LCD共用RST） */
    gpio_set_direction(IO_PORTB_11, 0);
    gpio_set_output_value(IO_PORTB_11, 1);  /* 高电平 */
    os_time_dly(2);   /* 2ms */
    gpio_set_output_value(IO_PORTB_11, 0);  /* 低电平复位 */
    os_time_dly(20);  /* 20ms */
    gpio_set_output_value(IO_PORTB_11, 1);  /* 高电平释放 */
    os_time_dly(30);  /* 300ms等待芯片启动 */

    /* 读取芯片信息 */
    u8 chip_id = 0;
    cst836u_read_reg(0x00, &chip_id);
    tp_chip_id = chip_id;

    tp_initialized = 1;
    return 0;
}

/* 读取触摸数据 */
int st3269_read_touch(u16 *x, u16 *y)
{
    if (!tp_initialized) return -1;

    /* 读取INT引脚电平（低电平表示有触摸） */
    u8 int_level = gpio_read(IO_PORTC_07);

    /* 读取寄存器0x00-0x0F */
    for (u8 i = 0; i < 16; i++) {
        cst836u_read_reg(i, &tp_reg_dump[i]);
    }

    /* 读取触摸点数 */
    touch_points = tp_reg_dump[REG_TOUCH_POINTS];
    if (touch_points > 0 && touch_points < 10) {
        /* 解码触摸1坐标 */
        u8 xh = tp_reg_dump[REG_TP1_X_H];
        u8 xl = tp_reg_dump[REG_TP1_X_L];
        u8 yh = tp_reg_dump[REG_TP1_Y_H];
        u8 yl = tp_reg_dump[REG_TP1_Y_L];
        touch_x = ((u16)(xh & 0x0F) << 8) | xl;
        touch_y = ((u16)(yh & 0x0F) << 8) | yl;
        *x = touch_x;
        *y = touch_y;
        return touch_points;
    }

    return 0;
}

/* 获取初始化和状态信息 */
u8 st3269_get_initialized(void) { return tp_initialized; }
u8 st3269_get_chip_id(void) { return tp_chip_id; }
u8 *st3269_get_reg_dump(void) { return tp_reg_dump; }
u8 st3269_get_touch_points(void) { return touch_points; }