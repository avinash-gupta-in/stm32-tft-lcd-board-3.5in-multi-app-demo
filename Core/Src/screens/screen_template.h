#ifndef SCREEN_TEMPLATE_H
#define SCREEN_TEMPLATE_H

#include "lvgl/lvgl.h"
#include <stdbool.h>

typedef struct {
    lv_obj_t *screen;    /* fullscreen LVGL screen          */
    lv_obj_t *content;   /* add your widgets inside this    */
} tb_screen_t;

typedef void (*tb_action_cb_t)(void);

/* Create a fullscreen screen with the standard title bar.
 * title   : centered title string
 * back_to : screen loaded by Back/✕. NULL = buttons stay
 *           visible but do nothing. */
tb_screen_t tb_screen_create(const char *title, lv_obj_t *back_to);

/* Update clock on ALL live title bars. hour = 0..23 */
void tb_clock_set(int hour, int minute);

/* Toggle/apply light palette (also used by the menu item) */
void tb_set_light_mode(bool light);
bool tb_is_light_mode(void);

/* Called when "Brightness" is tapped in the pop-up */
void tb_set_brightness_handler(tb_action_cb_t handler);

#endif
