# 02_ESP_IDF_ST7789_LVGL

[English](README.md) | [简体中文](README_ZH.md)

## 功能

在 240 × 280 的 ST7789V2 屏幕上运行 LVGL 9 控件演示，通过电容触摸屏切换选项卡和操作控件。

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

LCD 显示 LVGL 控件演示，并响应触摸操作。

## 常见问题

若触摸无响应，请检查选板是否正确。示例以 100 kHz 读取 CST816 触摸坐标，不交换或镜像坐标轴。
