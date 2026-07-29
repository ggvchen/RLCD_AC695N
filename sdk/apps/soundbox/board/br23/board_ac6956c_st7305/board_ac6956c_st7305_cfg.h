#ifndef CONFIG_BOARD_AC6956C_ST7305_CFG_H
#define CONFIG_BOARD_AC6956C_ST7305_CFG_H

#ifdef CONFIG_BOARD_AC6956C_ST7305

#define CONFIG_SDFILE_ENABLE
#define CONFIG_FLASH_SIZE       (1024 * 1024)

//*********************************************************************************//
//                                 配置开始                                        //
//*********************************************************************************//
#define ENABLE_THIS_MOUDLE					1
#define DISABLE_THIS_MOUDLE					0

#define ENABLE									1
#define DISABLE									0

#define LINEIN_INPUT_WAY_ANALOG      0
#define LINEIN_INPUT_WAY_ADC         1
#define LINEIN_INPUT_WAY_DAC         2

#define NO_CONFIG_PORT						(-1)

/*********************************************************************************/
//                                  app 配置                                       //
//*********************************************************************************//
#define TCFG_APP_BT_EN			            1
#define TCFG_APP_MUSIC_EN			        1
#define TCFG_APP_LINEIN_EN					1
#define TCFG_APP_FM_EN					    1
#define TCFG_APP_PC_EN					    0
#define TCFG_APP_RTC_EN					    1
#define TCFG_APP_RECORD_EN				    1
#define TCFG_APP_SPDIF_EN                   0
//*********************************************************************************//
//                               PCM_DEBUG调试配置                                 //
//*********************************************************************************//

//#define AUDIO_PCM_DEBUG					  	//PCM串口调试，写卡通话数据

//*********************************************************************************//
//                                 UART配置                                        //
//*********************************************************************************//
#define TCFG_UART0_ENABLE					ENABLE_THIS_MOUDLE
#define TCFG_UART0_RX_PORT					NO_CONFIG_PORT
#define TCFG_UART0_TX_PORT  				IO_PORTA_02
#define TCFG_UART0_BAUDRATE  				1000000

//*********************************************************************************//
//                                 IIC配置                                        //
//*********************************************************************************//
/* 软件IIC设置 - 用于ST3269触控 */
#define TCFG_SW_I2C0_CLK_PORT               IO_PORTA_09     // SCL -> PA9
#define TCFG_SW_I2C0_DAT_PORT               IO_PORTA_01     // SDA -> PA1
#define TCFG_SW_I2C0_DELAY_CNT              50

/* 硬件IIC未使用 */
#define TCFG_HW_I2C0_PORTS                  'B'
#define TCFG_HW_I2C0_CLK                    100000

//*********************************************************************************//
//                                 硬件SPI 配置                                    //
//*********************************************************************************//
/* 屏幕使用软件SPI，硬件SPI仅用于其他外设 */
#define	TCFG_HW_SPI0_ENABLE		DISABLE_THIS_MOUDLE
#define TCFG_HW_SPI0_PORT		'C'
#define TCFG_HW_SPI0_BAUD		48000000L
#define TCFG_HW_SPI0_MODE		SPI_MODE_BIDIR_1BIT
#define TCFG_HW_SPI0_ROLE		SPI_ROLE_MASTER

#define	TCFG_HW_SPI1_ENABLE		DISABLE_THIS_MOUDLE
#define TCFG_HW_SPI1_PORT		'B'
#define TCFG_HW_SPI1_BAUD		20000000L
#define TCFG_HW_SPI1_MODE		SPI_MODE_BIDIR_1BIT
#define TCFG_HW_SPI1_ROLE		SPI_ROLE_MASTER

#define	TCFG_HW_SPI2_ENABLE		ENABLE_THIS_MOUDLE
#define TCFG_HW_SPI2_PORT		'A'
#define TCFG_HW_SPI2_BAUD		2000000L
#define TCFG_HW_SPI2_MODE		SPI_MODE_BIDIR_1BIT
#define TCFG_HW_SPI2_ROLE		SPI_ROLE_MASTER

//*********************************************************************************//
//                                 FLASH 配置                                      //
//*********************************************************************************//
#define TCFG_NORFLASH_DEV_ENABLE				DISABLE_THIS_MOUDLE
#define TCFG_NANDFLASH_DEV_ENABLE		    DISABLE_THIS_MOUDLE
#define TCFG_FLASH_DEV_SPI_HW_NUM			1
#define TCFG_FLASH_DEV_SPI_CS_PORT	    	IO_PORTA_03

//*********************************************************************************//
//                                  充电参数配置                                   //
//*********************************************************************************//
#define TCFG_CHARGE_ENABLE					DISABLE_THIS_MOUDLE
#define TCFG_CHARGE_POWERON_ENABLE			DISABLE
#define TCFG_CHARGE_OFF_POWERON_NE			DISABLE
#define TCFG_CHARGE_FULL_V					CHARGE_FULL_V_4202
#define TCFG_CHARGE_FULL_MA					CHARGE_FULL_mA_10
#define TCFG_CHARGE_MA						CHARGE_mA_60

//*********************************************************************************//
//                                  SD 配置                                        //
//*********************************************************************************//
/* SD1 A组: CMD:PC4 CLK:PC5 DAT0:PC3 DAT1:PC2 DAT2:PC1 DAT3:PC0 */
#define     SD_CMD_DECT 	0
#define     SD_CLK_DECT   	1
#define     SD_IO_DECT 		2

#define TCFG_SD0_ENABLE						DISABLE_THIS_MOUDLE
#define TCFG_SD0_PORTS						'B'
#define TCFG_SD0_DAT_MODE					1
#define TCFG_SD0_DET_MODE                   SD_CLK_DECT
#define TCFG_SD0_DET_IO 					IO_PORT_DM
#define TCFG_SD0_DET_IO_LEVEL				0
#define TCFG_SD0_CLK						(3000000*4L)

/* SD1 使用 A组: PC3/PC4/PC5 匹配硬件走线 */
#define TCFG_SD1_ENABLE						ENABLE_THIS_MOUDLE
#define TCFG_SD1_PORTS						'A'
#define TCFG_SD1_DAT_MODE					1
#define TCFG_SD1_DET_MODE					SD_CLK_DECT
#define TCFG_SD1_DET_IO 					IO_PORT_DM
#define TCFG_SD1_DET_IO_LEVEL				0
#define TCFG_SD1_CLK						(3000000*4L)

//*********************************************************************************//
//                                 USB 配置                                        //
//*********************************************************************************//
#define TCFG_PC_ENABLE                      TCFG_APP_PC_EN
#define TCFG_UDISK_ENABLE					ENABLE_THIS_MOUDLE
#define TCFG_OTG_USB_DEV_EN                 BIT(0)
#include "usb_std_class_def.h"
#define TCFG_USB_PORT_CHARGE            DISABLE
#define TCFG_USB_DM_MULTIPLEX_WITH_SD_DAT0       DISABLE

//*********************************************************************************//
//                                 fat_FLASH 配置                                  //
//*********************************************************************************//
#define TCFG_CODE_FLASH_ENABLE				DISABLE_THIS_MOUDLE
#define FLASH_INSIDE_REC_ENABLE             0
#if  TCFG_NORFLASH_DEV_ENABLE
#define TCFG_NOR_FAT                    1
#define TCFG_NOR_FS                     0
#define TCFG_NOR_REC                    1
#else
#define TCFG_NOR_FAT                    0
#define TCFG_NOR_FS                     0
#define TCFG_NOR_REC                    0
#endif

//*********************************************************************************//
//                                 key 配置                                        //
//*********************************************************************************//
#define KEY_IO_NUM_MAX						6
#define KEY_AD_NUM_MAX						10
#define KEY_IR_NUM_MAX						21
#define KEY_TOUCH_NUM_MAX					6
#define KEY_RDEC_NUM_MAX                    3
#define KEY_CTMU_TOUCH_NUM_MAX				6
#define MULT_KEY_ENABLE						DISABLE
#define TCFG_KEY_TONE_EN					1

//*********************************************************************************//
//                                 iokey 配置                                      //
//*********************************************************************************//
#define TCFG_IOKEY_ENABLE					DISABLE_THIS_MOUDLE

//*********************************************************************************//
//                                 adkey 配置                                      //
//*********************************************************************************//
#define TCFG_ADKEY_ENABLE                   ENABLE_THIS_MOUDLE
#define TCFG_ADKEY_PORT                     IO_PORTB_01
#define TCFG_ADKEY_AD_CHANNEL               AD_CH_PB1
#define TCFG_ADKEY_EXTERN_UP_ENABLE         ENABLE_THIS_MOUDLE   // 外部上拉 22K 到 VDDIO
#if TCFG_ADKEY_EXTERN_UP_ENABLE
#define R_UP    22      // 外部上拉 22K
#else
#define R_UP    100     // 内部上拉 10K
#endif

/* ADKEY 3 键识别（电源键 0Ω、音量+ 50K、音量- 100K）*/
#define TCFG_ADKEY_AD0      (0)                                       // 0R    -> 电源键
#define TCFG_ADKEY_AD1      (0x3ffL * 50   / (50   + R_UP))           // 50K   -> 音量+
#define TCFG_ADKEY_AD2      (0x3ffL * 100  / (100  + R_UP))           // 100K  -> 音量-
#define TCFG_ADKEY_AD3      (0x3ffL)
#define TCFG_ADKEY_AD4      (0x3ffL)
#define TCFG_ADKEY_AD5      (0x3ffL)
#define TCFG_ADKEY_AD6      (0x3ffL)
#define TCFG_ADKEY_AD7      (0x3ffL)
#define TCFG_ADKEY_AD8      (0x3ffL)
#define TCFG_ADKEY_AD9      (0x3ffL)
#define TCFG_ADKEY_VDDIO    (0x3ffL)
#define TCFG_ADKEY_VOLTAGE0 ((TCFG_ADKEY_AD0 + TCFG_ADKEY_AD1) / 2)
#define TCFG_ADKEY_VOLTAGE1 ((TCFG_ADKEY_AD1 + TCFG_ADKEY_AD2) / 2)
#define TCFG_ADKEY_VOLTAGE2 ((TCFG_ADKEY_AD2 + TCFG_ADKEY_AD3) / 2)
#define TCFG_ADKEY_VOLTAGE3 ((TCFG_ADKEY_AD3 + TCFG_ADKEY_AD4) / 2)
#define TCFG_ADKEY_VOLTAGE4 ((TCFG_ADKEY_AD4 + TCFG_ADKEY_AD5) / 2)
#define TCFG_ADKEY_VOLTAGE5 ((TCFG_ADKEY_AD5 + TCFG_ADKEY_AD6) / 2)
#define TCFG_ADKEY_VOLTAGE6 ((TCFG_ADKEY_AD6 + TCFG_ADKEY_AD7) / 2)
#define TCFG_ADKEY_VOLTAGE7 ((TCFG_ADKEY_AD7 + TCFG_ADKEY_AD8) / 2)
#define TCFG_ADKEY_VOLTAGE8 ((TCFG_ADKEY_AD8 + TCFG_ADKEY_AD9) / 2)
#define TCFG_ADKEY_VOLTAGE9 ((TCFG_ADKEY_AD9 + TCFG_ADKEY_VDDIO) / 2)
#define TCFG_ADKEY_VALUE0                   1     // 0R    -> 电源/播放暂停
#define TCFG_ADKEY_VALUE1                   2     // 50K   -> 音量+
#define TCFG_ADKEY_VALUE2                   3     // 100K  -> 音量-
#define TCFG_ADKEY_VALUE3                   0
#define TCFG_ADKEY_VALUE4                   0
#define TCFG_ADKEY_VALUE5                   0
#define TCFG_ADKEY_VALUE6                   0
#define TCFG_ADKEY_VALUE7                   0
#define TCFG_ADKEY_VALUE8                   0
#define TCFG_ADKEY_VALUE9                   0

//*********************************************************************************//
//                                 irkey 配置                                      //
//*********************************************************************************//
#define TCFG_IRKEY_ENABLE                   DISABLE_THIS_MOUDLE
#define TCFG_IRKEY_PORT                     IO_PORTA_02

//*********************************************************************************//
//                             touch key 配置                                      //
//*********************************************************************************//
#define TCFG_TOUCH_KEY_ENABLE 				DISABLE_THIS_MOUDLE
#define TCFG_TOUCH_KEY_CLK 					TOUCH_KEY_PLL_192M_CLK
#define TCFG_TOUCH_KEY_CHANGE_GAIN 			4
#define TCFG_TOUCH_KEY_PRESS_CFG 			-100
#define TCFG_TOUCH_KEY_RELEASE_CFG0 		-50
#define TCFG_TOUCH_KEY_RELEASE_CFG1 		-80
#define TCFG_TOUCH_KEY0_PORT 				IO_PORTB_06
#define TCFG_TOUCH_KEY0_VALUE 				1
#define TCFG_TOUCH_KEY1_PORT 				IO_PORTB_07
#define TCFG_TOUCH_KEY1_VALUE 				2

//*********************************************************************************//
//                            ctmu touch key 配置                                  //
//*********************************************************************************//
#define TCFG_CTMU_TOUCH_KEY_ENABLE              DISABLE_THIS_MOUDLE
#define TCFG_CTMU_TOUCH_KEY_PRESS_CFG 		   	40
#define TCFG_CTMU_TOUCH_KEY_RELEASE_CFG0 		10
#define TCFG_CTMU_TOUCH_KEY_RELEASE_CFG1 		160
#define TCFG_CTMU_TOUCH_KEY0_PORT 				IO_PORTA_00
#define TCFG_CTMU_TOUCH_KEY0_VALUE 				0
#define TCFG_CTMU_TOUCH_KEY1_PORT 				IO_PORTA_01
#define TCFG_CTMU_TOUCH_KEY1_VALUE 				1

//*********************************************************************************//
//                                 rdec_key 配置                                   //
//*********************************************************************************//
#define TCFG_RDEC_KEY_ENABLE				    DISABLE_THIS_MOUDLE
#define TCFG_RDEC0_ECODE1_PORT					IO_PORTA_02
#define TCFG_RDEC0_ECODE2_PORT					IO_PORTA_03
#define TCFG_RDEC0_KEY0_VALUE 				 	0
#define TCFG_RDEC0_KEY1_VALUE 				 	1
#define TCFG_RDEC1_ECODE1_PORT					IO_PORTB_02
#define TCFG_RDEC1_ECODE2_PORT					IO_PORTB_03
#define TCFG_RDEC1_KEY0_VALUE 				 	2
#define TCFG_RDEC1_KEY1_VALUE 				 	3
#define TCFG_RDEC2_ECODE1_PORT					IO_PORTB_04
#define TCFG_RDEC2_ECODE2_PORT					IO_PORTB_06
#define TCFG_RDEC2_KEY0_VALUE 				 	4
#define TCFG_RDEC2_KEY1_VALUE 				 	5

//*********************************************************************************//
//                                 Audio配置                                       //
//*********************************************************************************//
#define TCFG_AUDIO_ADC_ENABLE				ENABLE_THIS_MOUDLE
// MIC 连接到芯片 MICR 引脚（Pin31），使用右声道，单麦
#define TCFG_AUDIO_ADC_MIC_CHA				LADC_CH_MIC_R
#define TCFG_MIC_CAPLESS_ENABLE				DISABLE_THIS_MOUDLE
#define TCFG_AUDIO_ADC_LDO_SEL				2
#define TCFG_AUDIO_ADC_LINE_CHA0			LADC_LINE1_MASK
#define TCFG_AUDIO_ADC_LINE_CHA1			LADC_CH_LINE0_L
#define TCFG_AUDIO_DAC_ENABLE				ENABLE_THIS_MOUDLE
#define TCFG_AUDIO_DAC_LDO_SEL				1
#define TCFG_AUDIO_DAC_LDO_VOLT				DACVDD_LDO_2_90V
#define TCFG_AUDIO_DAC_PA_PORT				NO_CONFIG_PORT
#define TCFG_AUDIO_DAC_CONNECT_MODE   		DAC_OUTPUT_MONO_LR_DIFF  /* 单声道差分输出：L正相+R反相接喇叭两端，匹配 AXS2005B 差分输入 */
#define CVP_ANS_MODE	0
#define CVP_DNS_MODE	1
#define TCFG_AUDIO_CVP_NS_MODE				CVP_ANS_MODE
#define AUDIO_OUTPUT_WAY_DAC        0
#define AUDIO_OUTPUT_WAY_IIS        1
#define AUDIO_OUTPUT_WAY_FM         2
#define AUDIO_OUTPUT_WAY_HDMI       3
#define AUDIO_OUTPUT_WAY_SPDIF      4
#define AUDIO_OUTPUT_WAY_BT       	5
#define AUDIO_OUTPUT_WAY_DAC_IIS    6
#define AUDIO_OUTPUT_WAY_DONGLE		7
#define AUDIO_OUTPUT_WAY            AUDIO_OUTPUT_WAY_DAC
#define LINEIN_INPUT_WAY            LINEIN_INPUT_WAY_ANALOG
#define AUDIO_OUTPUT_AUTOMUTE       0
#define DAC_AUTO_HIGH_Z_EN          DISABLE
#define VOL_TYPE_DIGITAL		0
#define VOL_TYPE_ANALOG			1
#define VOL_TYPE_AD				2
#define VOL_TYPE_DIGITAL_HW		3
#define VOL_TYPE_DIGGROUP       4
#define SYS_DIGVOL_GROUP_EN     DISABLE
#define SYS_VOL_TYPE            VOL_TYPE_ANALOG
#define MAX_ANA_VOL             (18)        /* 差分输出下匹配的增益范围，保证音量且不破音 */
#define TCFG_AEC_MIC_GAIN_MAX   6           /* 保留 AEC 收敛余量，降低声学反馈风险 */
#define TCFG_AEC_DAC_GAIN_MAX   (16)        /* AXS2005B 差分输入的通话回放安全上限 */
#define TCFG_CALL_USE_DIGITAL_VOLUME		0
#define APP_AUDIO_STATE_WTONE_BY_MUSIC      (1)
#define TONE_MODE_DEFAULE_VOLUME            (0)

//*********************************************************************************//
//                                  充电仓配置                                     //
//*********************************************************************************//
#define TCFG_CHARGESTORE_ENABLE				DISABLE_THIS_MOUDLE
#define TCFG_TEST_BOX_ENABLE			    0
#define TCFG_CHARGESTORE_PORT				IO_PORTA_02
#define TCFG_CHARGESTORE_UART_ID			IRQ_UART1_IDX

//*********************************************************************************//
//                                  LED 配置                                       //
//*********************************************************************************//
#define TCFG_PWMLED_ENABLE					DISABLE_THIS_MOUDLE
#define TCFG_PWMLED_IOMODE					LED_ONE_IO_MODE
#define TCFG_PWMLED_PIN						IO_PORTB_06

//*********************************************************************************//
//                                  UI 配置                                        //
//*********************************************************************************//
#define TCFG_UI_ENABLE 						DISABLE_THIS_MOUDLE
#define TCFG_LRC_LYRICS_ENABLE              DISABLE_THIS_MOUDLE

/* ST7305 全反射单色屏配置 - 使用硬件 SPI2 A组 */
#define TCFG_LCD_ST7305_ENABLE		        ENABLE_THIS_MOUDLE
#define TCFG_LCD_OLED_ENABLE	            DISABLE_THIS_MOUDLE
#define TCFG_SPI_LCD_ENABLE                 ENABLE_THIS_MOUDLE
#define TCFG_SIMPLE_LCD_ENABLE              DISABLE_THIS_MOUDLE
#define TCFG_TFT_LCD_DEV_SPI_HW_NUM			2   // 2: 硬件SPI2
#define LCD_SPI_INTERRUPT_ENABLE             0
#define ALL_KEY_EVENT_CLICK_ONLY	         1

/* ST7305 硬件 SPI2 A组引脚（CLK=PB9, DO=PB10） */
#define LCD_SOFT_SPI_SCL_PORT				IO_PORTB_09     // CLK (硬件SPI2 A组)
#define LCD_SOFT_SPI_SDA_PORT				IO_PORTB_10     // DO/MOSI (硬件SPI2 A组)
#define LCD_SOFT_SPI_CS_PORT				IO_PORTC_02     // CS
#define LCD_SOFT_SPI_RS_PORT				IO_PORTA_10     // RS/DC
#define LCD_SOFT_SPI_RST_PORT				IO_PORTB_11     // RST

/* ST3269 触控配置 */
#define TCFG_TOUCH_ST3269_ENABLE            ENABLE_THIS_MOUDLE
#define ST3269_I2C_SCL_PORT                 IO_PORTA_09     // SCL
#define ST3269_I2C_SDA_PORT                 IO_PORTA_01     // SDA
#define ST3269_INT_PORT                     IO_PORTC_07     // INT

//*********************************************************************************//
//                                  时钟配置                                       //
//*********************************************************************************//
#define TCFG_CLOCK_SYS_SRC					SYS_CLOCK_INPUT_PLL_BT_OSC
#define TCFG_CLOCK_SYS_HZ					24000000
#define TCFG_CLOCK_OSC_HZ					24000000
#define TCFG_CLOCK_MODE                     CLOCK_MODE_ADAPTIVE

//*********************************************************************************//
//                                  低功耗配置                                     //
//*********************************************************************************//
#define TCFG_LOWPOWER_POWER_SEL				PWR_LDO15
#define TCFG_LOWPOWER_BTOSC_DISABLE			0
#define TCFG_LOWPOWER_LOWPOWER_SEL			0  /* disable sleep to keep ST7305 alive */
#define TCFG_LOWPOWER_VDDIOM_LEVEL			VDDIOM_VOL_34V
#define TCFG_LOWPOWER_VDDIOW_LEVEL			VDDIOW_VOL_28V

//*********************************************************************************//
//                                  EQ配置                                         //
//*********************************************************************************//
#define TCFG_EQ_ENABLE                      1
#if TCFG_EQ_ENABLE
#define TCFG_EQ_ONLINE_ENABLE               0
#define TCFG_BT_MUSIC_EQ_ENABLE             1
#define TCFG_PHONE_EQ_ENABLE                1
#define TCFG_MUSIC_MODE_EQ_ENABLE           1
#define TCFG_LINEIN_MODE_EQ_ENABLE          1
#define TCFG_FM_MODE_EQ_ENABLE              0
#define TCFG_SPDIF_MODE_EQ_ENABLE           0
#define TCFG_PC_MODE_EQ_ENABLE              1
#define TCFG_AUDIO_OUT_EQ_ENABLE			0
#define TCFG_USE_EQ_FILE                    0
#define EQ_SECTION_MAX                      20
#endif
#define TCFG_DRC_ENABLE						1
#if TCFG_DRC_ENABLE
#define TCFG_BT_MUSIC_DRC_ENABLE            1
#define TCFG_MUSIC_MODE_DRC_ENABLE          1
#define TCFG_LINEIN_MODE_DRC_ENABLE         1
#define TCFG_FM_MODE_DRC_ENABLE             0
#define TCFG_SPDIF_MODE_DRC_ENABLE          0
#define TCFG_PC_MODE_DRC_ENABLE             1
#define TCFG_AUDIO_OUT_DRC_ENABLE			0
#endif
#define TCFG_ONLINE_ENABLE                  (TCFG_EQ_ONLINE_ENABLE)
#define TCFG_ONLINE_TX_PORT					IO_PORT_DP
#define TCFG_ONLINE_RX_PORT					IO_PORT_DM

//*********************************************************************************//
//                                  mic effect 配置                                //
//*********************************************************************************//
#define TCFG_MIC_EFFECT_ENABLE       DISABLE
#define TCFG_MIC_EFFECT_DEBUG        0
#define TCFG_MIC_EFFECT_ONLINE_ENABLE  0
#define MIC_EFFECT_REVERB             0
#define MIC_EFFECT_ECHO               1
#define TCFG_MIC_EFFECT_SEL           MIC_EFFECT_ECHO
#if TCFG_EQ_ENABLE
#define  MIC_EFFECT_EQ_EN             0
#endif
#if TCFG_MIC_EFFECT_ENABLE
#ifdef TCFG_AEC_ENABLE
#undef TCFG_AEC_ENABLE
#define TCFG_AEC_ENABLE 0
#endif
#endif
#define TCFG_MIC_DODGE_EN  0
#define TCFG_REVERB_SAMPLERATE_DEFUAL  (44100)
#define MIC_EFFECT_SAMPLERATE			(16000L)
#define TCFG_LOUDSPEAKER_ENABLE            DISABLE
#define TCFG_USB_MIC_ECHO_ENABLE           DISABLE
#define TCFG_USB_MIC_DATA_FROM_MICEFFECT   DISABLE
#define TCFG_KARAOKE_EARPHONE              DISABLE

//*********************************************************************************//
//                                  g-sensor配置                                   //
//*********************************************************************************//
#define TCFG_GSENSOR_ENABLE                       0
#define TCFG_DA230_EN                             0
#define TCFG_SC7A20_EN                            0
#define TCFG_STK8321_EN                           0
#define TCFG_GSENOR_USER_IIC_TYPE                 0

//*********************************************************************************//
//                                  系统配置                                         //
//*********************************************************************************//
#define TCFG_AUTO_SHUT_DOWN_TIME		    0
#define TCFG_SYS_LVD_EN						1
#define TCFG_POWER_ON_NEED_KEY				0
#define TWFG_APP_POWERON_IGNORE_DEV         4000

//*********************************************************************************//
//                                  蓝牙配置                                       //
//*********************************************************************************//
#define TCFG_USER_TWS_ENABLE                0
#define TCFG_USER_BLE_ENABLE                1
#define TCFG_USER_BT_CLASSIC_ENABLE         1
#define TCFG_BT_SUPPORT_AAC                 0
#define TCFG_USER_EMITTER_ENABLE            0
#define TCFG_BT_SNIFF_ENABLE                0
#define USER_SUPPORT_PROFILE_SPP    1
#define USER_SUPPORT_PROFILE_HFP    1
#define USER_SUPPORT_PROFILE_A2DP   1
#define USER_SUPPORT_PROFILE_AVCTP  1
#define USER_SUPPORT_PROFILE_HID    1
#define USER_SUPPORT_PROFILE_PNP    1
#define USER_SUPPORT_PROFILE_PBAP   0
#define USER_SUPPORT_DUAL_A2DP_SOURCE              0
#if TCFG_USER_TWS_ENABLE
#define TCFG_BD_NUM						    1
#define TCFG_AUTO_STOP_PAGE_SCAN_TIME       0
#define TCFG_USER_ESCO_SLAVE_MUTE           0
#else
#define TCFG_BD_NUM						    1
#define TCFG_AUTO_STOP_PAGE_SCAN_TIME       0
#define TCFG_USER_ESCO_SLAVE_MUTE           0
#endif
#define BT_INBAND_RINGTONE                  0
#define BT_PHONE_NUMBER                     1
#define BT_SYNC_PHONE_RING                  0
#define BT_SUPPORT_DISPLAY_BAT              1
#define BT_SUPPORT_MUSIC_VOL_SYNC           1
#define TCFG_BLUETOOTH_BACK_MODE			1
#if (TCFG_USER_TWS_ENABLE && TCFG_BLUETOOTH_BACK_MODE) && (TCFG_BT_SNIFF_ENABLE==0) && defined(CONFIG_LOCAL_TWS_ENABLE)
#define TCFG_DEC2TWS_ENABLE					1
#define TCFG_PCM_ENC2TWS_ENABLE				1
#define TCFG_PCM2TWS_SBC_ENABLE				1
#define TCFG_TONE2TWS_ENABLE				1
#else
#define TCFG_DEC2TWS_ENABLE					0
#define TCFG_PCM_ENC2TWS_ENABLE				0
#define TCFG_PCM2TWS_SBC_ENABLE				0
#define TCFG_TONE2TWS_ENABLE				0
#endif
#define APP_ONLINE_DEBUG                    0

//*********************************************************************************//
//                                  REC 配置                                       //
//*********************************************************************************//
#define RECORDER_MIX_EN						DISABLE
#define TCFG_RECORD_FOLDER_DEV_ENABLE       DISABLE
#if RECORDER_MIX_EN
#ifdef TCFG_AEC_ENABLE
#undef TCFG_AEC_ENABLE
#define TCFG_AEC_ENABLE 0
#endif
#endif

//*********************************************************************************//
//                                  linein配置                                     //
//*********************************************************************************//
#define TCFG_LINEIN_ENABLE					TCFG_APP_LINEIN_EN
#if (RECORDER_MIX_EN)
#define TCFG_LINEIN_LR_CH					AUDIO_LIN0L_CH
#else
#define TCFG_LINEIN_LR_CH					AUDIO_LIN0_LR
#endif
#define TCFG_LINEIN_CHECK_PORT				NO_CONFIG_PORT
#define TCFG_LINEIN_PORT_UP_ENABLE        	1
#define TCFG_LINEIN_PORT_DOWN_ENABLE       	0
#define TCFG_LINEIN_AD_CHANNEL             	NO_CONFIG_PORT
#define TCFG_LINEIN_VOLTAGE                	0
#if(TCFG_MIC_EFFECT_ENABLE)
#define TCFG_LINEIN_INPUT_WAY               LINEIN_INPUT_WAY_ANALOG
#else
#if (RECORDER_MIX_EN)
#define TCFG_LINEIN_INPUT_WAY               LINEIN_INPUT_WAY_ADC
#else
#define TCFG_LINEIN_INPUT_WAY               LINEIN_INPUT_WAY_ADC
#endif
#endif
#define TCFG_LINEIN_MULTIPLEX_WITH_FM		DISABLE
#define TCFG_LINEIN_MULTIPLEX_WITH_SD		DISABLE
#define TCFG_LINEIN_SD_PORT		            0

//*********************************************************************************//
//                                  music 配置                                     //
//*********************************************************************************//
#define TCFG_DEC_G729_ENABLE                ENABLE
#define TCFG_DEC_MP3_ENABLE					ENABLE
#define TCFG_DEC_WMA_ENABLE					ENABLE
#define TCFG_DEC_WAV_ENABLE					ENABLE
#define TCFG_DEC_FLAC_ENABLE				ENABLE
#define TCFG_DEC_APE_ENABLE					ENABLE
#define TCFG_DEC_M4A_ENABLE					ENABLE
#define TCFG_DEC_ALAC_ENABLE				ENABLE
#define TCFG_DEC_AMR_ENABLE					ENABLE
#define TCFG_DEC_DTS_ENABLE					ENABLE
#define TCFG_DEC_G726_ENABLE			    DISABLE
#define TCFG_DEC_MIDI_ENABLE			    DISABLE
#define TCFG_DEC_MTY_ENABLE					DISABLE
#define TCFG_DEC_SBC_ENABLE					ENABLE
#define TCFG_DEC_PCM_ENABLE					ENABLE
#define TCFG_DEC_CVSD_ENABLE				ENABLE
#define TCFG_DEC_WTGV2_ENABLE				DISABLE
#define TCFG_DEC_ID3_V1_ENABLE				DISABLE
#define TCFG_DEC_ID3_V2_ENABLE				DISABLE
#define TCFG_DEC_DECRYPT_ENABLE				DISABLE
#define TCFG_DEC_DECRYPT_KEY				(0x12345678)
#define TCFG_SPEED_PITCH_ENABLE             DISABLE

//*********************************************************************************//
//                                  fm 配置                                     //
//*********************************************************************************//
#define TCFG_FM_ENABLE							TCFG_APP_FM_EN
#define TCFG_FM_INSIDE_ENABLE					ENABLE
#define TCFG_FM_RDA5807_ENABLE					DISABLE
#define TCFG_FM_BK1080_ENABLE					DISABLE
#define TCFG_FM_QN8035_ENABLE					DISABLE
#define TCFG_FMIN_LADC_IDX					1
#define TCFG_FMIN_LR_CH						AUDIO_LIN1_LR
#define TCFG_FM_INPUT_WAY               LINEIN_INPUT_WAY_ANALOG
#if (TCFG_FM_INSIDE_ENABLE && TCFG_FM_ENABLE)
#if (((TCFG_USER_TWS_ENABLE) || (RECORDER_MIX_EN) || (TCFG_MIC_EFFECT_ENABLE)))
#define TCFG_CODE_RUN_RAM_FM_MODE 					DISABLE_THIS_MOUDLE
#else
#define TCFG_CODE_RUN_RAM_FM_MODE 					ENABLE_THIS_MOUDLE
#endif
#else
#define TCFG_CODE_RUN_RAM_FM_MODE 					DISABLE_THIS_MOUDLE
#endif
#if (TCFG_CODE_RUN_RAM_FM_MODE && TCFG_UI_ENABLE)
#undef TCFG_LED7_RUN_RAM
#define TCFG_LED7_RUN_RAM 					ENABLE_THIS_MOUDLE
#endif

//*********************************************************************************//
//                                  fm emitter 配置                                //
//*********************************************************************************//
#define TCFG_APP_FM_EMITTER_EN                  DISABLE_THIS_MOUDLE
#define TCFG_FM_EMITTER_INSIDE_ENABLE			DISABLE
#define TCFG_FM_EMITTER_AC3433_ENABLE			DISABLE
#define TCFG_FM_EMITTER_QN8007_ENABLE			DISABLE
#define TCFG_FM_EMITTER_QN8027_ENABLE			DISABLE

//*********************************************************************************//
//                                  rtc 配置                               //
//*********************************************************************************//
#define TCFG_RTC_ENABLE						TCFG_APP_RTC_EN
#define TCFG_USE_VIRTUAL_RTC                  0

//*********************************************************************************//
//                                  SPDIF & ARC 配置                               //
//*********************************************************************************//
#define TCFG_SPDIF_ENABLE                       TCFG_APP_SPDIF_EN
#define TCFG_SPDIF_OUTPUT_ENABLE                ENABLE
#define TCFG_HDMI_ARC_ENABLE                    ENABLE
#define TCFG_HDMI_CEC_PORT                      IO_PORTA_02

//*********************************************************************************//
//                                  IIS 配置                                     //
//*********************************************************************************//
#if (AUDIO_OUTPUT_WAY == AUDIO_OUTPUT_WAY_IIS) || (AUDIO_OUTPUT_WAY == AUDIO_OUTPUT_WAY_DAC_IIS)
#define TCFG_IIS_ENABLE                       ENABLE_THIS_MOUDLE
#else
#define TCFG_IIS_ENABLE                       DISABLE_THIS_MOUDLE
#endif
#define TCFG_IIS_MODE                         (0)
#define TCFG_IIS_OUTPUT_EN                    (ENABLE && TCFG_IIS_ENABLE)
#define TCFG_IIS_OUTPUT_PORT                  ALINK0_PORTA
#define TCFG_IIS_OUTPUT_CH_NUM                1
#define TCFG_IIS_OUTPUT_SR                    44100
#define TCFG_IIS_OUTPUT_DATAPORT_SEL          0
#define TCFG_IIS_INPUT_EN                    (DISABLE && TCFG_IIS_ENABLE)
#define TCFG_IIS_INPUT_PORT                  ALINK0_PORTA
#define TCFG_IIS_INPUT_CH_NUM                1
#define TCFG_IIS_INPUT_SR                    44100
#define TCFG_IIS_INPUT_DATAPORT_SEL          1

//*********************************************************************************//
//                                  fat 文件系统配置                               //
//*********************************************************************************//
#define CONFIG_FATFS_ENABLE					ENABLE

//*********************************************************************************//
//                                  encoder 配置                                   //
//*********************************************************************************//
#define TCFG_ENC_CVSD_ENABLE               ENABLE
#define TCFG_ENC_MSBC_ENABLE               ENABLE
#define TCFG_ENC_G726_ENABLE               ENABLE
#define TCFG_ENC_MP3_ENABLE                ENABLE
#define TCFG_ENC_ADPCM_ENABLE              ENABLE
#define TCFG_ENC_PCM_ENABLE                ENABLE
#define TCFG_ENC_SBC_ENABLE                ENABLE
#define TCFG_ENC_OPUS_ENABLE               DISABLE
#define TCFG_ENC_SPEEX_ENABLE              DISABLE

//*********************************************************************************//
//ali ai profile
#define DUEROS_DMA_EN              0
#define TRANS_DATA_EN              1
#define	ANCS_CLIENT_EN			   0
#if (DUEROS_DMA_EN || TRANS_DATA_EN || ANCS_CLIENT_EN)
#define BT_FOR_APP_EN			   1
#else
#define BT_FOR_APP_EN			   0
#endif

//*********************************************************************************//
//                                 电源切换配置                                    //
//*********************************************************************************//
#define CONFIG_PHONE_CALL_USE_LDO15	    1

//*********************************************************************************//
//            解码叠加配置
//*********************************************************************************//
#define DEC_MIX_ENABLE						  0

//*********************************************************************************//
//                                人声消除使能
//*********************************************************************************//
#define AUDIO_VOCAL_REMOVE_EN       0

//*********************************************************************************//
//          等响度
//*********************************************************************************//
#define AUDIO_EQUALLOUDNESS_CONFIG  0
#define AUDIO_SURROUND_CONFIG     0
#define AUDIO_VBASS_CONFIG        0
#define AUDIO_SPECTRUM_CONFIG     0
#define AUDIO_MIDI_CTRL_CONFIG    0

//*********************************************************************************//
//                                 编译警告                                         //
//*********************************************************************************//
#if ((ANCS_CLIENT_EN || TRANS_DATA_EN || ((TCFG_ONLINE_TX_PORT == IO_PORT_DP) && TCFG_ONLINE_ENABLE)) && (TCFG_PC_ENABLE || TCFG_UDISK_ENABLE || TCFG_SD0_PORTS == 'E'))
#endif
#if ((TCFG_ONLINE_TX_PORT == IO_PORT_DP) && TCFG_ONLINE_ENABLE && TCFG_EQ_ONLINE_ENABLE) && (TCFG_PC_ENABLE || TCFG_UDISK_ENABLE)
#error "eq online adjust enable, plaease close usb marco"
#endif
#if TCFG_UI_ENABLE
#if ((TCFG_SPI_LCD_ENABLE &&  TCFG_CODE_FLASH_ENABLE) && (TCFG_FLASH_DEV_SPI_HW_NUM == TCFG_TFT_LCD_DEV_SPI_HW_NUM))
#error "flash spi port == lcd spi port, please close one !!!"
#endif
#if ((TCFG_SPI_LCD_ENABLE &&  TCFG_SIMPLE_LCD_ENABLE))
#error "TCFG_SPI_LCD_ENABLE and TCFG_SIMPLE_LCD_ENABLE, please close one !!!"
#endif
#endif
#if((TRANS_DATA_EN + DUEROS_DMA_EN + ANCS_CLIENT_EN) > 1)
#error "they can not enable at the same time,just select one!!!"
#endif
#if (TCFG_DEC2TWS_ENABLE && (TCFG_MIC_EFFECT_ENABLE ||TCFG_APP_RECORD_EN || TCFG_APP_RTC_EN ||TCFG_DRC_ENABLE))
#error "对箱支持音源转发，请关闭混响录音等功能 !!!"
#endif
#if (TCFG_MIC_EFFECT_ENABLE && (TCFG_DEC_APE_ENABLE || TCFG_DEC_FLAC_ENABLE || TCFG_DEC_DTS_ENABLE))
#endif
#if (TCFG_REVERB_DODGE_EN && (USER_DIGITAL_VOLUME_ADJUST_ENABLE == 0))
#error "使用闪避功能，打开自定义数字音量调节 !!!"
#endif
#if ((TCFG_NORFLASH_DEV_ENABLE || TCFG_NOR_FS_ENABLE) &&  TCFG_UI_ENABLE)
#error "引脚复用问题，使用norflash需要关闭UI ！！！"
#endif
#if ((TCFG_APP_RECORD_EN) && (TCFG_USER_TWS_ENABLE))
#error "TWS 暂不支持录音功能"
#endif
#if ((AUDIO_EQUALLOUDNESS_CONFIG) && (SYS_VOL_TYPE == VOL_TYPE_ANALOG))
#error "开启等响度 需要使用数字音量"
#endif
#if ((TCFG_APP_FM_EN) && (TCFG_MIC_EFFECT_ENABLE) && (RECORDER_MIX_EN))
#error "FM模式下开混响暂不支持混合录音"
#endif
#if AUDIO_EQUALLOUDNESS_CONFIG
#if (TCFG_EQ_ENABLE == 0)
#error "开启等响度 需要打开EQ总使能"
#endif
#if (TCFG_EQ_ENABLE && TCFG_BT_MUSIC_EQ_ENABLE)
#error "开启等响度 需要打开EQ总使能，关闭其他模式的eq"
#endif
#endif
#if TCFG_MIC_DODGE_EN
#if !SYS_DIGVOL_GROUP_EN
#error "请使能软件数字音量SYS_DIGVOL_GROUP_EN"
#endif
#endif

//*********************************************************************************//
//                                 配置结束                                         //
//*********************************************************************************//

#endif //CONFIG_BOARD_AC6956C_ST7305
#endif //CONFIG_BOARD_AC6956C_ST7305_CFG_H
