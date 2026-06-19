#include "lcd_i2c.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


#define LCD_BACKLIGHT 0x08
#define LCD_ENABLE    0x04
#define LCD_RS        0x01

static void i2c_write(lcd_i2c_t *lcd, uint8_t data)
{
    i2c_master_transmit(lcd->dev, &data, 1, 1000 / portTICK_PERIOD_MS);
}

static void lcd_pulse_enable(lcd_i2c_t *lcd, uint8_t data)
{
    i2c_write(lcd, data | LCD_ENABLE | LCD_BACKLIGHT);
    vTaskDelay(1 / portTICK_PERIOD_MS);
    i2c_write(lcd, (data & ~LCD_ENABLE) | LCD_BACKLIGHT);
    vTaskDelay(1 / portTICK_PERIOD_MS);
}

static void lcd_write4bits(lcd_i2c_t *lcd, uint8_t data)
{
    lcd_pulse_enable(lcd, data);
}

static void lcd_send(lcd_i2c_t *lcd, uint8_t value, uint8_t mode)
{
    uint8_t high = (value & 0xF0) | LCD_BACKLIGHT | mode;
    uint8_t low  = ((value << 4) & 0xF0) | LCD_BACKLIGHT | mode;

    lcd_write4bits(lcd, high);
    lcd_write4bits(lcd, low);
}

static void lcd_command(lcd_i2c_t *lcd, uint8_t cmd)
{
    lcd_send(lcd, cmd, 0);
}

static void lcd_data(lcd_i2c_t *lcd, uint8_t data)
{
    lcd_send(lcd, data, LCD_RS);
}

void lcd_init(lcd_i2c_t *lcd, i2c_master_bus_handle_t bus, uint8_t addr)
{
    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = addr,
        .scl_speed_hz = 100000,
    };

    i2c_master_bus_add_device(bus, &dev_cfg, &lcd->dev);

    vTaskDelay(50 / portTICK_PERIOD_MS);

    // Init sequence (modo 4-bit)
    lcd_write4bits(lcd, 0x30);
    vTaskDelay(5 / portTICK_PERIOD_MS);

    lcd_write4bits(lcd, 0x30);
    vTaskDelay(5 / portTICK_PERIOD_MS);

    lcd_write4bits(lcd, 0x30);
    vTaskDelay(1 / portTICK_PERIOD_MS);

    lcd_write4bits(lcd, 0x20); // 4-bit mode

    // Configuração padrão
    lcd_command(lcd, 0x28); // 2 linhas, 5x8
    lcd_command(lcd, 0x0C); // display ON
    lcd_command(lcd, 0x06); // entry mode
    lcd_command(lcd, 0x01); // clear

    vTaskDelay(5 / portTICK_PERIOD_MS);
}

void lcd_clear(lcd_i2c_t *lcd)
{
    lcd_command(lcd, 0x01);
    vTaskDelay(2 / portTICK_PERIOD_MS);
}

void lcd_set_cursor(lcd_i2c_t *lcd, uint8_t col, uint8_t row)
{
    static const uint8_t row_offsets[] = {0x00, 0x40};
    lcd_command(lcd, 0x80 | (col + row_offsets[row]));
}

void lcd_print(lcd_i2c_t *lcd, const char *str)
{
    while (*str) {
        lcd_data(lcd, (uint8_t)*str++);
    }
}