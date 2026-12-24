# 02_ESP_IDF_ST7789_LVGL

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Run the LVGL 9 widgets demo on the 240 × 280 ST7789V2 display and use the capacitive touchscreen to switch tabs and interact with the controls.

## Hardware Required

ESP32-S3-Touch-LCD-1.69 development board and a USB data cable.

## How to Run

Activate [ESP-IDF v6.1.1](../../../README.md) and run these commands in the example directory. Board Manager downloads the board package and generates the configuration before the build.

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_lcd_1_69
idf.py set-target esp32s3 build flash monitor
```

## Expected Result

The LVGL widgets demo appears on the LCD and responds to touch.

## Troubleshooting

If touch input fails, check the selected board. This demo uses the CST816 controller at 100 kHz with unmodified touch coordinates.
