//idf.py -p /dev/ttyACM0 build flash monitor
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "driver/i2c_master.h"
#include "lcd_i2c.h"

i2c_master_bus_handle_t bus_handle;
lcd_i2c_t lcd;


#define BUZZER_PIN GPIO_NUM_23
#define I2C_SDA GPIO_NUM_21
#define I2C_SCL GPIO_NUM_22
#define I2C_PORT 0
#define I2C_FREQ_HZ 100000

void i2c_init(void)
{
    i2c_master_bus_config_t cfg = {
        .i2c_port = 0,
        .sda_io_num = GPIO_NUM_21,
        .scl_io_num = GPIO_NUM_22,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };

    i2c_new_master_bus(&cfg, &bus_handle);
}

void play(gpio_num_t pin, int duration_ms)
{
    gpio_set_level(pin, 1);
    vTaskDelay(duration_ms / portTICK_PERIOD_MS);
    gpio_set_level(pin, 0);
}

void buzzer_task(void * params)
{
    while (1) {
        play(BUZZER_PIN, 50);
        vTaskDelay(10000 / portTICK_PERIOD_MS);
    }
}




void app_main(void)
{
    printf("Hello world!\n");
    gpio_reset_pin(BUZZER_PIN);
    gpio_set_direction(BUZZER_PIN, GPIO_MODE_OUTPUT);
    printf("Inicializando LCD...\n");

    i2c_init();
    lcd_init(&lcd, bus_handle, 0x3F); // ou 0x3F

    lcd_set_cursor(&lcd, 0, 0);
    lcd_print(&lcd, "Digite a senha:");

    lcd_set_cursor(&lcd, 0, 1);
    lcd_print(&lcd, "   * * * *   ");

    xTaskCreate(buzzer_task, "Buzzer Task", 2048, NULL, 1, NULL);
    
}

