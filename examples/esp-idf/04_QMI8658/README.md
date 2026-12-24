# 04_QMI8658

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Read motion and temperature from the QMI8658. The [I2C configuration](components/board_overlays/esp32_s3_touch_lcd_1_69/imu.yaml) retains SensorLib’s 400 kHz transfer rate.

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

The serial monitor prints the device ID, acceleration, angular velocity, timestamps and temperature.

## Troubleshooting

The example uses its local SensorLib component and stops initialization if the sensor cannot be detected.
