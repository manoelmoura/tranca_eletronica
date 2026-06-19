#ifndef LCD_I2C_H
#define LCD_I2C_H

#include <stdint.h>
#include "driver/i2c_master.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    i2c_master_dev_handle_t dev;
} lcd_i2c_t;

void lcd_init(lcd_i2c_t *lcd, i2c_master_bus_handle_t bus, uint8_t addr);
void lcd_clear(lcd_i2c_t *lcd);
void lcd_set_cursor(lcd_i2c_t *lcd, uint8_t col, uint8_t row);
void lcd_print(lcd_i2c_t *lcd, const char *str);

#ifdef __cplusplus
}
#endif

#endif