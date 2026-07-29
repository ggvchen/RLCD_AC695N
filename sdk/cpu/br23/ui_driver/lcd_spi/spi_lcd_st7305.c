/**
 * ST7305 LCD Driver - 硬件SPI2版本
 * PB9=CLK, PB10=DO (SPI2 A组), PA10=RS, PC2=CS, PB11=RST
 * SPI Mode 0, 2MHz
 */

#include "asm/gpio.h"
#include "asm/spi.h"
#include "app_config.h"
#include "spi_lcd_st7305.h"
#include "asm/timer.h"
#include <string.h>

#if TCFG_LCD_ST7305_ENABLE

/* 窗口参数: 参考OSPTEK官方代码, Waveshare 4.2" ST7305 */
#define ST7305_COL_START  0x12
#define ST7305_COL_END    0x2A
#define ST7305_ROW_START  0x00
#define ST7305_ROW_END    0xC7
#define ST7305_B0_PARAM   0x64
#define ST7305_MADCTL_VAL 0x48    /* MV=1, 行列交换 */

/* RS控制 (GPIO) */
#define SW_RS_L()    JL_PORTA->OUT &= ~BIT(10)
#define SW_RS_H()    JL_PORTA->OUT |= BIT(10)

/* RST控制 (GPIO) */
#define SW_RST_L()   JL_PORTB->OUT &= ~BIT(11)
#define SW_RST_H()   JL_PORTB->OUT |= BIT(11)

/* CS控制 (GPIO) - 硬件SPI已禁用CS自动管理, 需手动控制 */
#define SW_CS_L()    JL_PORTC->OUT &= ~BIT(2)
#define SW_CS_H()    JL_PORTC->OUT |= BIT(2)

static u8 s_buf[ST7305_BUF_SIZE] __attribute__((aligned(4)));

/* ============ 硬件SPI ============ */

void st7305_spi_hw_init(void)
{
    gpio_direction_output(IO_PORTA_10, 1);
    gpio_direction_output(IO_PORTB_11, 1);
    gpio_direction_output(IO_PORTC_02, 1);
    SW_CS_H();
    
    spi_close(SPI2);  /* 先关闭以完全复位SPI外设 */
    spi_open(SPI2);
    spi_set_bit_mode(SPI2, 0);
}

static void hw_spi_init(void)
{
    st7305_spi_hw_init();
}

/* 手动CS: 每个命令/参数独立CS事务 */
static void write_cmd(u8 cmd)
{
    SW_CS_L();
    SW_RS_L();
    spi_send_byte(SPI2, cmd);
    SW_CS_H();
}

static void write_param(u8 p)
{
    SW_CS_L();
    SW_RS_H();
    spi_send_byte(SPI2, p);
    SW_CS_H();
}

static void write_data(const u8 *data, int len)
{
    SW_CS_L();
    SW_RS_H();
    spi_dma_send(SPI2, data, len);
    SW_CS_H();
}

/* ============ 初始化 ============ */

static void panel_reset(void)
{
    SW_RST_H();
    delay_2ms(5);
    SW_RST_L();
    delay_2ms(5);
    SW_RST_H();
    delay_2ms(60);
}

static void panel_init_st7305(void)
{
    write_cmd(0xD6); write_param(0x13); write_param(0x02);
    write_cmd(0xD1); write_param(0x01);
    write_cmd(0xC0); write_param(0x12); write_param(0x0A);
    write_cmd(0xC1); write_param(115); write_param(0x3E); write_param(0x3C); write_param(0x3C);
    write_cmd(0xC2); write_param(0x00); write_param(0x21); write_param(0x23); write_param(0x23);
    write_cmd(0xC4); write_param(50); write_param(0x5C); write_param(0x5A); write_param(0x5A);
    write_cmd(0xC5); write_param(50); write_param(0x35); write_param(0x37); write_param(0x37);
    write_cmd(0xD8); write_param(0x80); write_param(0xE9);
    write_cmd(0xB2); write_param(0x12);
    {
        const u8 b3[] = {0xE5,0xF6,0x17,0x77,0x77,0x77,0x77,0x77,0x77,0x71};
        write_cmd(0xB3); write_data(b3, 10);
    }
    {
        const u8 b4[] = {0x05,0x46,0x77,0x77,0x77,0x77,0x76,0x45};
        write_cmd(0xB4); write_data(b4, 8);
    }
    {
        const u8 gt[] = {0x32,0x03,0x1F};
        write_cmd(0x62); write_data(gt, 3);
    }
    write_cmd(0xB7); write_param(0x13);
    write_cmd(0xB0); write_param(ST7305_B0_PARAM);
    write_cmd(0x11); delay_2ms(60);
    write_cmd(0xC9); write_param(0x00);
    write_cmd(0x36); write_param(ST7305_MADCTL_VAL);
    write_cmd(0x3A); write_param(0x11);
    write_cmd(0xB9); write_param(0x20);
    write_cmd(0xB8); write_param(0x29);
    write_cmd(0x2A); write_param(ST7305_COL_START); write_param(ST7305_COL_END);
    write_cmd(0x2B); write_param(ST7305_ROW_START); write_param(ST7305_ROW_END);
    write_cmd(0x35); write_param(0x00);
    write_cmd(0xD0); write_param(0xFF);
    write_cmd(0x38);
    write_cmd(0x29);
    write_cmd(0x20);
    write_cmd(0xBB); write_param(0x4F);
}

static void panel_high_power_mode(void)
{
    write_cmd(0x38); delay_2ms(150);
    write_cmd(0xC1); write_param(115); write_param(0x3E); write_param(0x3C); write_param(0x3C);
    write_cmd(0xC2); write_param(0x00); write_param(0x21); write_param(0x23); write_param(0x23);
    write_cmd(0xC4); write_param(50); write_param(0x5C); write_param(0x5A); write_param(0x5A);
    write_cmd(0xC5); write_param(50); write_param(0x35); write_param(0x37); write_param(0x37);
    write_cmd(0xC9); write_param(0x00); delay_2ms(10);
}

/* ============ 公开接口 ============ */

void st7305_init(void)
{
    hw_spi_init();
    panel_reset();
    panel_init_st7305();
    panel_high_power_mode();
    st7305_clear(0x00);  /* 清屏白色 */
}

/* 休眠唤醒后完整重初始化ST7305控制器，不清屏（由UI层重绘） */
void st7305_reinit(void)
{
    hw_spi_init();
    panel_reset();
    panel_init_st7305();
    panel_high_power_mode();
}

void st7305_write_pixel(u16 x, u16 y, u8 color)
{
    if (x >= 400 || y >= 300) return;
    u16 byte_x = x / 2;
    u16 inv_y = (u16)(300 - 1 - y);  /* Y轴翻转 */
    u16 block_y = inv_y / 4;
    u32 idx = (u32)byte_x * ST7305_BUF_H + block_y;
    u8 local_x = x % 2;
    u8 local_y = inv_y % 4;
    u8 write_bit = 7 - (u8)((local_y << 1) | local_x);
    if (color) s_buf[idx] |= (1U << write_bit);
    else       s_buf[idx] &= ~(1U << write_bit);
}

void st7305_lcd_fill(u8 pattern) { memset(s_buf, pattern, ST7305_BUF_SIZE); }

void st7305_clear(u8 color) { st7305_lcd_fill(color ? 0xFF : 0x00); st7305_flush(); }

/* Lightweight keep-alive: prevent ST7305 from auto-sleeping */
void st7305_keep_alive(void)
{
    write_cmd(0x38);  /* Idle Mode OFF */
}

void st7305_flush(void)
{
    /* CASET + RASET + RAMWR: 各自独立CS事务(OSPTEK方式) */
    write_cmd(0x2A); write_param(ST7305_COL_START); write_param(ST7305_COL_END);
    write_cmd(0x2B); write_param(ST7305_ROW_START); write_param(ST7305_ROW_END);
    write_cmd(0x2C);
    /* 数据: 单独CS事务 */
    write_data(s_buf, ST7305_BUF_SIZE);
}

void st7305_refresh_fb(const u8 *lcd_buffer)
{
    u16 x, y;
    if (!lcd_buffer) return;
    for (y = 0; y < 300; y++)
        for (x = 0; x < 400; x++) {
            u8 color = (lcd_buffer[y * 50 + x / 8] >> (7 - (x % 8))) & 0x01;
            st7305_write_pixel(x, y, color);
        }
    st7305_flush();
}

void st7305_sw_spi_send_byte(u8 byte) { spi_send_byte(SPI2, byte); }
void st7305_sw_cs_low(void)  { JL_PORTC->OUT &= ~BIT(2); }
void st7305_sw_cs_high(void) { JL_PORTC->OUT |= BIT(2); }
void st7305_sw_rs_high(void) { SW_RS_H(); }

void st7305_diag_test(void)
{
    memset(s_buf, 0xFF, ST7305_BUF_SIZE);
    st7305_flush();
}

void st7305_set_window(u16 x1, u16 y1, u16 x2, u16 y2) {}
void TFT_Write_Cmd(u8 cmd)  { write_cmd(cmd); }
void TFT_Write_Data(u8 data) { write_param(data); }
void TFT_Write_Map(char *buf, int len) { write_data((const u8 *)buf, len); }
void lcd_st7305_init(void) { st7305_init(); }

#endif