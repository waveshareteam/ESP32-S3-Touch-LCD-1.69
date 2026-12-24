#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2c_master.h"
#include "esp_board_manager.h"
#include "esp_board_periph.h"
#include "gen_board_device_custom.h"
#include "esp_check.h"
#include "esp_log.h"

#define I2C_TIMEOUT_MS 1000

static const char *TAG = "PCF85063";
static i2c_master_dev_handle_t rtc;

static esp_err_t rtc_init(void)
{
    const dev_custom_rtc_pcf85063_config_t *cfg;
    ESP_RETURN_ON_ERROR(esp_board_manager_get_device_config("rtc_pcf85063", (void **)&cfg),
                        TAG, "Missing RTC configuration");
    i2c_master_bus_handle_t bus;
    ESP_RETURN_ON_ERROR(esp_board_periph_ref_handle(cfg->peripheral_name, (void **)&bus),
                        TAG, "Cannot open RTC bus");
    const i2c_device_config_t device = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = cfg->address,
        .scl_speed_hz = cfg->frequency,
    };
    esp_err_t ret = i2c_master_bus_add_device(bus, &device, &rtc);
    if (ret != ESP_OK) {
        esp_board_periph_unref_handle(cfg->peripheral_name);
    }
    return ret;
}

static esp_err_t rtc_read_reg(uint8_t reg, uint8_t *data, size_t len)
{
    return i2c_master_transmit_receive(rtc, &reg, 1, data, len, I2C_TIMEOUT_MS);
}

static esp_err_t rtc_write_reg(uint8_t reg, const uint8_t *data, size_t len)
{
    i2c_master_transmit_multi_buffer_info_t buffers[] = {
        {.write_buffer = &reg, .buffer_size = 1},
        {.write_buffer = data, .buffer_size = len},
    };
    return i2c_master_multi_buffer_transmit(rtc, buffers, 2, I2C_TIMEOUT_MS);
}

// BCD to decimal conversion
uint8_t bcd_to_dec(uint8_t val) {
    return (val >> 4) * 10 + (val & 0x0F);
}

// Decimal to BCD conversion
uint8_t dec_to_bcd(uint8_t val) {
    return ((val / 10) << 4) | (val % 10);
}

// Function to get current time from the RTC
esp_err_t rtc_get_time(void) {
    uint8_t data[7];
    esp_err_t ret = rtc_read_reg(0x04, data, 7); // PCF85063 time registers start from 0x04
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to read time registers");
        return ret;
    }

    uint8_t seconds = bcd_to_dec(data[0] & 0x7F); // Masking out the stop bit
    uint8_t minutes = bcd_to_dec(data[1]);
    uint8_t hours = bcd_to_dec(data[2]);
    uint8_t day = bcd_to_dec(data[3]);
    uint8_t month = bcd_to_dec(data[5] & 0x1F); // Masking out the century bit
    uint8_t year = bcd_to_dec(data[6]);

    ESP_LOGI(TAG, "Current Time: %02d:%02d:%02d %02d/%02d/%04d", hours, minutes, seconds, day, month, 2000 + year);
    return ESP_OK;
}

// Function to set time on the RTC
esp_err_t rtc_set_time(uint8_t hours, uint8_t minutes, uint8_t seconds, uint8_t day, uint8_t month, uint8_t year) {
    uint8_t data[7] = {
        dec_to_bcd(seconds),
        dec_to_bcd(minutes),
        dec_to_bcd(hours),
        dec_to_bcd(day),
        dec_to_bcd(0), // Weekday, you can set this if needed
        dec_to_bcd(month),
        dec_to_bcd(year)
    };
    return rtc_write_reg(0x04, data, 7);
}

void app_main(void) {
    // Initialize I2C
    esp_err_t err = rtc_init();
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "I2C initialization failed");
        return;
    }

    // Set RTC time (Example: 12:30:45, 27th September 2024)
    err = rtc_set_time(12, 30, 45, 27, 9, 24); // Set the time
    if (err == ESP_OK) {
        ESP_LOGI(TAG, "Time set successfully");
    } else {
        ESP_LOGE(TAG, "Failed to set time");
    }

    while (1) {
        // Get and log the current time
        err = rtc_get_time();
        if (err != ESP_OK) {
            ESP_LOGE(TAG, "Failed to get time");
        }

        // Delay for 1 second
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}
