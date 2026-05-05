#include <stdio.h>
#include <stdbool.h>
#include "driver/gpio.h"
#include "ui.h"
#include "tft.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "input.h"

typedef enum {
    SCREEN_SPLASH,
    SCREEN_HOME,
    SCREEN_GAMES,
    SCREEN_SETTINGS,
    SCREEN_ABOUT
} screen_t;

static screen_t current_screen = SCREEN_SPLASH;

void app_main(void)
{
    tft_init();
    ui_init();
    buttons_init();

    ui_draw_splash();
    vTaskDelay(pdMS_TO_TICKS(2000));

    current_screen = SCREEN_HOME;
    ui_draw_home();

    while (1) {
        if (current_screen == SCREEN_HOME) {
            if (button_pressed()) {
                ui_home_move_down();
                ui_draw_home();
                vTaskDelay(pdMS_TO_TICKS(200)); // simple debounce
            }
        }

        vTaskDelay(pdMS_TO_TICKS(20));
    }
}