/*
 * lv_drv_touch_xpt2046.c
 *
 *  Created on: 21-Sept-2026
 *      Author: gmail
 */
#include <lv_port_indev.h>
#include <stdbool.h>
#include <lvgl/lvgl.h>
#include "touch_xpt2046.h"

LV_IMAGE_DECLARE(cursor);

static void XPT2046CallBack(lv_indev_t * indev, lv_indev_data_t * data);

void lv_port_indev_init(void)
{
	lv_indev_t * indev = lv_indev_create();        /* Create input device */
	lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);   /* Set the device type */
	lv_indev_set_read_cb(indev, XPT2046CallBack);    /* Set the read callback */

	/* Mouse cursor image */
	lv_obj_t * cursor_obj = lv_image_create(lv_screen_active());
	lv_image_set_src(cursor_obj, &cursor);
	lv_indev_set_cursor(indev, cursor_obj);

}

static void XPT2046CallBack(lv_indev_t * indev, lv_indev_data_t * data)
{
	uint16_t x,y,r_touch;
	if(XPT2046IsTouched())
	{
		XPT2046Read(&x, &y, &r_touch);

		//check proper pressure
		if(r_touch<2000)
		{
			data->point.x = x;
			data->point.y = y;
			data->state = LV_INDEV_STATE_PRESSED;
		}
		else
		{
			data->state = LV_INDEV_STATE_RELEASED;
		}
	}
	else
	{
		data->state = LV_INDEV_STATE_RELEASED;
	}
}



