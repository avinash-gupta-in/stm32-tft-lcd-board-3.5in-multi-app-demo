/*
 * screen1.c
 *
 *  Created on: 20-Dec-2026
 *      Author: gmail
 */
#include <lvgl/lvgl.h>
#include <fadein_img.h>

LV_IMAGE_DECLARE(ext_logo);

void create_screen1(void)
{
    /* 1. Create a new screen */
    lv_obj_t * scr = lv_obj_create(NULL);

    lv_obj_set_style_bg_color(scr, lv_color_white(), LV_PART_MAIN); // or lv_color_hex(0x000000)
    lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, LV_PART_MAIN);

    /* 2. Configure Flex layout to stack vertically and center horizontally */
    lv_obj_set_flex_flow(scr, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(
        scr,
        LV_FLEX_ALIGN_CENTER, /* Main axis (vertical): center items on screen */
        LV_FLEX_ALIGN_CENTER, /* Cross axis (horizontal): center items horizontally */
        LV_FLEX_ALIGN_CENTER  /* Track alignment */
    );


    /* 3. Create the image on top (first child) */
    lv_obj_t * img = lv_image_create(scr);
    lv_image_set_src(img, &ext_logo); /* Can also be a file path like "S:/icon.bin" */

    /* 5. Load the screen */
    lv_obj_t * old_scr = lv_screen_active();
    lv_screen_load(scr);
    lv_obj_delete(old_scr);
}


