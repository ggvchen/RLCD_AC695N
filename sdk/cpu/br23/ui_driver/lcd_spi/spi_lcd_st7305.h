#ifndef __SPI_LCD_ST7305_H__
#define __SPI_LCD_ST7305_H__

#include "typedef.h"

/* 显示参数 400×300 横屏 (物理分辨率), MADCTL=0x48交换行列后显示为竖屏 */
#define ST7305_WIDTH   400
#define ST7305_HEIGHT  300
#define ST7305_ROW_BYTES  50   /* (400+7)/8 = 50字节/行 */

/* 2×4像素打包格式: 每字节2像素宽×4像素高 */
#define ST7305_BUF_W    (ST7305_WIDTH / 2)   /* 200 */
#define ST7305_BUF_H    (ST7305_HEIGHT / 4)  /* 75 */
#define ST7305_BUF_SIZE (ST7305_BUF_W * ST7305_BUF_H) /* 15000 */

void st7305_init(void);
void st7305_spi_hw_init(void);
void st7305_reinit(void);
void st7305_set_window(u16 x1, u16 y1, u16 x2, u16 y2);
void st7305_clear(u8 color);
void st7305_refresh_fb(const u8 *lcd_buffer);

/* 2×4打包格式接口 */
void st7305_write_pixel(u16 x, u16 y, u8 color);
void st7305_lcd_fill(u8 pattern);
void st7305_keep_alive(void);
void st7305_flush(void);

/* 底层SPI接口 (供UI层直接使用) */
void st7305_sw_spi_send_byte(u8 byte);
void st7305_sw_cs_low(void);
void st7305_sw_cs_high(void);
void st7305_sw_rs_high(void);

/* 诊断测试 */
void st7305_diag_test(void);

/* 兼容接口 */
void TFT_Write_Cmd(u8 cmd);
void TFT_Write_Data(u8 data);
void TFT_Write_Map(char *buf, int len);
void lcd_st7305_init(void);

#endif /* __SPI_LCD_ST7305_H__ */