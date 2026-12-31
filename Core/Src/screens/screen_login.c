/*
 * screen_login.c
 *
 *  Created on: 21-Dec-2026
 *      Author: gmail
 */
#include <lvgl/lvgl.h>
#include "screen_backlight.h"

static lv_obj_t * ta_user;
static lv_obj_t * ta_pass;

static void box_event_cb(lv_event_t *e) {
   lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * ta = lv_event_get_target_obj(e);
    lv_obj_t * kb = lv_event_get_user_data(e);

    if(code == LV_EVENT_FOCUSED || code == LV_EVENT_CLICKED) {
        lv_keyboard_set_textarea(kb, ta);
        lv_obj_set_hidden(kb, false);
        lv_obj_move_foreground(kb);
    }
    else if(code == LV_EVENT_DEFOCUSED || code == LV_EVENT_READY || code == LV_EVENT_CANCEL) {
        lv_keyboard_set_textarea(kb, NULL);
        lv_obj_set_hidden(kb, false);
    }
}

/* Callback for the Login button */
static void login_btn_event_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED) {
        const char * username = lv_textarea_get_text(ta_user);
        const char * password = lv_textarea_get_text(ta_pass);

        /* Handle authentication logic here */
        LV_LOG_USER("Login clicked -> User: %s, Pass: %s", username, password);

        create_backlight_screen();
    }
}

void create_login_screen(void)
{
     /* 1. Create a new screen */
    lv_obj_t * scr = lv_obj_create(NULL);

     /* 1. Create the keyboard and hide it initially */
    lv_obj_t * kb = lv_keyboard_create(scr);
    lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);

    /* Main vertical container centered on screen */
    lv_obj_t * main_cont = lv_obj_create(scr);
    lv_obj_set_size(main_cont, LV_PCT(90), LV_SIZE_CONTENT);
    lv_obj_center(main_cont);
    lv_obj_set_flex_flow(main_cont, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(main_cont, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_row(main_cont, 15, 0);

    /* 1. Heading */
    lv_obj_t * heading = lv_label_create(main_cont);
    lv_label_set_text(heading, "Login");
    /* Optional: Set a larger font if enabled in lv_conf.h */
    // lv_obj_set_style_text_font(heading, &lv_font_montserrat_20, 0);

    /* 2. Username Row (Label on Left + Textarea on Right) */
    lv_obj_t * user_row = lv_obj_create(main_cont);
    lv_obj_remove_style_all(user_row); /* Transparent, borderless wrapper */
    lv_obj_set_size(user_row, LV_PCT(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(user_row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(user_row, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t * lbl_user = lv_label_create(user_row);
    lv_label_set_text(lbl_user, "Username:");
    lv_obj_set_width(lbl_user, 120); /* Fixed width so text fields align vertically */

    ta_user = lv_textarea_create(user_row);
    lv_textarea_set_one_line(ta_user, true);
    lv_textarea_set_placeholder_text(ta_user, "Enter username");
    lv_obj_set_flex_grow(ta_user, 1); /* Take remaining horizontal space */

    /* 3. Attach the callback to the text area, passing 'kb' as user_data */
    lv_obj_add_event_cb(ta_user, box_event_cb, LV_EVENT_ALL, kb);

    /* 3. Password Row (Label on Left + Textarea on Right) */
    lv_obj_t * pass_row = lv_obj_create(main_cont);
    lv_obj_remove_style_all(pass_row);
    lv_obj_set_size(pass_row, LV_PCT(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(pass_row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(pass_row, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t * lbl_pass = lv_label_create(pass_row);
    lv_label_set_text(lbl_pass, "Password:");
    lv_obj_set_width(lbl_pass, 120); /* Matches username label width */

    ta_pass = lv_textarea_create(pass_row);
    lv_textarea_set_one_line(ta_pass, true);
    lv_textarea_set_password_mode(ta_pass, true); /* Masks characters as bullets */
    lv_textarea_set_placeholder_text(ta_pass, "Enter password");
    lv_obj_set_flex_grow(ta_pass, 1);
     /* 3. Attach the callback to the text area, passing 'kb' as user_data */
    lv_obj_add_event_cb(ta_pass, box_event_cb, LV_EVENT_ALL, kb);

    /* 4. Login Button */
    lv_obj_t * btn_login = lv_button_create(main_cont);
    lv_obj_set_width(btn_login, 120);
    lv_obj_add_event_cb(btn_login, login_btn_event_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t * btn_lbl = lv_label_create(btn_login);
    lv_label_set_text(btn_lbl, "Login");
    lv_obj_center(btn_lbl);

     /* 5. Load the screen */
    lv_obj_t * old_scr = lv_screen_active();
    lv_screen_load(scr);
    lv_obj_delete(old_scr);
}

