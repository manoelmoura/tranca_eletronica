idf_component_register(
    SRCS "trancaEletronica.c" "lcd_i2c.c"
    INCLUDE_DIRS "."
    REQUIRES esp_driver_gpio esp_driver_i2c esp_driver_ledc driver
)
