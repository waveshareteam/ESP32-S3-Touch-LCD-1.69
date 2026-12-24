set(srcs "st7789.c" "fontx.c")

idf_component_register(SRCS "${srcs}"
                       REQUIRES esp_driver_spi
                       PRIV_REQUIRES esp_driver_gpio
                       INCLUDE_DIRS ".")
