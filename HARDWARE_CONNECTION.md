# ESP32-S3 MAX98357A 硬件连接说明

## I2S 引脚连接

| ESP32-S3 GPIO | MAX98357A 引脚 | 功能说明                        |
| ------------- | ------------ | --------------------------- |
| GPIO4         | BCLK         | 位时钟 (Bit Clock)             |
| GPIO5         | LRC/WS       | 左右时钟/字选择 (Left/Right Clock) |
| GPIO6         | DIN          | 数据输入 (Data In)              |
| GPIO7         | SD_MODE      | 关断模式控制 (Shutdown Mode)      |
| 3.3V          | VIN          | 电源输入                        |
| GND           | GND          | 地线                          |

## 引脚配置详情

### I2S 信号引脚

- **BCLK (GPIO4)**: I2S 位时钟，由 ESP32-S3 产生
- **LRC/WS (GPIO5)**: 左右声道选择信号，低电平=左声道，高电平=右声道
- **DIN (GPIO6)**: I2S 数据输出，从 ESP32-S3 发送到 MAX98357A

### 控制引脚

- **SD_MODE (GPIO7)**: MAX98357A 关断模式控制
  - 高电平 (1): 正常工作模式
  - 低电平 (0): 关断模式（低功耗）
  - 程序启动时会自动设置为高电平

## 音频参数配置

当前配置的音频参数：

- **采样率**: 44100 Hz (CD 音质)
- **位深度**: 16-bit
- **声道**: 立体声 (Stereo)
- **测试音频率**: 440 Hz (A4 音符)
- **振幅**: 50% (避免失真)

## 修改引脚配置

如需修改 GPIO 引脚，可以编辑 `main/Kconfig.projbuild` 文件中的默认值，或者通过 `idf.py menuconfig` 进行配置：

```bash
idf.py menuconfig
# 导航到: Component config -> MAX98357A Audio Configuration
```

## 故障排查

### 没有声音输出

1. 检查所有连线是否正确
2. 确认 SD_MODE 引脚为高电平 (3.3V)
3. 使用示波器检查 BCLK 和 LRC 是否有波形
4. 查看串口日志确认 I2S 初始化成功

### I2S 无波形

1. 确认已调用 `i2s_channel_enable()`
2. 检查 GPIO 配置是否与硬件连接一致
3. 确认 I2S 通道创建成功

### 编译错误

1. 运行 `idf.py fullclean` 清理构建
2. 重新编译: `idf.py build`

## 测试方法

烧录程序后，ESP32-S3 会持续输出 440Hz 的正弦波测试音。将扬声器或耳机连接到 MAX98357A 的输出端即可听到声音。

串口日志会显示：

```
I (xxx) AUDIO_DRV: I2S driver initialized successfully
I (xxx) AUDIO_DRV:   Sample Rate: 44100 Hz
I (xxx) AUDIO_DRV:   Bit Depth: 16 bits
I (xxx) AUDIO_DRV:   BCLK: GPIO4, LRCLK: GPIO5, DIN: GPIO6
I (xxx) AUDIO_DRV:   SD_MODE: GPIO7 (Amplifier enabled)
I (xxx) AUDIO_DRV: I2S channel enabled - clocks should be running
I (xxx) MAIN: Audio streaming... (loop 100, last write: 1024 bytes)
```
