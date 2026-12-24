# 01_ESP_IDF_ST7789

[English](README.md) | [简体中文](README_ZH.md)

## 功能

在 ST7789V2 上绘制图形、字体和图片。[SPI 配置](components/board_overlays/esp32_s3_touch_lcd_1_69/graphics.yaml)沿用 V2.1 示例的 20 MHz 时钟和模式 3。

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

LCD 循环显示纯色、图形、字体和 SPIFFS 图片，串口输出文件系统及测试耗时信息。

## 常见问题

请完整烧录工程，将 [`font/`](font/) 中的资源写入 `storage` 分区。挂载失败时，示例会格式化该分区。
