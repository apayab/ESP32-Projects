#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"


#define LED_PIN GPIO_NUM_2

void app_main(void){
    gpio_reset_pin(LED_PIN);
    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);
    gpio_set_level(LED_PIN, 0);

    bool running = true;

    while(running){
        gpio_set_level(LED_PIN, 1);
        sleep(1);
        gpio_set_level(LED_PIN, 0);
        sleep(1);
    }
   
}