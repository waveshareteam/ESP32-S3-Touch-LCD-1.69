#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2c_master.h"
#include "esp_board_manager.h"
#include "esp_board_periph.h"
#include "gen_board_device_custom.h"
#include "esp_log.h"
#include "SensorLib.h"
#include "SensorQMI8658.hpp"

static const char *TAG = "QMI8658";
static i2c_master_dev_handle_t imu;
static SensorQMI8658 qmi;
static IMUdata acc;
static IMUdata gyr;

// SensorLib's callbacks let us keep its original one-second transfer timeout
// while using the device clock and bus selected by Board Manager.
static int read_register(uint8_t, uint8_t reg, uint8_t *data, uint8_t len)
{
    esp_err_t ret = i2c_master_transmit_receive(imu, &reg, 1, data, len, SENSORLIB_I2C_MASTER_TIMEOUT_MS);
    return ret == ESP_OK ? DEV_WIRE_NONE : DEV_WIRE_ERR;
}

static int write_register(uint8_t, uint8_t reg, uint8_t *data, uint8_t len)
{
    i2c_master_transmit_multi_buffer_info_t buffers[] = {
        {.write_buffer = &reg, .buffer_size = 1},
        {.write_buffer = data, .buffer_size = len},
    };
    esp_err_t ret = i2c_master_multi_buffer_transmit(imu, buffers, 2, SENSORLIB_I2C_MASTER_TIMEOUT_MS);
    return ret == ESP_OK ? DEV_WIRE_NONE : DEV_WIRE_ERR;
}

void read_sensor_data(void* arg);

static bool setup_sensor()
{
    void *config = nullptr;
    ESP_ERROR_CHECK(esp_board_manager_get_device_config("imu_qmi8658", &config));
    const auto *cfg = static_cast<const dev_custom_imu_qmi8658_config_t *>(config);
    void *bus = nullptr;
    ESP_ERROR_CHECK(esp_board_periph_ref_handle(cfg->peripheral_name, &bus));
    i2c_device_config_t device = {};
    device.dev_addr_length = I2C_ADDR_BIT_LEN_7;
    device.device_address = cfg->address;
    device.scl_speed_hz = cfg->frequency;
    ESP_ERROR_CHECK(i2c_master_bus_add_device(static_cast<i2c_master_bus_handle_t>(bus), &device, &imu));

    if (!qmi.begin(cfg->address, read_register, write_register)) {
        ESP_LOGE(TAG, "Failed to find QMI8658 - check your wiring!");
        i2c_master_bus_rm_device(imu);
        esp_board_periph_unref_handle(cfg->peripheral_name);
        return false;
    }

    // Get chip ID
    ESP_LOGI(TAG, "Device ID: %x", qmi.getChipID());

    // Configure accelerometer
    qmi.configAccelerometer(
        SensorQMI8658::ACC_RANGE_4G,
        SensorQMI8658::ACC_ODR_1000Hz,
        SensorQMI8658::LPF_MODE_0,
        true
    );

    // Configure gyroscope
    qmi.configGyroscope(
        SensorQMI8658::GYR_RANGE_64DPS,
        SensorQMI8658::GYR_ODR_896_8Hz,
        SensorQMI8658::LPF_MODE_3,
        true
    );

    // Enable gyroscope and accelerometer
    qmi.enableGyroscope();
    qmi.enableAccelerometer();

    ESP_LOGI(TAG, "Ready to read data...");
    return true;
}


extern "C" void app_main() {
    if (!setup_sensor()) {
        return;
    }
    xTaskCreate(read_sensor_data, "sensor_read_task", 4096, NULL, 10, NULL);
}

void read_sensor_data(void* arg) {
    while (1) {
        if (qmi.getDataReady()) {
            if (qmi.getAccelerometer(acc.x, acc.y, acc.z)) {
                ESP_LOGI(TAG, "ACCEL: %f, %f, %f", acc.x, acc.y, acc.z);
            } else {
                ESP_LOGE(TAG, "Failed to read accelerometer data");
            }

            if (qmi.getGyroscope(gyr.x, gyr.y, gyr.z)) {
                ESP_LOGI(TAG, "GYRO: %f, %f, %f", gyr.x, gyr.y, gyr.z);
            } else {
                ESP_LOGE(TAG, "Failed to read gyroscope data");
            }

            ESP_LOGI(TAG, "Timestamp: %u, Temperature: %.2f *C", (unsigned int)qmi.getTimestamp(), qmi.getTemperature_C()); // Casting to unsigned int
        } else {
            ESP_LOGW(TAG, "Data not ready yet");
        }
        vTaskDelay(100 / portTICK_PERIOD_MS);
    }
}
