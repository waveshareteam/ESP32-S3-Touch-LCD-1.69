# 03_PCF85063

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过 100 kHz I2C 总线设置和读取 PCF85063 实时时钟。

## 硬件需求

ESP32-S3-Touch-LCD-1.69 开发板和 USB 数据线。

## 怎么运行

启用 [ESP-IDF v6.1.1](../../../README_ZH.md) 环境，在本示例目录中执行以下命令。Board Manager 会在构建前下载板包并生成配置。

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_lcd_1_69
idf.py set-target esp32s3 build flash monitor
```

## 预期现象

设置 RTC 后，串口监视器每秒输出一条 Current Time 日期和时间信息。

## 常见问题

每次启动都会将 RTC 重置为 app_main() 中 rtc_set_time() 指定的固定日期和时间。
