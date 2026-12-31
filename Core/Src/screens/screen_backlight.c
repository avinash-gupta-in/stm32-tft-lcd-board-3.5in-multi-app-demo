/*
 * screen_backlight.c
 *
 *  Created on: 23-Dec-2026
 *      Author: gmail
 */
#include <lvgl/lvgl.h>
#include "screen_template.h"

static lv_obj_t *home_screen;

static void my_brightness_cb(void)
{
    /* TODO: set your backlight PWM here */
    LV_LOG_USER("Adjust brightness here");
}

void app_init(void)
{
    tb_set_brightness_handler(my_brightness_cb);

    /* Home: same bar too; Back/✕ are visible but inert */
    tb_screen_t home = tb_screen_create(LV_SYMBOL_HOME " Home", NULL);
    home_screen = home.screen;

    lv_screen_load(home_screen);

    /* One call updates the clock on every live title bar */
    tb_clock_set(9, 41);   /* -> 09:41 AM */
}

void create_backlight_screen()
{
	app_init();
}

