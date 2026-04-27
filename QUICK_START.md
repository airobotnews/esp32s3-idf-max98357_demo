# 快速开始指南

## 5分钟快速上手

### 1. 硬件连接（2分钟）

按照以下接线连接ESP32-S3和MAX98357A：

```
ESP32-S3          MAX98357A
────────          ─────────
GPIO 10    ──►    DIN
GPIO 11    ──►    BCLK
GPIO 12    ──►    LRCLK
GPIO 13    ──►    SD_MODE
3.3V       ──►    VDD
GND        ──►    GND
                 GAIN ──► GND (9dB增益)
                 SPK+/- ──► 扬声器
```

### 2. 软件构建（2分钟）

```bash
# 设置ESP-IDF环境
%IDF_PATH%\export.bat        # Windows
# 或
source $IDF_PATH/export.sh   # Linux/Mac

# 进入项目目录
cd mx2688

# 编译项目
idf.py build

# 烧录并监控（替换PORT为实际端口，如COM3）
idf.py -p PORT flash monitor
```

### 3. 验证结果（1分钟）

**预期串口输出：**
```
I (xxx) MAIN: ESP32-S3 MAX98357A Audio Driver Demo
I (xxx) AUDIO_DRV: I2S driver initialized successfully
I (xxx) MAIN: System running - listening for 440Hz tone
```

**预期音频输出：**
- 扬声器发出清晰的440Hz音调（标准A4音符）
- 类似电话拨号音中的"嘟——"声

### 常见问题速查

| 问题 | 快速解决 |
|------|---------|
| 无声 | 检查SD_MODE是否有3.3V电压 |
| 无声 | 确认扬声器连接正确 |
| 失真 | 降低振幅至0.3（修改代码） |
| 编译错误 | 确认ESP-IDF版本≥v5.0 |

### 下一步

- 阅读 [README.md](README.md) 了解详细信息
- 修改 `main.c` 中的频率参数尝试不同音调
- 查看代码注释理解实现原理

---

**享受您的音频实验！** 🎵
