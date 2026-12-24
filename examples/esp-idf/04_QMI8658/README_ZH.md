# 04_QMI8658

[English](README.md) | [简体中文](README_ZH.md)

## 功能

读取 QMI8658 的运动和温度数据。[I2C 配置](components/board_overlays/esp32_s3_touch_lcd_1_69/imu.yaml)沿用 SensorLib 的 400 kHz 传输速率。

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

串口监视器输出器件 ID、加速度、角速度、时间戳和温度。

## 常见问题

示例使用本地 SensorLib 组件，未检测到传感器时停止初始化。
