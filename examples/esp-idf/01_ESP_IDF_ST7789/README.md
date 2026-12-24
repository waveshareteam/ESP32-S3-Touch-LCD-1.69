# 01_ESP_IDF_ST7789

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Draw graphics, fonts and images on the ST7789V2. The [SPI settings](components/board_overlays/esp32_s3_touch_lcd_1_69/graphics.yaml) retain the V2.1 example’s 20 MHz clock and mode 3.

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

The LCD cycles through colors, graphics, fonts and SPIFFS images. Serial logs report filesystem and test timing information.

## Troubleshooting

Flash the complete project so the `storage` partition includes the assets from [`font/`](font/). The example formats that partition if mounting fails.
