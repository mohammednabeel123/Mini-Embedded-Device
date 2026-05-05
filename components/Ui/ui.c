#include "ui.h"
#include "tft.h"
#include <stdbool.h>

#define COLOR_BG    0x0000
#define COLOR_TEXT  0xFFFF
#define COLOR_SUB   0x7BEF

static int home_selected = 0;

void ui_init(void)
{
    home_selected = 0;
}

void ui_draw_splash(void)
{
    fill_screen(COLOR_BG);

    draw_text(70, 100, "WELCOME TO BEELPLAY", COLOR_TEXT, COLOR_BG);
    draw_text(100, 120, "LOADING...", COLOR_SUB, COLOR_BG);
}

void ui_draw_home(void)
{
    fill_screen(COLOR_BG);

    draw_text(85, 30, "BEELPLAY", COLOR_TEXT, COLOR_BG);

    draw_text(50, 90,  (home_selected == 0) ? ">" : " ", COLOR_TEXT, COLOR_BG);
    draw_text(65, 90,  "GAMES", COLOR_TEXT, COLOR_BG);

    draw_text(50, 110, (home_selected == 1) ? ">" : " ", COLOR_TEXT, COLOR_BG);
    draw_text(65, 110, "SETTINGS", COLOR_TEXT, COLOR_BG);

    draw_text(50, 130, (home_selected == 2) ? ">" : " ", COLOR_TEXT, COLOR_BG);
    draw_text(65, 130, "ABOUT", COLOR_TEXT, COLOR_BG);

    draw_text(50, 150, (home_selected == 3) ? ">" : " ", COLOR_TEXT, COLOR_BG);
    draw_text(65, 150, "BOOKS", COLOR_TEXT, COLOR_BG);

    draw_text(50, 170, (home_selected == 4) ? ">" : " ", COLOR_TEXT, COLOR_BG);
    draw_text(65, 170, "AUDIO", COLOR_TEXT, COLOR_BG);
}

void ui_home_move_up(void)
{
    if (home_selected > 0)
        home_selected--;
}

void ui_home_move_down(void)
{
    home_selected++;

    if (home_selected > 4)
        home_selected = 0;
}

int ui_home_get_selected(void)
{
    return home_selected;
}