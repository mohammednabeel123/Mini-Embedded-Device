#include "input.h"
#include "driver/gpio.h"

#define GPIO_BUTTON GPIO_NUM_13



void buttons_init(void)
{
    gpio_config_t config = {
        .pin_bit_mask = (1ULL << GPIO_BUTTON),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    gpio_config(&config);
}

bool button_pressed(void)
{
    return gpio_get_level(GPIO_BUTTON) == 0;
}