/*
 * SPDX-FileCopyrightText: 2022-2024 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include "esp_err.h"
#include "esp_log.h"
#include "esp_check.h"
#include "esp_board_manager.h"
#include "esp_board_periph.h"
#include "dev_display_lcd.h"
#include "dev_gpio_ctrl.h"
#include "dev_lcd_touch.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lvgl_port.h"
#include "lvgl.h"
#include "lv_demos.h"

#define EXAMPLE_USE_TOUCH 1
#define EXAMPLE_LCD_DRAW_BUFF_LINES 100

static const char *TAG = "EXAMPLE";

/* The original panel starts mirrored. LVGL applies the board's final orientation
 * on registration. Defer inversion until the display and backlight are on. */
static int panel_startup(void *cfg, int size, void **handle)
{
    if (!cfg || size != sizeof(dev_display_lcd_config_t)) {
        return ESP_ERR_INVALID_ARG;
    }
    dev_display_lcd_config_t startup = *(const dev_display_lcd_config_t *)cfg;
    startup.mirror_x = true;
    startup.mirror_y = true;
    startup.invert_color = false;
    return dev_display_lcd_init(&startup, size, handle);
}

#if EXAMPLE_USE_TOUCH
static void example_lvgl_touch_cb(lv_indev_t *indev, lv_indev_data_t *data)
{
    esp_lcd_touch_handle_t tp = lv_indev_get_user_data(indev);
    esp_lcd_touch_point_data_t point;
    uint8_t count = 0;

    data->state = LV_INDEV_STATE_RELEASED;
    if (esp_lcd_touch_read_data(tp) == ESP_OK &&
        esp_lcd_touch_get_data(tp, &point, &count, 1) == ESP_OK && count > 0) {
        data->point.x = point.x;
        data->point.y = point.y;
        data->state = LV_INDEV_STATE_PRESSED;
        ESP_LOGD(TAG, "Touch position: %d,%d", point.x, point.y);
    }
}
#endif

static esp_err_t app_lvgl_init(const dev_display_lcd_config_t *cfg,
                               const dev_display_lcd_handles_t *lcd,
                               esp_lcd_touch_handle_t tp)
{
    /* Initialize LVGL */
    const lvgl_port_cfg_t lvgl_cfg = {
        .task_priority = 4,       /* LVGL task priority */
        .task_stack = 4096,       /* LVGL task stack size */
        .task_affinity = -1,      /* LVGL task pinned to core (-1 is no affinity) */
        .task_max_sleep_ms = 500, /* Maximum sleep in LVGL task */
        .timer_period_ms = 5      /* LVGL timer tick period in ms */
    };
    ESP_RETURN_ON_ERROR(lvgl_port_init(&lvgl_cfg), TAG, "LVGL port initialization failed");

    /* Add LCD screen */
    ESP_LOGD(TAG, "Add LCD screen");
    const lvgl_port_display_cfg_t disp_cfg = {
        .io_handle = lcd->io_handle,
        .panel_handle = lcd->panel_handle,
        .buffer_size = cfg->lcd_width * EXAMPLE_LCD_DRAW_BUFF_LINES,
        .color_format = LV_COLOR_FORMAT_RGB565,
        .double_buffer = true,
        .hres = cfg->lcd_width,
        .vres = cfg->lcd_height,
        .monochrome = false,
        .rotation = {
            .swap_xy = cfg->swap_xy,
            .mirror_x = cfg->mirror_x,
            .mirror_y = cfg->mirror_y,
        },
        .flags = {
            .buff_dma = true,
            .swap_bytes = cfg->frame_format == DEV_DISPLAY_LCD_FRAME_FORMAT_RGB565_BE,
        }};
    lv_display_t *disp = lvgl_port_add_disp(&disp_cfg);
    ESP_RETURN_ON_FALSE(disp, ESP_ERR_NO_MEM, TAG, "Cannot create LVGL display");

    ESP_RETURN_ON_FALSE(lvgl_port_lock(0), ESP_ERR_TIMEOUT, TAG, "Cannot lock LVGL");
#if EXAMPLE_USE_TOUCH
    /* Keep polling the controller at the LVGL refresh interval. */
    lv_indev_t *indev = lv_indev_create();
    if (!indev) {
        lvgl_port_unlock();
        return ESP_ERR_NO_MEM;
    }
    lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_display(indev, disp);
    lv_indev_set_user_data(indev, tp);
    lv_indev_set_read_cb(indev, example_lvgl_touch_cb);
#endif
    lv_demo_widgets();
    lvgl_port_unlock();
    return ESP_OK;
}

void app_main(void)
{
    const dev_display_lcd_config_t *cfg;
    const dev_gpio_ctrl_config_t *backlight;
    dev_display_lcd_handles_t *lcd;
    ESP_ERROR_CHECK(esp_board_manager_get_device_config("display_lcd", (void **)&cfg));
    ESP_ERROR_CHECK(esp_board_manager_get_device_config("lcd_backlight", (void **)&backlight));
    ESP_ERROR_CHECK(esp_board_device_set_ops(cfg->name, panel_startup, dev_display_lcd_deinit));

    /* Hold the backlight low while its display_lcd dependency starts. */
    ESP_ERROR_CHECK(esp_board_periph_init(backlight->gpio_name));
    ESP_ERROR_CHECK(esp_board_manager_init_device_by_name(backlight->name));
    ESP_ERROR_CHECK(esp_board_periph_unref_handle(backlight->gpio_name));
    ESP_ERROR_CHECK(esp_board_manager_get_device_handle(cfg->name, (void **)&lcd));
    ESP_ERROR_CHECK(esp_lcd_panel_invert_color(lcd->panel_handle, cfg->invert_color));

    esp_lcd_touch_handle_t tp = NULL;
#if EXAMPLE_USE_TOUCH
    esp_log_level_set("lcd_panel.io.i2c", ESP_LOG_NONE);
    esp_log_level_set("CST816S", ESP_LOG_NONE);
    const dev_lcd_touch_config_t *touch_cfg;
    dev_lcd_touch_handles_t *touch;
    ESP_ERROR_CHECK(esp_board_manager_get_device_config("lcd_touch", (void **)&touch_cfg));
    /* Bring up I2C before the board's CST816 reset and address probe. */
    ESP_ERROR_CHECK(esp_board_periph_init(touch_cfg->sub_cfg.i2c.i2c_name));
    ESP_ERROR_CHECK(esp_board_manager_init_device_by_name(touch_cfg->name));
    ESP_ERROR_CHECK(esp_board_periph_unref_handle(touch_cfg->sub_cfg.i2c.i2c_name));
    ESP_ERROR_CHECK(esp_board_manager_get_device_handle(touch_cfg->name, (void **)&touch));
    tp = touch->touch_handle;
#endif
    ESP_ERROR_CHECK(app_lvgl_init(cfg, lcd, tp));
}
