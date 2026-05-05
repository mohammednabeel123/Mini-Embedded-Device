#pragma once
#include <stdint.h>

void tft_init(void);
void fill_screen(uint16_t color);
void set_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
void fill_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);


// drawing characters and text
void draw_char(uint16_t x, uint16_t y, char c, uint16_t color, uint16_t bg);
void draw_text(uint16_t x, uint16_t y, const char *text, uint16_t color, uint16_t bg);