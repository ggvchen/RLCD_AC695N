# AC6956C 硬件设计文档

## 项目概述

- **芯片型号**: AC6956C (QFN32)
- **屏幕**: ST7305 驱动，400x300 分辨率，全反射单色屏
- **触控**: ST3269 触控 IC
- **麦克风**: 单麦，接芯片 MICR 引脚
- **按键**: 3 键 AD 识别（PA6，外部上拉 100K）
- **SDK版本**: AC695N Soundbox SDK Release 3.0.5

---

## 一、引脚分配总表

### 1.1 ST7305 屏幕（硬件 SPI2 A组）

| ST7305 引脚 | AC6956C 引脚 | 芯片引脚号 | 说明 |
|------------|-------------|-----------|------|
| CLK | PB9 | Pin 7 | SPI 时钟（硬件 SPI2 A组） |
| DO/MOSI | PB10 | Pin 6 | SPI 数据输出（硬件 SPI2 A组） |
| CS | PC2 | Pin 22 | 片选 |
| RS/DC | PA10 | Pin 25 | 数据/命令选择 |
| RST | PB11 | Pin 5 | 复位 |

> **注意**: PB9/PB10 匹配 SPI2 A 组（CLK/DO），使用**硬件 SPI** 驱动，效率更高。

### 1.2 ST3269 触控（I2C 软件模拟）

| ST3269 引脚 | AC6956C 引脚 | 芯片引脚号 | 说明 |
|------------|-------------|-----------|------|
| SDA | PA1 | Pin 27 | I2C 数据 |
| SCL | PA9 | Pin 26 | I2C 时钟 |
| INT | PC7 | Pin 29 | 触摸中断 |

### 1.3 音频部分

| 功能 | AC6956C 引脚 | 芯片引脚号 | 说明 |
|------|-------------|-----------|------|
| 左声道输出 (SPK_L) | DACL | Pin 2 | 扬声器左声道 |
| 右声道输出 (SPK_R) | DACR | Pin 3 | 扬声器右声道 |
| VCOM | VCOM | Pin 1 | DAC 公共电压 |
| 麦克风输入 | MICR | Pin 30 | 芯片内部 MICR 引脚，单麦 |

### 1.4 SD 卡（SPI 模式）

| SD 引脚 | AC6956C 引脚 | 芯片引脚号 | 说明 |
|--------|-------------|-----------|------|
| CLK | PC5 | Pin 19 | SPI 时钟 |
| CMD (MOSI) | PC4 | Pin 20 | 命令/数据输出 |
| DATA0 (MISO) | PC3 | Pin 21 | 数据输入 |

### 1.5 其他

| 功能 | AC6956C 引脚 | 芯片引脚号 | 说明 |
|------|-------------|-----------|------|
| USB 数据+ | USBDP | Pin 24 | USB 接口 |
| USB 数据- | USBDM | Pin 23 | USB 接口 |
| 蓝牙晶振 | BT_OSC0 | Pin 18 | 外接 24MHz |
| 蓝牙晶振 | BT_OSC1 | Pin 17 | 外接 24MHz |
| AD 按键 | PB1 | Pin 13 | 3 键 AD 识别（外部上拉 100K） |
| 电池/电源 | VBAT | Pin 10 | 电池供电 |
| LDO 输入 | LDO_IN/PB5 | Pin 9 | LDO 输入/复用 PB5 |
| 模拟电源 | BT_AVDD | Pin 11 | 蓝牙模拟电源 |
| 数字地 | GND | Pin 9/32 | 接地 |
| IO 电源 | VDDIO | Pin 31 | 3.3V 供电 |
| MIC 偏置 | FMIP | Pin 4 | 麦克风偏置电压 |

---

## 二、SDK 配置映射

### 2.1 屏幕配置（硬件 SPI2）

```c
#define TCFG_SPI_LCD_ENABLE     ENABLE_THIS_MOUDLE
#define TCFG_TFT_LCD_DEV_SPI_HW_NUM  2   // 使用硬件 SPI2
#define LCD_SOFT_SPI_SCL_PORT   IO_PORTB_09     // PB9 (CLK)
#define LCD_SOFT_SPI_SDA_PORT   IO_PORTB_10     // PB10 (DO/MOSI)
#define LCD_SOFT_SPI_CS_PORT    IO_PORTC_02     // PC2
#define LCD_SOFT_SPI_RS_PORT    IO_PORTA_10     // PA10
#define LCD_SOFT_SPI_RST_PORT   IO_PORTB_11     // PB11
```

> **SPI2 A 组**: CLK=PB9, DO=PB10，SDK 内部自动配置，无需手动初始化 CLK/DO 引脚。

### 2.2 触控配置

```c
#define TCFG_SW_I2C0_CLK_PORT   IO_PORTA_09     // PA9
#define TCFG_SW_I2C0_DAT_PORT   IO_PORTA_01     // PA1
#define ST3269_INT_PORT         IO_PORTC_07     // PC7
```

### 2.3 音频配置

```c
#define TCFG_AUDIO_DAC_CONNECT_MODE     DAC_OUTPUT_LR
#define TCFG_AUDIO_ADC_MIC_CHA          LADC_CH_MIC_R        // MICR 引脚，单麦
```

### 2.4 AD 按键配置

PB1 通过外部 100K 上拉到 VDDIO，3 个按键分别通过不同电阻到 GND，由 ADC 识别：

```c
#define TCFG_ADKEY_ENABLE                ENABLE_THIS_MOUDLE
#define TCFG_ADKEY_PORT                  IO_PORTB_01
#define TCFG_ADKEY_AD_CHANNEL            AD_CH_PB1
#define TCFG_ADKEY_EXTERN_UP_ENABLE      ENABLE_THIS_MOUDLE
#define R_UP                             100   // 外部上拉 100K
```

| 按键 | 串联电阻 | ADC 电压（典型）| 事件 |
|------|---------|----------------|------|
| 电源/播放暂停 | 0Ω | ≈ 0V | KEY_AD0 (value=1) |
| 音量+ | 50KΩ | ≈ VDDIO × 50/150 | KEY_AD1 (value=2) |
| 音量- | 100KΩ | ≈ VDDIO × 100/200 | KEY_AD2 (value=3) |

### 2.5 SD 卡配置

```c
#define TCFG_SD1_ENABLE         ENABLE_THIS_MOUDLE
#define TCFG_SD1_PORTS          'A'     // 使用 A 组引脚
// SD1 A组: CMD:PC3 CLK:PC4 DAT0:PC5
```

---

## 三、引脚冲突分析

### 3.1 已解决冲突

| 引脚 | 功能 A | 功能 B | 解决方案 |
|------|--------|--------|------|
| PB10 | 麦克风 | 屏幕 SPI DO | 麦克风改用 MICR 引脚，PB10 用于 SPI |
| PB9 | 屏幕 SPI CLK | SD0 B组 CLK | SD 卡改用 SD1 A 组（PC3/PC4/PC5）|

### 3.2 当前引脚分配（无冲突）

| 引脚 | 用途 | 备注 |
|------|------|------|
| PB9 | SPI2 CLK | 屏幕 |
| PB10 | SPI2 DO | 屏幕 |
| PB1 | ADKEY | 3 键识别 |
| PA1/PA9 | 触控 I2C | ST3269 |

---

## 四、版本更新记录

### 2026-07-14 v1.3

**引脚更正**

| 项目 | 更正前 | 更正后 | 说明 |
|------|--------|--------|------|
| LCD SCL | PB8 | PB9 | 匹配 SPI2 A组 CLK |
| LCD SDA | PB9 | PB10 | 匹配 SPI2 A组 DO |
| SPI 模式 | 软件模拟 | 硬件 SPI2 | 提升传输效率 |
| PB10 原用途 | 麦克风 | 已改 MIC 引脚 | PB10 现用于屏幕 SPI |

> **更新**: 屏幕改用**硬件 SPI2 A 组**（CLK=PB9, DO=PB10），PB8 不再使用。麦克风接芯片内部 MICR 引脚（Pin 30），PB10 空出用于屏幕 SPI。

### 2026-07-14 v1.2

**引脚更正**

| 项目 | 更正前 | 更正后 | 说明 |
|------|--------|--------|------|
| 麦克风 | PB10 | MICR | 接芯片内部 MICR 引脚（Pin 30），不再使用 PB10 |
| 按键方案 | 独立 IO 按键 | AD 识别 | 3 键共用 PA6，外部上拉 100K |
| 电源键 | PB0 单 IO | PA6 + 0Ω 电阻 | KEY_AD0 |
| 音量+ | PA8 单 IO | PA6 + 50K 电阻 | KEY_AD1 |
| 音量- | PA2 单 IO | PA6 + 100K 电阻 | KEY_AD2 |

> **说明**: AC6956C 的 AD 通道不支持 PA3，所以 ADKEY 引脚从 PA3 改为 PA6（Pin 16，支持 ADC）。

### 2026-07-14 v1.1

**引脚更正**

| 项目 | 更正前 | 更正后 | 说明 |
|------|--------|--------|------|
| TP_SDA | - | PA1 | 触控 I2C 数据线 |
| TP_SCL | - | PA9 | 触控 I2C 时钟线 |
| lcd_RS | - | PA10 | **仅用于屏幕 RS，不接触控** |
| 麦克风 | - | PB10 | 单麦克风输入（v1.2 已改为 MICR 引脚） |
| LCD 规格 | - | 400x300 | 全反射单色屏（ST7305 驱动） |

- 触控引脚已统一为 **PA9(SCL) + PA1(SDA)**，INT 保持 PC7
- PA10 不再复用为触控 SCL，仅作为屏幕 RS 控制
- 软件编译验证通过，生成 `jl_isd_all.fw`

## 四、屏幕规格

| 参数 | 值 |
|------|-----|
| 驱动 IC | ST7305 |
| 分辨率 | 400 x 300 |
| 显示模式 | 全反射单色 |
| 颜色深度 | 1-bit (黑白) 或 4-bit 灰度 |
| 接口类型 | 4-line SPI |
| 工作电压 | 3.3V |
| 背光 | 无（全反射屏不需要背光） |

---

## 五、触控规格

| 参数 | 值 |
|------|-----|
| 驱动 IC | ST3269 |
| 接口 | I2C |
| I2C 地址 | 0x38 (7-bit) |
| 最大触控点数 | 5 点 |
| 中断模式 | 低电平触发 |

---

## 六、注意事项

1. **软件 SPI**: 由于 PB8/PB9 不匹配硬件 SPI 分组，屏幕驱动使用软件 SPI 实现。
2. **SD 卡引脚冲突**: 屏幕与 SD0 B 组共用 PB8/PB9，需调整 SD 配置。
3. **触控中断**: PC7 需配置为输入模式，外部上拉电阻建议 10K。
4. **I2C 上拉**: PA1/PA9 需外部 4.7K 上拉电阻。
5. **全反射屏**: ST7305 为全反射屏，无需背光驱动，可节省背光引脚和功耗。
6. **单麦克风**: 麦克风接芯片内部 MICR 引脚（Pin 30），SDK 配置中需指定 `LADC_CH_MIC_R`；MICBIAS 需外接 2.2nF 滤波电容和 4.7uF 耦合电容。
7. **DAC 输出**: DACL/DACR 直接驱动扬声器，需注意输出功率和阻抗匹配。
8. **AD 按键**: PB1 外部上拉 100K 到 VDDIO；按键串联电阻 0Ω/50KΩ/100KΩ 分别对应电源/音量+/音量-。

---

## 七、AI 助手功能说明

### 7.1 功能概述

基于杰理 AC6956C 芯片实现的 AI 助手功能，通过蓝牙 SPP 协议连接手机，利用手机网络访问云端 AI 服务。

**核心功能:**
- 蓝牙 SPP 数据透传
- 语音交互（录音发送 + TTS 播放）
- 文本消息显示
- 全反射屏 UI 界面

### 7.2 系统架构

```
┌─────────────────────────────────────────────────────┐
│                    AI 助手主模块                     │
│  ┌──────────────┐  ┌──────────────┐  ┌───────────┐ │
│  │  蓝牙透传    │──│  协议解析    │──│  UI 显示  │ │
│  │  bt_data_   │  │  protocol_   │  │  ai_ui    │ │
│  │  trans.c    │  │  parser.c    │  │  .c       │ │
│  └──────────────┘  └──────────────┘  └───────────┘ │
│         │                  │                        │
│         ▼                  ▼                        │
│  ┌──────────────┐  ┌──────────────┐                │
│  │  语音交互    │──│  数据收发    │                │
│  │  voice_     │  │  protocol_   │                │
│  │  assistant.c│  │  parser.c    │                │
│  └──────────────┘  └──────────────┘                │
└─────────────────────────────────────────────────────┘
          │                    │
          ▼                    ▼
┌───────────────────┐  ┌─────────────────────┐
│   手机 APP        │──│  云端 AI 服务        │
│   (蓝牙 SPP)      │  │  (HTTP/HTTPS)       │
└───────────────────┘  └─────────────────────┘
```

### 7.3 通信协议

**帧格式:** `[0xAA][version][type][reserved][len][payload][checksum][0x55]`

| 字段 | 长度 | 说明 |
|------|------|------|
| HEAD | 1 字节 | 固定为 0xAA |
| version | 1 字节 | 协议版本（0x01） |
| type | 1 字节 | 消息类型 |
| reserved | 1 字节 | 保留字段 |
| len | 2 字节 | payload 长度 |
| payload | len 字节 | 实际数据 |
| checksum | 1 字节 | 校验和 |
| TAIL | 1 字节 | 固定为 0x55 |

**消息类型:**

| 类型 | 值 | 说明 |
|------|-----|------|
| 文本消息 | 0x01 | 文本数据 |
| 语音数据 | 0x02 | PCM/ADPCM 语音数据 |
| 状态信息 | 0x03 | 设备状态 |
| 命令控制 | 0x04 | 控制命令 |
| 事件通知 | 0x05 | 事件消息 |

### 7.4 按键功能映射

| 按键 | 事件 | 功能 |
|------|------|------|
| KEY_AD0 (电源) | 短按 | 开始/停止录音 |
| KEY_AD1 (音量+) | 短按 | 发送测试消息 |
| KEY_AD2 (音量-) | 短按 | 清空屏幕 |

### 7.5 工作流程

1. **蓝牙连接**: 设备开机后进入蓝牙配对模式，手机通过 SPP 协议连接
2. **连接成功**: 屏幕显示"蓝牙已连接"，定时检测连接状态
3. **语音交互**: 按下 KEY_AD0 开始录音，再次按下停止并发送
4. **数据传输**: 录音数据通过蓝牙透传给手机，手机转发至云端
5. **结果显示**: 云端返回文本/TTS，设备显示文本并播放语音

---

## 八、文件索引

| 文件 | 路径 | 说明 |
|------|------|------|
| 板级配置 | `sdk/apps/soundbox/board/br23/board_config.h` | 开发板选择 |
| LCD 配置 | `sdk/apps/soundbox/board/br23/board_ac695x_lcd/board_ac695x_lcd_cfg.h` | LCD/触控参数 |
| 板级初始化 | `sdk/apps/soundbox/board/br23/board_ac695x_lcd/board_ac695x_lcd.c` | 外设初始化 |
| ST7305 驱动 | `sdk/cpu/br23/ui_driver/lcd_spi/spi_lcd_st7305.c` | 屏幕驱动 |
| ST3269 驱动 | `sdk/apps/soundbox/touch/st3269.c` | 触控驱动 |
| **AI 助手主模块** | `sdk/apps/soundbox/ai_assistant/ai_assistant.c` | AI 助手主逻辑 |
| **蓝牙透传** | `sdk/apps/soundbox/ai_assistant/bt_data_trans.c` | SPP 数据收发 |
| **协议解析** | `sdk/apps/soundbox/ai_assistant/protocol_parser.c` | 通信协议解析 |
| **UI 界面** | `sdk/apps/soundbox/ai_assistant/ai_assistant_ui.c` | 屏幕显示 |
| **语音交互** | `sdk/apps/soundbox/ai_assistant/voice_assistant.c` | 录音和 TTS |
| **配置文件** | `sdk/apps/soundbox/board/br23/board_ac6956c_st7305/board_ac6956c_st7305_cfg.h` | SPP 配置 |

---

*文档版本: 1.4*
*更新日期: 2026-07-14*
