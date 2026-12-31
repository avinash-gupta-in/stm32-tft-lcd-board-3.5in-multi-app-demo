/*
 * fadein_img.c
 *
 *  Created on: 20-Dec-2026
 *      Author: gmail
 */
#include <lvgl/lvgl.h>

/* Animation callback to update image opacity */
static void image_opa_anim_cb(void * var, int32_t v)
{
    lv_obj_set_style_image_opa((lv_obj_t *)var, (lv_opa_t)v, LV_PART_MAIN);
}

void fade_in_image(lv_obj_t * img, uint32_t duration_ms, void (*anim_end_callback)(void))
{
    /* Set initial opacity to 0 so it doesn't flash before the animation starts */
    lv_obj_set_style_image_opa(img, LV_OPA_TRANSP, LV_PART_MAIN);

    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, img);
    lv_anim_set_values(&a, LV_OPA_TRANSP, LV_OPA_COVER); /* 0 to 255 */
    lv_anim_set_duration(&a, duration_ms);
    lv_anim_set_exec_cb(&a, image_opa_anim_cb);
    lv_anim_set_path_cb(&a, lv_anim_path_ease_in_out); /* Optional easing curve */

    if(anim_end_callback!=NULL)
    {
    	 /* Register the end callback */
    	lv_anim_set_completed_cb(&a, anim_end_callback);
    }

    lv_anim_start(&a);
}

