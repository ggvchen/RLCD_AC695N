/*
 * AC6956C + ST7305 全反射单色屏 + ST3269 触控
 * 板级初始化文件
 */

#include "app_config.h"

#ifdef CONFIG_BOARD_AC6956C_ST7305

#include "system/includes.h"
#include "media/includes.h"
#include "asm/sdmmc.h"
#include "asm/chargestore.h"
#include "asm/charge.h"
#include "asm/pwm_led.h"
#include "asm/rtc.h"
#include "tone_player.h"
#include "audio_config.h"
#include "asm/iic_hw.h"
#include "asm/iic_soft.h"
#include "gSensor/gSensor_manage.h"
#include "key_event_deal.h"
#include "user_cfg.h"
#include "linein/linein_dev.h"
#include "usb/otg.h"
#include "ui/ui_api.h"
#include "fm_emitter/fm_emitter_manage.h"
#include "dev_manager.h"
#include "fm/fm_manage.h"
#include "asm/power/p33.h"
#include "norflash.h"
#include "asm/spi.h"
#include "ui_manage.h"
#include "spi/nor_fs.h"
#include "app_power_manage.h"

#define LOG_TAG_CONST       BOARD
#define LOG_TAG             "[BOARD]"
#define LOG_ERROR_ENABLE
#define LOG_DEBUG_ENABLE
#define LOG_INFO_ENABLE
#define LOG_CLI_ENABLE
#include "debug.h"

void board_power_init(void);
void st7305_pin_init(void);
void st3269_pin_init(void);

/*各个状态下默认的闪灯方式和提示音设置*/
STATUS_CONFIG status_config = {
    .tone = {
        .charge_start  = IDEX_TONE_NONE,
        .charge_full   = IDEX_TONE_NONE,
        .power_on      = IDEX_TONE_POWER_ON,
        .power_off     = IDEX_TONE_POWER_OFF,
        .lowpower      = IDEX_TONE_LOW_POWER,
        .max_vol       = IDEX_TONE_MAX_VOL,
        .phone_in      = IDEX_TONE_NONE,
        .phone_out     = IDEX_TONE_NONE,
        .phone_activ   = IDEX_TONE_NONE,
        .bt_init_ok    = IDEX_TONE_BT_MODE,
        .bt_connect_ok = IDEX_TONE_BT_CONN,
        .bt_disconnect = IDEX_TONE_BT_DISCONN,
        .tws_connect_ok   = IDEX_TONE_TWS_CONN,
        .tws_disconnect   = IDEX_TONE_TWS_DISCONN,
    }
};

#define __this (&status_config)

/************************** UART config ****************************/
#if TCFG_UART0_ENABLE
UART0_PLATFORM_DATA_BEGIN(uart0_data)
    .tx_pin = TCFG_UART0_TX_PORT,
    .rx_pin = TCFG_UART0_RX_PORT,
    .baudrate = TCFG_UART0_BAUDRATE,
    .flags = UART_DEBUG,
UART0_PLATFORM_DATA_END()
#endif

/************************** SD config ****************************/
#if TCFG_SD1_ENABLE
SD1_PLATFORM_DATA_BEGIN(sd1_data)
    .port 					= TCFG_SD1_PORTS,
    .data_width             = TCFG_SD1_DAT_MODE,
    .speed                  = TCFG_SD1_CLK,
    .detect_mode            = TCFG_SD1_DET_MODE,
    .priority				= 3,
#if (TCFG_SD1_DET_MODE == SD_IO_DECT)
    .detect_io              = TCFG_SD1_DET_IO,
    .detect_io_level        = TCFG_SD1_DET_IO_LEVEL,
    .detect_func            = sdmmc_0_io_detect,
    .power                  = sd_set_power,
#elif (TCFG_SD1_DET_MODE == SD_CLK_DECT)
    .detect_io_level        = TCFG_SD1_DET_IO_LEVEL,
    .detect_func            = sdmmc_0_clk_detect,
    .power                  = sd_set_power,
#else
    .detect_func            = sdmmc_cmd_detect,
    .power                  = NULL,
#endif
SD1_PLATFORM_DATA_END()
#endif

/************************** CHARGE config ****************************/
#if TCFG_CHARGE_ENABLE
CHARGE_PLATFORM_DATA_BEGIN(charge_data)
    .charge_en              = TCFG_CHARGE_ENABLE,
    .charge_poweron_en      = TCFG_CHARGE_POWERON_ENABLE,
    .charge_full_V          = TCFG_CHARGE_FULL_V,
    .charge_full_mA			= TCFG_CHARGE_FULL_MA,
    .charge_mA				= TCFG_CHARGE_MA,
    .ldo5v_off_filter		= 0,
    .ldo5v_pulldown_en		= 0,
CHARGE_PLATFORM_DATA_END()
#endif

/************************** DAC ****************************/
#if TCFG_AUDIO_DAC_ENABLE
struct dac_platform_data dac_data = {
    .ldo_volt       = TCFG_AUDIO_DAC_LDO_VOLT,
    .vcmo_en        = 1,
    .output         = TCFG_AUDIO_DAC_CONNECT_MODE,
    .ldo_isel       = 3,
    .ldo_fb_isel    = 3,
    .lpf_isel       = 0x8,
    .zero_cross_detect = 1,
};
#endif

/************************** ADC ****************************/
#if TCFG_AUDIO_ADC_ENABLE
struct adc_platform_data adc_data = {
    .mic_ldo_isel   = TCFG_AUDIO_ADC_LDO_SEL,
    .mic_capless    = TCFG_MIC_CAPLESS_ENABLE,
    .mic_bias_res   = 16,
    .mic_ldo_vsel  = 2,
    .mic_bias_inside = 1,
    .mic_bias_keep = 0,
};
#endif

/************************** AD KEY ****************************/
#if TCFG_ADKEY_ENABLE
const struct adkey_platform_data adkey_data = {
    .enable = TCFG_ADKEY_ENABLE,
    .adkey_pin = TCFG_ADKEY_PORT,
    .ad_channel = TCFG_ADKEY_AD_CHANNEL,
    .extern_up_en = TCFG_ADKEY_EXTERN_UP_ENABLE,
    .ad_value = {
        TCFG_ADKEY_VOLTAGE0,
        TCFG_ADKEY_VOLTAGE1,
        TCFG_ADKEY_VOLTAGE2,
        TCFG_ADKEY_VOLTAGE3,
        TCFG_ADKEY_VOLTAGE4,
        TCFG_ADKEY_VOLTAGE5,
        TCFG_ADKEY_VOLTAGE6,
        TCFG_ADKEY_VOLTAGE7,
        TCFG_ADKEY_VOLTAGE8,
        TCFG_ADKEY_VOLTAGE9,
    },
    .key_value = {
        TCFG_ADKEY_VALUE0,
        TCFG_ADKEY_VALUE1,
        TCFG_ADKEY_VALUE2,
        TCFG_ADKEY_VALUE3,
        TCFG_ADKEY_VALUE4,
        TCFG_ADKEY_VALUE5,
        TCFG_ADKEY_VALUE6,
        TCFG_ADKEY_VALUE7,
        TCFG_ADKEY_VALUE8,
        TCFG_ADKEY_VALUE9,
    },
};
#endif

/************************** IO KEY ****************************/
#if TCFG_IOKEY_ENABLE
const struct iokey_port iokey_list[] = {
    {
        .connect_way = TCFG_IOKEY_POWER_CONNECT_WAY,
        .key_type.one_io.port = TCFG_IOKEY_POWER_ONE_PORT,
        .key_value = 0,
    },
    {
        .connect_way = TCFG_IOKEY_PREV_CONNECT_WAY,
        .key_type.one_io.port = TCFG_IOKEY_PREV_ONE_PORT,
        .key_value = 1,
    },
    {
        .connect_way = TCFG_IOKEY_NEXT_CONNECT_WAY,
        .key_type.one_io.port = TCFG_IOKEY_NEXT_ONE_PORT,
        .key_value = 2,
    },
};
const struct iokey_platform_data iokey_data = {
    .enable = TCFG_IOKEY_ENABLE,
    .num = ARRAY_SIZE(iokey_list),
    .port = iokey_list,
};

#if MULT_KEY_ENABLE
const struct key_remap iokey_remap_table[] = {
    {.bit_value = BIT(0) | BIT(1), .remap_value = 3},
    {.bit_value = BIT(0) | BIT(2), .remap_value = 4},
    {.bit_value = BIT(1) | BIT(2), .remap_value = 5},
};
const struct key_remap_data iokey_remap_data = {
    .remap_num = ARRAY_SIZE(iokey_remap_table),
    .table = iokey_remap_table,
};
#endif
#endif

/************************** linein KEY ****************************/
#if TCFG_LINEIN_ENABLE
struct linein_dev_data linein_data = {
    .enable = TCFG_LINEIN_ENABLE,
    .port = TCFG_LINEIN_CHECK_PORT,
    .up = TCFG_LINEIN_PORT_UP_ENABLE,
    .down = TCFG_LINEIN_PORT_DOWN_ENABLE,
    .ad_channel = TCFG_LINEIN_AD_CHANNEL,
    .ad_vol = TCFG_LINEIN_VOLTAGE,
};
#endif

/************************** otg data ****************************/
#if TCFG_OTG_MODE
struct otg_dev_data otg_data = {
    .usb_dev_en = TCFG_OTG_USB_DEV_EN,
    .slave_online_cnt = TCFG_OTG_SLAVE_ONLINE_CNT,
    .slave_offline_cnt = TCFG_OTG_SLAVE_OFFLINE_CNT,
    .host_online_cnt = TCFG_OTG_HOST_ONLINE_CNT,
    .host_offline_cnt = TCFG_OTG_HOST_OFFLINE_CNT,
    .detect_mode = TCFG_OTG_MODE,
    .detect_time_interval = TCFG_OTG_DET_INTERVAL,
};
#endif

/************************** RTC ****************************/
#if TCFG_RTC_ENABLE
const struct rtc_dev_data rtc_data = {
    .port = (u8)-1,
    .edge = 0,
    .port_en = false,
    .rtc_ldo = false,
    .clk_res = RTC_CLK_RES_SEL,
};
#endif

/************************** SPI config ****************************/
const struct spi_platform_data spi0_p_data = {
	.port = TCFG_HW_SPI0_PORT,
	.mode = TCFG_HW_SPI0_MODE,
	.clk  = TCFG_HW_SPI0_BAUD,
	.role = TCFG_HW_SPI0_ROLE,
};

const struct spi_platform_data spi1_p_data = {
	.port = TCFG_HW_SPI1_PORT,
	.mode = TCFG_HW_SPI1_MODE,
	.clk  = TCFG_HW_SPI1_BAUD,
	.role = TCFG_HW_SPI1_ROLE,
};

const struct spi_platform_data spi2_p_data = {
	.port = TCFG_HW_SPI2_PORT,
	.mode = TCFG_HW_SPI2_MODE,
	.clk  = TCFG_HW_SPI2_BAUD,
	.role = TCFG_HW_SPI2_ROLE,
};

/************************** UI LCD config ****************************/
#if (TCFG_SPI_LCD_ENABLE || TCFG_SIMPLE_LCD_ENABLE)
LCD_SPI_PLATFORM_DATA_BEGIN(lcd_spi_data)
    .pin_reset	= LCD_SOFT_SPI_RST_PORT,
    .pin_cs		= LCD_SOFT_SPI_CS_PORT,
    .pin_rs		= LCD_SOFT_SPI_RS_PORT,
    .pin_bl     = (u32)-1,
    .spi_cfg	= 0,
    .spi_pdata  = NULL,
LED7_PLATFORM_DATA_END()

const struct ui_devices_cfg ui_cfg_data = {
    .type = TFT_LCD,
    .private_data = (void *)&lcd_spi_data,
};
#endif

/************************** FM ****************************/
#if TCFG_FM_ENABLE
FM_DEV_PLATFORM_DATA_BEGIN(fm_dev_data)
    .iic_hdl = 0,
    .iic_delay = 50,
FM_DEV_PLATFORM_DATA_END();
#endif

/************************** device table ****************************/
extern const struct device_operations mass_storage_ops;
REGISTER_DEVICES(device_table) = {
#if TCFG_SD0_ENABLE
    { "sd0", 	&sd_dev_ops, 	(void *) &sd0_data},
#endif
#if TCFG_SD1_ENABLE
    { "sd1", 	&sd_dev_ops, 	(void *) &sd1_data},
#endif
#if TCFG_LINEIN_ENABLE
    { "linein",  &linein_dev_ops, (void *)&linein_data},
#endif
#if TCFG_OTG_MODE
    { "otg",     &usb_dev_ops, (void *) &otg_data},
#endif
#if TCFG_UDISK_ENABLE
    { "udisk0",   &mass_storage_ops , NULL},
#endif
#if TCFG_RTC_ENABLE
#if TCFG_USE_VIRTUAL_RTC
    { "rtc",   &rtc_simulate_ops , (void *)&rtc_data},
#else
    { "rtc",   &rtc_dev_ops , (void *)&rtc_data},
#endif
#endif
};

/************************** LOW POWER config ****************************/
const struct low_power_param power_param = {
    .config         = TCFG_LOWPOWER_LOWPOWER_SEL,
    .btosc_hz         = TCFG_CLOCK_OSC_HZ,
    .delay_us       = TCFG_CLOCK_SYS_HZ / 1000000L,
    .btosc_disable  = TCFG_LOWPOWER_BTOSC_DISABLE,
    .vddiom_lev     = TCFG_LOWPOWER_VDDIOM_LEVEL,
    .vddiow_lev     = TCFG_LOWPOWER_VDDIOW_LEVEL,
    .osc_type       = OSC_TYPE_BT_OSC ,
#if TCFG_USE_VIRTUAL_RTC
    .virtual_rtc  = 1,
#endif
};

/************************** PWR config ****************************/
struct port_wakeup port0 = {
    .pullup_down_enable = ENABLE,
    .edge       = FALLING_EDGE,
    .attribute  = BLUETOOTH_RESUME,
    .iomap      = IO_PORTB_01,
};

const struct sub_wakeup sub_wkup = {
    .attribute  = BLUETOOTH_RESUME,
};

const struct charge_wakeup charge_wkup = {
    .attribute  = BLUETOOTH_RESUME,
};

const struct wakeup_param wk_param = {
    .port[1] = &port0,
    .sub = &sub_wkup,
    .charge = &charge_wkup,
};

static void key_wakeup_disable()
{
    power_wakeup_index_disable(1);
}
static void key_wakeup_enable()
{
    power_wakeup_index_enable(1);
}

void debug_uart_init(const struct uart_platform_data *data)
{
#if TCFG_UART0_ENABLE
    if (data) {
        uart_init(data);
    } else {
        uart_init(&uart0_data);
    }
#endif
}

STATUS *get_led_config(void)
{
    return &(__this->led);
}

STATUS *get_tone_config(void)
{
    return &(__this->tone);
}

u8 get_sys_default_vol(void)
{
    return SYS_DEFAULT_VOL;
}

u8 get_power_on_status(void)
{
#if TCFG_IOKEY_ENABLE
    struct iokey_port *power_io_list = NULL;
    power_io_list = iokey_data.port;
    if (iokey_data.enable) {
        if (gpio_read(power_io_list->key_type.one_io.port) == power_io_list->connect_way){
            return 1;
        }
    }
#endif
    return 0;
}

static void board_devices_init(void)
{
#if TCFG_PWMLED_ENABLE
    ui_pwm_led_init(&pwm_led_data);
#endif

#if (TCFG_IOKEY_ENABLE || TCFG_ADKEY_ENABLE || TCFG_IRKEY_ENABLE || TCFG_RDEC_KEY_ENABLE ||  TCFG_CTMU_TOUCH_KEY_ENABLE)
    key_driver_init();
#endif

#if TCFG_GSENSOR_ENABLE
    gravity_sensor_init(&gSensor_data);
#endif

#if TCFG_UI_ENABLE
    UI_INIT(&ui_cfg_data);
#endif

#if  TCFG_APP_FM_EMITTER_EN
    fm_emitter_manage_init(930);
#endif
}

void uartSendInit();
extern void alarm_init();
extern void cfg_file_parse(u8 idx);

void board_init(void)
{
    /* AXS2005B 的 SD 为低有效：音频外设初始化前必须保持关断。 */
    gpio_direction_output(IO_PORTB_00, 1);

    board_power_init();
    adc_vbg_init();
    adc_init();
    cfg_file_parse(0);

#if TCFG_CHARGE_ENABLE
    extern int charge_init(const struct dev_node *node, void *arg);
    charge_init(NULL, (void *)&charge_data);
#endif

    if (!get_charge_online_flag()) {
        check_power_on_voltage();
    }

    sdpg_config(1);

#if TCFG_FM_ENABLE
    fm_dev_init(&fm_dev_data);
#endif

#if TCFG_NOR_REC
    nor_fs_ops_init();
#endif

#if TCFG_NOR_FS
    init_norsdfile_hdl();
#endif

#if FLASH_INSIDE_REC_ENABLE
    sdfile_rec_ops_init();
#endif

    dev_manager_init();
    board_devices_init();

    if(get_charge_online_flag()){
        power_set_mode(PWR_LDO15);
    }else{
        power_set_mode(TCFG_LOWPOWER_POWER_SEL);
    }

#if TCFG_UART0_ENABLE
    if (uart0_data.rx_pin < IO_MAX_NUM) {
        gpio_set_die(uart0_data.rx_pin, 1);
    }
#endif

#ifdef AUDIO_PCM_DEBUG
    uartSendInit();
#endif

#if TCFG_RTC_ENABLE
    alarm_init();
#endif

    /* ST7305 屏幕引脚初始化 */
    st7305_pin_init();

    /* ST3269 触控引脚初始化 */
    st3269_pin_init();
}

/*进软关机之前默认将IO口都设置成高阻状态*/
extern void dac_power_off(void);
extern void dac_sniff_power_off(void);
void board_set_soft_poweroff(void)
{
    u8 mode = (JL_SFC->CON >> 8) & 0x0f;
    u32 porta_value = 0xffff;
    u32 portb_value = 0xffff;
    u32 portc_value = 0xffff;

    extern u32 spi_get_port(void);
    if (spi_get_port() != 0) {
        if ((mode == 0b0101) || (mode == 0b0111)) {
            porta_value = 0x1fff;
        } else {
            porta_value = 0x9fff;
        }
    }

    gpio_write(MIC_HW_IO, 0);

    /* 先关闭功放，避免关机噪声，同时确保软关机期间功放保持关闭 */
    gpio_set_direction(IO_PORTB_00, 0);   /* PB0 输出模式 */
    gpio_set_output_value(IO_PORTB_00, 1); /* 高电平关闭 AXS2005B 功放 */

    /* DAC 断电，清除残留电荷，避免第二次上电产生 pop 音 */
    /* extern void dac_power_off(void); */
    /* dac_power_off(); */

    /* 先启用唤醒 */
    /* Re-configure PB1 wakeup explicitly before power-off */
    power_wakeup_set_wakeup_io(1, &port0);
    key_wakeup_enable();

    /* 显式设置 PB1 为数字输入（die=1），确保唤醒模块能检测到下降沿。
     * AD 按键模式下 PB1 为模拟输入（die=0），key_wakeup_enable()
     * 可能只配置唤醒模块而不改 GPIO die 位，这里手动确保 die=1。
     */
    gpio_set_direction(IO_PORTB_01, 1);
    gpio_set_pull_up(IO_PORTB_01, 1);
    gpio_set_pull_down(IO_PORTB_01, 0);
    gpio_set_die(IO_PORTB_01, 1);
    gpio_set_dieh(IO_PORTB_01, 1);

    gpio_dir(GPIOA, 0, 16, porta_value, GPIO_OR);
    gpio_set_pu(GPIOA, 0, 16, ~porta_value, GPIO_AND);
    gpio_set_pd(GPIOA, 0, 16, ~porta_value, GPIO_AND);
    gpio_die(GPIOA, 0, 16, ~porta_value, GPIO_AND);
    gpio_dieh(GPIOA, 0, 16, ~porta_value, GPIO_AND);

    /* 保护 PB0（功放控制，输出高）和 PB1（电源键唤醒源），不被设为高阻 */
    portb_value &= ~(BIT(0) | BIT(1));
    gpio_dir(GPIOB, 0, 16, portb_value, GPIO_OR);
    gpio_set_pu(GPIOB, 0, 16, ~portb_value, GPIO_AND);
    gpio_set_pd(GPIOB, 0, 16, ~portb_value, GPIO_AND);
    gpio_die(GPIOB, 0, 16, ~portb_value, GPIO_AND);
    gpio_dieh(GPIOB, 0, 16, ~portb_value, GPIO_AND);

    gpio_dir(GPIOC, 0, 16, portc_value, GPIO_OR);
    gpio_set_pu(GPIOC, 0, 16, ~portc_value, GPIO_AND);
    gpio_set_pd(GPIOC, 0, 16, ~portc_value, GPIO_AND);
    gpio_die(GPIOC, 0, 16, ~portc_value, GPIO_AND);
    gpio_dieh(GPIOC, 0, 16, ~portc_value, GPIO_AND);

    gpio_set_pull_up(IO_PORT_DP, 0);
    gpio_set_pull_down(IO_PORT_DP, 0);
    gpio_set_direction(IO_PORT_DP, 1);
    gpio_set_die(IO_PORT_DP, 0);
    gpio_set_dieh(IO_PORT_DP, 0);

    gpio_set_pull_up(IO_PORT_DM, 0);
    gpio_set_pull_down(IO_PORT_DM, 0);
    gpio_set_direction(IO_PORT_DM, 1);
    gpio_set_die(IO_PORT_DM, 0);
    gpio_set_dieh(IO_PORT_DM, 0);

    VDDIOW_VOL_SEL(power_param.vddiow_lev);
    sdpg_config(0);
}

#define     APP_IO_DEBUG_0(i,x)
#define     APP_IO_DEBUG_1(i,x)

void sleep_exit_callback(u32 usec)
{
    APP_IO_DEBUG_1(A, 6);
    key_wakeup_disable();
}

void sleep_enter_callback(u8  step)
{
    if (step == 1) {
        APP_IO_DEBUG_0(A, 6);
        dac_sniff_power_off();
    } else {
        /* Re-configure PB1 wakeup explicitly before power-off */
    power_wakeup_set_wakeup_io(1, &port0);
    key_wakeup_enable();
        gpio_set_pull_up(IO_PORTA_03, 0);
        gpio_set_pull_down(IO_PORTA_03, 0);
        gpio_set_direction(IO_PORTA_03, 1);
        usb_iomode(1);

        gpio_set_pull_up(IO_PORT_DP, 0);
        gpio_set_pull_down(IO_PORT_DP, 0);
        gpio_set_direction(IO_PORT_DP, 1);
        gpio_set_die(IO_PORT_DP, 0);

        gpio_set_pull_up(IO_PORT_DM, 0);
        gpio_set_pull_down(IO_PORT_DM, 0);
        gpio_set_direction(IO_PORT_DM, 1);
        gpio_set_die(IO_PORT_DM, 0);
    }
}

void board_power_init(void)
{
    log_info("Power init : %s", __FILE__);
    power_init(&power_param);
    power_set_callback(TCFG_LOWPOWER_LOWPOWER_SEL, sleep_enter_callback, sleep_exit_callback, board_set_soft_poweroff);
    power_keep_dacvdd_en(0);

#if (!TCFG_IOKEY_ENABLE && !TCFG_ADKEY_ENABLE)
    charge_check_and_set_pinr(0);
#endif
}

static void board_power_wakeup_init(void)
{
    power_wakeup_init(&wk_param);
    key_wakeup_disable();
#if TCFG_POWER_ON_NEED_KEY
    extern u8 power_reset_src;
    if ((power_reset_src & BIT(0)) || (power_reset_src & BIT(1))) {
#if TCFG_CHARGE_ENABLE
        log_info("is ldo5v wakeup:%d\n",is_ldo5v_wakeup());
        if (is_ldo5v_wakeup()) {
            return;
        }
        if (get_ldo5v_online_hw()) {
            return;
        }
        LDO5V_EN(1);
        LDO5V_EDGE_SEL(0);
        LDO5V_PND_CLR();
        LDO5V_EDGE_WKUP_EN(1);
#endif
        power_set_callback(TCFG_LOWPOWER_LOWPOWER_SEL, sleep_enter_callback, sleep_exit_callback, board_set_soft_poweroff);
        power_set_soft_poweroff();
    }
#endif
}
early_initcall(board_power_wakeup_init);

/*
 * ST7305 屏幕引脚初始化（硬件 SPI2 A组）
 * CLK-PB9, DO-PB10 由 spi_open(SPI2) 自动配置
 * 只需配置 CS/RS/RST
 */
void st7305_pin_init(void)
{
    gpio_direction_output(LCD_SOFT_SPI_CS_PORT, 1);
    gpio_set_pull_up(LCD_SOFT_SPI_CS_PORT, 0);
    gpio_set_pull_down(LCD_SOFT_SPI_CS_PORT, 0);

    gpio_direction_output(LCD_SOFT_SPI_RS_PORT, 1);
    gpio_set_pull_up(LCD_SOFT_SPI_RS_PORT, 0);
    gpio_set_pull_down(LCD_SOFT_SPI_RS_PORT, 0);

    gpio_direction_output(LCD_SOFT_SPI_RST_PORT, 1);
    gpio_set_pull_up(LCD_SOFT_SPI_RST_PORT, 0);
    gpio_set_pull_down(LCD_SOFT_SPI_RST_PORT, 0);

    /* 硬件 SPI2 由 spi_open() 初始化，CLK/DO 引脚由硬件接管 */
}

/*
 * ST3269 触控引脚初始化
 */
void st3269_pin_init(void)
{
    /* INT 引脚配置（SDA/SCL 由 soft_iic_init() 自动配置） */
    gpio_direction_input(ST3269_INT_PORT);
    gpio_set_pull_up(ST3269_INT_PORT, 1);
    gpio_set_pull_down(ST3269_INT_PORT, 0);
}

/* 软件 I2C 配置（SDK soft_iic 使用推挽输出驱动 SDA，无需外部上拉电阻） */
const struct soft_iic_config soft_iic_cfg[] = {
    {
        .scl   = TCFG_SW_I2C0_CLK_PORT,     // PA9
        .sda   = TCFG_SW_I2C0_DAT_PORT,     // PA1
        .delay = TCFG_SW_I2C0_DELAY_CNT,    // 软件IIC延时参数
        .io_pu = 1,                          // 启用内部上拉
    },
};

#endif /* CONFIG_BOARD_AC6956C_ST7305 */
