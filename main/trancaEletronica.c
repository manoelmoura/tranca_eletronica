//idf.py -p /dev/ttyACM0 build flash monitor
#include <stdio.h>
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "driver/i2c_master.h"
#include "lcd_i2c.h"

i2c_master_bus_handle_t bus_handle;
lcd_i2c_t lcd;
SemaphoreHandle_t lcd_mutex;


#define BUZZER_PIN GPIO_NUM_13
#define I2C_SDA GPIO_NUM_21
#define I2C_SCL GPIO_NUM_22
#define BUTTON_PIN GPIO_NUM_0
#define I2C_PORT 0
#define I2C_FREQ_HZ 100000

#define password "1111"

int IdxDigito = 0;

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

void button_task(void * params)
{
    while (1) {
        if (gpio_get_level(BUTTON_PIN) == 0) {
            if (IdxDigito <= 2) {
                IdxDigito++;
            }
            else {
                IdxDigito = 0;
            }
            vTaskDelay(200 / portTICK_PERIOD_MS);
            play(BUZZER_PIN, 50);
        }
        vTaskDelay(50 / portTICK_PERIOD_MS);
    }
}

void display_task(void *params)
{
    bool cursor_on = false;
    

    xSemaphoreTake(lcd_mutex, portMAX_DELAY);
    lcd_clear(&lcd);
    xSemaphoreGive(lcd_mutex);

    while (1) {
        xSemaphoreTake(lcd_mutex, portMAX_DELAY);

        lcd_set_cursor(&lcd, 0, 0);
        lcd_print(&lcd, " Digite a senha");
        

        lcd_set_cursor(&lcd, 0, 1);

        if (IdxDigito == 0) {
            if (cursor_on) {
                lcd_print(&lcd, "   _  _  _  _   ");
            } else {
                lcd_print(&lcd, "      _  _  _   ");
            }
        }
        else if (IdxDigito == 1) {
            if (cursor_on) {
                lcd_print(&lcd, "   *  _  _  _   ");
            } else {
                lcd_print(&lcd, "   *     _  _   ");
            }
        }
        else if (IdxDigito == 2) {
            if (cursor_on) {
                lcd_print(&lcd, "   *  *  _  _   ");
            } else {
                lcd_print(&lcd, "   *  *     _   ");
            }
        }
        else if (IdxDigito == 3) {
            if (cursor_on) {
                lcd_print(&lcd, "   *  *  *  _   ");
            } else {
                lcd_print(&lcd, "   *  *  *      ");
            }
        }
            

        xSemaphoreGive(lcd_mutex);

        cursor_on = !cursor_on;
        vTaskDelay(500 / portTICK_PERIOD_MS);
    }
}


void app_main(void)
{
    printf("Hello world!\n");
    gpio_reset_pin(BUZZER_PIN);
    gpio_set_direction(BUZZER_PIN, GPIO_MODE_OUTPUT);

    gpio_reset_pin(BUTTON_PIN);
    gpio_set_direction(BUTTON_PIN, GPIO_MODE_INPUT);
    gpio_set_pull_mode(BUTTON_PIN, GPIO_PULLUP_ONLY);
    printf("Inicializando LCD...\n");

    lcd_mutex = xSemaphoreCreateMutex();

    i2c_init();
    lcd_init(&lcd, bus_handle, 0x3F); // ou 0x3F

    xSemaphoreTake(lcd_mutex, portMAX_DELAY);
    lcd_clear(&lcd);
    xSemaphoreGive(lcd_mutex);


    //xTaskCreate(buzzer_task, "Buzzer Task", 2048, NULL, 1, NULL);
    xTaskCreate(display_task, "Display Task", 2048, NULL, 1, NULL);
    xTaskCreate(button_task, "Button Task", 2048, NULL, 1, NULL);
}

