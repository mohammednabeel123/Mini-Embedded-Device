#include "tft.h"
#include <stdio.h>
#include "driver/spi_master.h"
#include "driver/gpio.h"
#include "freertos/task.h"
#include "esp_err.h"

#define PIN_NUM_MOSI 23
#define PIN_NUM_CLK  18
#define PIN_NUM_CS   5
#define PIN_NUM_DC   2
#define PIN_NUM_RST  4
#define PIN_NUM_BL   21
#define PIN_NUM_LED  17


#define COLOR_BG        0x0000  // black
#define COLOR_TEXT      0xFFFF  // white
#define COLOR_SUBTEXT   0x7BEF  // gray

// Landscape logical size
#define TFT_WIDTH   320
#define TFT_HEIGHT  240

// Display offsets
// Start with these values.
// If image is still shifted, we will tune them.
#define TFT_X_OFFSET  0
#define TFT_Y_OFFSET  0

static spi_device_handle_t spi;

// internal only
static void send_cmd(uint8_t cmd)
{
    spi_transaction_t t = {0};
    t.length = 8;
    t.tx_buffer = &cmd;

    gpio_set_level(PIN_NUM_DC, 0);
    ESP_ERROR_CHECK(spi_device_transmit(spi, &t));
}

static void send_data(uint8_t data)
{
    spi_transaction_t t = {0};
    t.length = 8;
    t.tx_buffer = &data;

    gpio_set_level(PIN_NUM_DC, 1);
    ESP_ERROR_CHECK(spi_device_transmit(spi, &t));
}

static void send_data16(uint16_t data)
{
    uint8_t d[2] = { (uint8_t)(data >> 8), (uint8_t)(data & 0xFF) };

    spi_transaction_t t = {0};
    t.length = 16;
    t.tx_buffer = d;

    gpio_set_level(PIN_NUM_DC, 1);
    ESP_ERROR_CHECK(spi_device_transmit(spi, &t));
}

static void spi_init(void)
{
    spi_bus_config_t buscfg = {
        .mosi_io_num = PIN_NUM_MOSI,
        .miso_io_num = -1,
        .sclk_io_num = PIN_NUM_CLK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = TFT_WIDTH * 2 + 8
    };

    spi_device_interface_config_t devcfg = {
        .clock_speed_hz = 20 * 1000 * 1000,
        .mode = 0,
        .spics_io_num = PIN_NUM_CS,
        .queue_size = 1,
    };

    ESP_ERROR_CHECK(spi_bus_initialize(SPI2_HOST, &buscfg, SPI_DMA_CH_AUTO));
    ESP_ERROR_CHECK(spi_bus_add_device(SPI2_HOST, &devcfg, &spi));
}

static void tft_reset(void)
{
    gpio_set_level(PIN_NUM_RST, 0);
    vTaskDelay(pdMS_TO_TICKS(100));
    gpio_set_level(PIN_NUM_RST, 1);
    vTaskDelay(pdMS_TO_TICKS(100));
}

void tft_init(void)
{
    spi_init();

    ESP_ERROR_CHECK(gpio_set_direction(PIN_NUM_DC, GPIO_MODE_OUTPUT));
    ESP_ERROR_CHECK(gpio_set_direction(PIN_NUM_RST, GPIO_MODE_OUTPUT));
    ESP_ERROR_CHECK(gpio_set_direction(PIN_NUM_BL, GPIO_MODE_OUTPUT));

    gpio_set_level(PIN_NUM_DC, 1);
    gpio_set_level(PIN_NUM_RST, 1);
    gpio_set_level(PIN_NUM_BL, 1);

    tft_reset();

    send_cmd(0x01); // software reset
    vTaskDelay(pdMS_TO_TICKS(150));

    send_cmd(0x11); // sleep out
    vTaskDelay(pdMS_TO_TICKS(150));

    send_cmd(0x36); // MADCTL
    send_data(0x28); // landscape candidate

    send_cmd(0x3A); // COLMOD
    send_data(0x55); // RGB565

    send_cmd(0x29); // display on
    vTaskDelay(pdMS_TO_TICKS(50));
}




void set_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
    x0 += TFT_X_OFFSET;
    x1 += TFT_X_OFFSET;
    y0 += TFT_Y_OFFSET;
    y1 += TFT_Y_OFFSET;

    send_cmd(0x2A); // column address set
    send_data((x0 >> 8) & 0xFF);
    send_data(x0 & 0xFF);
    send_data((x1 >> 8) & 0xFF);
    send_data(x1 & 0xFF);

    send_cmd(0x2B); // row address set
    send_data((y0 >> 8) & 0xFF);
    send_data(y0 & 0xFF);
    send_data((y1 >> 8) & 0xFF);
    send_data(y1 & 0xFF);

    send_cmd(0x2C); // memory write
}

void fill_screen(uint16_t color)
{
    set_window(0, 0, TFT_WIDTH - 1, TFT_HEIGHT - 1);

    for (int i = 0; i < (TFT_WIDTH * TFT_HEIGHT); i++)
    {
        send_data16(color);
    }
}

void fill_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color)
{
    if (x >= TFT_WIDTH || y >= TFT_HEIGHT) return;

    if ((x + w) > TFT_WIDTH) {
        w = TFT_WIDTH - x;
    }

    if ((y + h) > TFT_HEIGHT) {
        h = TFT_HEIGHT - y;
    }

    if (w == 0 || h == 0) return;

    set_window(x, y, x + w - 1, y + h - 1);

    uint8_t hi = color >> 8;
    uint8_t lo = color & 0xFF;

    uint32_t total_pixels = w * h;

    for (uint32_t i = 0; i < total_pixels; i++) {
        send_data(hi);
        send_data(lo);
    }
}

static const uint8_t font5x7[][5] = {
    // Space ' '
    {0x00,0x00,0x00,0x00,0x00}, // 32

    // ! " # $ % & ' ( ) * + , - . /
    {0x00,0x00,0x5F,0x00,0x00}, // !
    {0x00,0x07,0x00,0x07,0x00}, // "
    {0x14,0x7F,0x14,0x7F,0x14}, // #
    {0x24,0x2A,0x7F,0x2A,0x12}, // $
    {0x23,0x13,0x08,0x64,0x62}, // %
    {0x36,0x49,0x55,0x22,0x50}, // &
    {0x00,0x05,0x03,0x00,0x00}, // '
    {0x00,0x1C,0x22,0x41,0x00}, // (
    {0x00,0x41,0x22,0x1C,0x00}, // )
    {0x14,0x08,0x3E,0x08,0x14}, // *
    {0x08,0x08,0x3E,0x08,0x08}, // +
    {0x00,0x50,0x30,0x00,0x00}, // ,
    {0x08,0x08,0x08,0x08,0x08}, // -
    {0x00,0x60,0x60,0x00,0x00}, // .
    {0x20,0x10,0x08,0x04,0x02}, // /

    // 0-9
    {0x3E,0x51,0x49,0x45,0x3E}, // 0
    {0x00,0x42,0x7F,0x40,0x00}, // 1
    {0x42,0x61,0x51,0x49,0x46}, // 2
    {0x21,0x41,0x45,0x4B,0x31}, // 3
    {0x18,0x14,0x12,0x7F,0x10}, // 4
    {0x27,0x45,0x45,0x45,0x39}, // 5
    {0x3C,0x4A,0x49,0x49,0x30}, // 6
    {0x01,0x71,0x09,0x05,0x03}, // 7
    {0x36,0x49,0x49,0x49,0x36}, // 8
    {0x06,0x49,0x49,0x29,0x1E}, // 9

    // : ; < = > ?
    {0x00,0x36,0x36,0x00,0x00}, // :
    {0x00,0x56,0x36,0x00,0x00}, // ;
    {0x08,0x14,0x22,0x41,0x00}, // <
    {0x14,0x14,0x14,0x14,0x14}, // =
    {0x00,0x41,0x22,0x14,0x08}, // >
    {0x02,0x01,0x51,0x09,0x06}, // ?

    // @
    {0x32,0x49,0x79,0x41,0x3E}, // @

    // A-Z
    {0x7E,0x11,0x11,0x11,0x7E}, // A
    {0x7F,0x49,0x49,0x49,0x36}, // B
    {0x3E,0x41,0x41,0x41,0x22}, // C
    {0x7F,0x41,0x41,0x22,0x1C}, // D
    {0x7F,0x49,0x49,0x49,0x41}, // E
    {0x7F,0x09,0x09,0x09,0x01}, // F
    {0x3E,0x41,0x49,0x49,0x7A}, // G
    {0x7F,0x08,0x08,0x08,0x7F}, // H
    {0x00,0x41,0x7F,0x41,0x00}, // I
    {0x20,0x40,0x41,0x3F,0x01}, // J
    {0x7F,0x08,0x14,0x22,0x41}, // K
    {0x7F,0x40,0x40,0x40,0x40}, // L
    {0x7F,0x02,0x0C,0x02,0x7F}, // M
    {0x7F,0x04,0x08,0x10,0x7F}, // N
    {0x3E,0x41,0x41,0x41,0x3E}, // O
    {0x7F,0x09,0x09,0x09,0x06}, // P
    {0x3E,0x41,0x51,0x21,0x5E}, // Q
    {0x7F,0x09,0x19,0x29,0x46}, // R
    {0x46,0x49,0x49,0x49,0x31}, // S
    {0x01,0x01,0x7F,0x01,0x01}, // T
    {0x3F,0x40,0x40,0x40,0x3F}, // U
    {0x1F,0x20,0x40,0x20,0x1F}, // V
    {0x3F,0x40,0x38,0x40,0x3F}, // W
    {0x63,0x14,0x08,0x14,0x63}, // X
    {0x07,0x08,0x70,0x08,0x07}, // Y
    {0x61,0x51,0x49,0x45,0x43}, // Z
};

void draw_char(uint16_t x, uint16_t y, char c, uint16_t color, uint16_t bg)
{
    if (c < 32 || c > 90) {
        c = 32;
    }

    const uint8_t *glyph = font5x7[c - 32];

    for (int col = 0; col < 5; col++) {
        uint8_t line = glyph[col];
        for (int row = 0; row < 7; row++) {
            if (line & (1 << row)) {
                fill_rect(x + col, y + row, 1, 1, color);
            } else {
                fill_rect(x + col, y + row, 1, 1, bg);
            }
        }
    }

    // 1-pixel spacing column
    for (int row = 0; row < 7; row++) {
        fill_rect(x + 5, y + row, 1, 1, bg);
    }
}

void draw_text(uint16_t x, uint16_t y, const char *text, uint16_t color, uint16_t bg)
{
    while (*text) {
        draw_char(x, y, *text, color, bg);
        x += 6;
        text++;
    }
}
