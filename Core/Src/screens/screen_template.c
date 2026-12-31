#include "screen_template.h"

/* ---------------- appearance ---------------- */
#define TB_HEIGHT          54
#define TB_MENU_WIDTH      40
#define TB_BACK_WIDTH      76
#define TB_CLOSE_WIDTH     46
#define TB_POPUP_WIDTH     150
#define TB_ITEM_HEIGHT     54
#define TB_MAX_CLOCKS      16

#define COL_CLOSE_HEX      0xE81123   /* Windows red          */
#define COL_CLOSE_ACT_HEX  0xC42B1C   /* hover / pressed      */

/* ---------------- shared styles (square corners) ---------------- */
static lv_style_t style_screen;
static lv_style_t style_bar;
static lv_style_t style_content;
static lv_style_t style_btn;
static lv_style_t style_btn_pressed;
static lv_style_t style_fg;
static lv_style_t style_back_fg;
static lv_style_t style_close_fg;
static lv_style_t style_line;
static lv_style_t style_menu;
static lv_style_t style_item;
static lv_style_t style_item_pressed;
static lv_style_t style_close;
static lv_style_t style_close_active;

static bool styles_ready = false;
static bool light_mode   = false;

static tb_action_cb_t brightness_handler = NULL;

/* ---------------- clock registry ---------------- */
static lv_obj_t *clock_labels[TB_MAX_CLOCKS];
static uint8_t   clock_label_cnt = 0;

static int clock_hour = 12;
static int clock_min  = 0;

/* ---------------- pop-up state ---------------- */
static lv_obj_t *popup_blocker = NULL;
static lv_obj_t *popup_menu    = NULL;

/*==========================================================
 *  Palette
 *==========================================================*/
static void apply_palette(void)
{
    lv_color_t col_screen, col_bar, col_border, col_fg, col_back;
    lv_color_t col_line, col_menu, col_menu_border;
    lv_color_t col_item_pressed, col_btn_pressed;

    if(light_mode) {
        col_screen       = lv_color_hex(0xF3F3F3);
        col_bar          = lv_color_hex(0xFFFFFF);
        col_border       = lv_color_hex(0xDCDCDC);
        col_fg           = lv_color_hex(0x111111);
        col_back         = lv_color_hex(0x0078D4);
        col_line         = lv_color_hex(0x111111);
        col_menu         = lv_color_hex(0xFFFFFF);
        col_menu_border  = lv_color_hex(0xD0D0D0);
        col_item_pressed = lv_color_hex(0xE8E8E8);
        col_btn_pressed  = lv_color_black();
    } else {
        col_screen       = lv_color_hex(0x1A1A1A);
        col_bar          = lv_color_hex(0x202020);
        col_border       = lv_color_hex(0x303030);
        col_fg           = lv_color_white();
        col_back         = lv_color_hex(0x0A84FF);
        col_line         = lv_color_white();
        col_menu         = lv_color_hex(0x2B2B2B);
        col_menu_border  = lv_color_hex(0x404040);
        col_item_pressed = lv_color_hex(0x3A3A3A);
        col_btn_pressed  = lv_color_white();
    }

    if(!styles_ready) return;

    lv_style_set_bg_color(&style_screen,       col_screen);
    lv_style_set_bg_color(&style_bar,          col_bar);
    lv_style_set_border_color(&style_bar,      col_border);

    lv_style_set_text_color(&style_fg,         col_fg);
    lv_style_set_text_color(&style_back_fg,    col_back);
    lv_style_set_text_color(&style_close_fg,   lv_color_white());

    lv_style_set_bg_color(&style_line,         col_line);
    lv_style_set_bg_color(&style_btn_pressed,  col_btn_pressed);

    lv_style_set_bg_color(&style_menu,         col_menu);
    lv_style_set_border_color(&style_menu,     col_menu_border);
    lv_style_set_bg_color(&style_item_pressed, col_item_pressed);

    /* Close red is always red */
    lv_style_set_bg_color(&style_close,        lv_color_hex(COL_CLOSE_HEX));
    lv_style_set_bg_color(&style_close_active, lv_color_hex(COL_CLOSE_ACT_HEX));

    lv_obj_report_style_change(NULL);
}

static void styles_init(void)
{
    if(styles_ready) return;
    styles_ready = true;

    lv_style_init(&style_screen);
    lv_style_set_radius(&style_screen, 0);
    lv_style_set_bg_opa(&style_screen, LV_OPA_COVER);
    lv_style_set_pad_all(&style_screen, 0);

    lv_style_init(&style_bar);
    lv_style_set_radius(&style_bar, 0);
    lv_style_set_bg_opa(&style_bar, LV_OPA_COVER);
    lv_style_set_border_width(&style_bar, 1);
    lv_style_set_border_side(&style_bar, LV_BORDER_SIDE_BOTTOM);
    lv_style_set_pad_all(&style_bar, 0);

    lv_style_init(&style_content);
    lv_style_set_radius(&style_content, 0);
    lv_style_set_bg_opa(&style_content, LV_OPA_TRANSP);
    lv_style_set_pad_all(&style_content, 12);

    lv_style_init(&style_btn);
    lv_style_set_radius(&style_btn, 0);
    lv_style_set_bg_opa(&style_btn, LV_OPA_TRANSP);
    lv_style_set_pad_all(&style_btn, 0);

    lv_style_init(&style_btn_pressed);
    lv_style_set_radius(&style_btn_pressed, 0);
    lv_style_set_bg_opa(&style_btn_pressed, LV_OPA_20);

    lv_style_init(&style_fg);
    lv_style_init(&style_back_fg);
    lv_style_init(&style_close_fg);

    lv_style_init(&style_line);
    lv_style_set_radius(&style_line, 0);
    lv_style_set_bg_opa(&style_line, LV_OPA_COVER);

    lv_style_init(&style_menu);
    lv_style_set_radius(&style_menu, 0);
    lv_style_set_bg_opa(&style_menu, LV_OPA_COVER);
    lv_style_set_border_width(&style_menu, 1);
    lv_style_set_pad_all(&style_menu, 4);
    lv_style_set_pad_row(&style_menu, 2);

    lv_style_init(&style_item);
    lv_style_set_radius(&style_item, 0);
    lv_style_set_bg_opa(&style_item, LV_OPA_TRANSP);
    lv_style_set_pad_all(&style_item, 0);

    lv_style_init(&style_item_pressed);
    lv_style_set_radius(&style_item_pressed, 0);
    lv_style_set_bg_opa(&style_item_pressed, LV_OPA_COVER);

    lv_style_init(&style_close);
    lv_style_set_radius(&style_close, 0);
    lv_style_set_bg_opa(&style_close, LV_OPA_COVER);

    lv_style_init(&style_close_active);
    lv_style_set_radius(&style_close_active, 0);
    lv_style_set_bg_opa(&style_close_active, LV_OPA_COVER);

    apply_palette();
}

/*==========================================================
 *  Public theme / clock API
 *==========================================================*/
void tb_set_light_mode(bool light)
{
    light_mode = light;
    styles_init();
    apply_palette();
}

bool tb_is_light_mode(void)
{
    return light_mode;
}

void tb_set_brightness_handler(tb_action_cb_t handler)
{
    brightness_handler = handler;
}

static void clock_format(char *buf, size_t len)
{
    int h = clock_hour;
    const char *ampm = (h >= 12) ? "PM" : "AM";

    if(h == 0)      h = 12;   /* 00:xx -> 12 AM */
    else if(h > 12) h -= 12;  /* 13..23 -> 1..11 PM */

    lv_snprintf(buf, len, "%02d:%02d %s", h, clock_min, ampm);
}

static void clock_unregister_cb(lv_event_t *e)
{
    lv_obj_t *lbl = lv_event_get_target_obj(e);

    for(uint8_t i = 0; i < clock_label_cnt; i++) {
        if(clock_labels[i] == lbl) {
            clock_labels[i] = clock_labels[--clock_label_cnt];
            break;
        }
    }
}

void tb_clock_set(int hour, int minute)
{
    clock_hour = hour;
    clock_min  = minute;

    char buf[16];
    clock_format(buf, sizeof(buf));

    for(uint8_t i = 0; i < clock_label_cnt; i++)
        lv_label_set_text(clock_labels[i], buf);
}

/*==========================================================
 *  Navigation: Back and ✕ both go to back_to
 *==========================================================*/
static void navigate_back_cb(lv_event_t *e)
{
    lv_obj_t *back_to = lv_event_get_user_data(e);

    if(back_to == NULL) {
        LV_LOG_USER("Back/Close pressed (no back_to target)");
        return;
    }

    lv_obj_t *cur = lv_screen_active();
    if(cur == back_to) return;

    lv_screen_load(back_to);
    lv_obj_delete_async(cur);   /* safe inside an event callback */
}

/*==========================================================
 *  Pop-up menu
 *==========================================================*/
static void popup_close(void)
{
    if(popup_blocker) {
        lv_obj_t *b = popup_blocker;
        popup_blocker = NULL;
        lv_obj_delete_async(b);
    }

    if(popup_menu) {
        lv_obj_t *m = popup_menu;
        popup_menu = NULL;
        lv_obj_delete_async(m);
    }
}

static void popup_close_cb(lv_event_t *e)
{
    LV_UNUSED(e);
    popup_close();
}

static void popup_deleted_cb(lv_event_t *e)
{
    lv_obj_t *obj = lv_event_get_target_obj(e);

    if(obj == popup_blocker) popup_blocker = NULL;
    if(obj == popup_menu)    popup_menu    = NULL;
}

static void light_mode_item_cb(lv_event_t *e)
{
    LV_UNUSED(e);
    popup_close();
    tb_set_light_mode(!light_mode);
}

static void brightness_item_cb(lv_event_t *e)
{
    LV_UNUSED(e);
    popup_close();

    if(brightness_handler) brightness_handler();
    else LV_LOG_USER("Brightness selected (set handler with tb_set_brightness_handler)");
}

static void menu_item_create(lv_obj_t *menu, const char *text, lv_event_cb_t cb)
{
    lv_obj_t *item = lv_button_create(menu);
    lv_obj_remove_style_all(item);
    lv_obj_add_style(item, &style_item, 0);
    lv_obj_add_style(item, &style_item_pressed, LV_STATE_PRESSED);

    lv_obj_set_width(item, lv_pct(100));
    lv_obj_set_height(item, TB_ITEM_HEIGHT);
    lv_obj_set_flex_flow(item, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(item, LV_FLEX_ALIGN_START,
                               LV_FLEX_ALIGN_CENTER,
                               LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_left(item, 12, 0);
    lv_obj_add_event_cb(item, cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t *lbl = lv_label_create(item);
    lv_label_set_text(lbl, text);
    lv_obj_add_style(lbl, &style_fg, 0);
}

static void popup_open(lv_obj_t *menu_btn)
{
    /* Tapping ☰ while open just closes it */
    if(popup_blocker || popup_menu) {
        popup_close();
        return;
    }

    lv_obj_t *scr = lv_obj_get_screen(menu_btn);

    /* Absolute on-screen position of the hamburger button */
    lv_area_t btn_area;
    lv_obj_get_coords(menu_btn, &btn_area);

    /* 1. Full-screen transparent blocker: catches taps outside the menu */
    popup_blocker = lv_obj_create(scr);
    lv_obj_remove_style_all(popup_blocker);
    lv_obj_add_flag(popup_blocker, LV_OBJ_FLAG_IGNORE_LAYOUT);   /* KEY FIX */
    lv_obj_set_pos(popup_blocker, 0, 0);
    lv_obj_set_size(popup_blocker, lv_pct(100), lv_pct(100));
    lv_obj_set_style_bg_opa(popup_blocker, LV_OPA_TRANSP, 0);
    lv_obj_add_flag(popup_blocker, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(popup_blocker, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(popup_blocker, popup_close_cb,   LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(popup_blocker, popup_deleted_cb, LV_EVENT_DELETE,  NULL);

    /* 2. The square menu itself, placed right under the title bar */
    popup_menu = lv_obj_create(scr);
    lv_obj_remove_style_all(popup_menu);
    lv_obj_add_style(popup_menu, &style_menu, 0);
    lv_obj_add_flag(popup_menu, LV_OBJ_FLAG_IGNORE_LAYOUT);      /* KEY FIX */
    lv_obj_set_size(popup_menu, TB_POPUP_WIDTH, LV_SIZE_CONTENT);
    lv_obj_set_pos(popup_menu, btn_area.x1, TB_HEIGHT + 2);
    lv_obj_set_flex_flow(popup_menu, LV_FLEX_FLOW_COLUMN);
    lv_obj_add_flag(popup_menu, LV_OBJ_FLAG_CLICKABLE);          /* taps on menu don't close it */
    lv_obj_clear_flag(popup_menu, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(popup_menu, popup_deleted_cb, LV_EVENT_DELETE, NULL);

    /* Make sure both sit above the title bar and content */
    lv_obj_move_foreground(popup_blocker);
    lv_obj_move_foreground(popup_menu);

    char mode_label[12];
    if(tb_is_light_mode())
	{
		strcpy(mode_label, "Dark Mode");
	}
    else
    {
    	strcpy(mode_label, "Light Mode");
    }

    menu_item_create(popup_menu, mode_label, light_mode_item_cb);
    menu_item_create(popup_menu, "Brightness", brightness_item_cb);
}

static void menu_btn_cb(lv_event_t *e)
{
    lv_obj_t *btn = lv_event_get_user_data(e);
    popup_open(btn);
}

/*==========================================================
 *  Hamburger button = 3 real lines, no font symbol needed
 *==========================================================*/
static lv_obj_t *hamburger_create(lv_obj_t *bar)
{
    lv_obj_t *btn = lv_button_create(bar);
    lv_obj_remove_style_all(btn);
    lv_obj_add_style(btn, &style_btn,         0);
    lv_obj_add_style(btn, &style_btn_pressed, LV_STATE_PRESSED);

    lv_obj_set_size(btn, TB_MENU_WIDTH, TB_HEIGHT);
    lv_obj_set_flex_flow(btn, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(btn, LV_FLEX_ALIGN_CENTER,
                               LV_FLEX_ALIGN_CENTER,
                               LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_row(btn, 4, 0);

    for(int i = 0; i < 3; i++) {
        lv_obj_t *line = lv_obj_create(btn);
        lv_obj_remove_style_all(line);
        lv_obj_add_style(line, &style_line, 0);
        lv_obj_set_size(line, 16, 2);
        lv_obj_clear_flag(line, LV_OBJ_FLAG_CLICKABLE); /* let button get the tap */
        lv_obj_clear_flag(line, LV_OBJ_FLAG_SCROLLABLE);
    }

    lv_obj_add_event_cb(btn, menu_btn_cb, LV_EVENT_CLICKED, btn);
    return btn;
}

/*==========================================================
 *  Title bar
 *==========================================================*/
static lv_obj_t *titlebar_create(lv_obj_t *parent, const char *title, lv_obj_t *back_to)
{
    lv_obj_t *bar = lv_obj_create(parent);
    lv_obj_remove_style_all(bar);
    lv_obj_add_style(bar, &style_bar, 0);
    lv_obj_set_size(bar, lv_pct(100), TB_HEIGHT);
    lv_obj_set_flex_flow(bar, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(bar, LV_FLEX_ALIGN_START,
                               LV_FLEX_ALIGN_CENTER,
                               LV_FLEX_ALIGN_CENTER);
    lv_obj_clear_flag(bar, LV_OBJ_FLAG_SCROLLABLE);

    /* 1. Extreme-left hamburger — always present */
    hamburger_create(bar);

    /* 2. iOS-style back — always present, same layout on every screen */
    lv_obj_t *back = lv_button_create(bar);
    lv_obj_remove_style_all(back);
    lv_obj_add_style(back, &style_btn,         0);
    lv_obj_add_style(back, &style_btn_pressed, LV_STATE_PRESSED);
    lv_obj_set_size(back, LV_SIZE_CONTENT, lv_pct(100));
    lv_obj_set_style_pad_hor(back, 8, 0);
    lv_obj_set_flex_flow(back, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(back, LV_FLEX_ALIGN_START,
                               LV_FLEX_ALIGN_CENTER,
                               LV_FLEX_ALIGN_CENTER);
    lv_obj_add_event_cb(back, navigate_back_cb, LV_EVENT_CLICKED, back_to);

    lv_obj_t *back_lbl = lv_label_create(back);
    lv_label_set_text(back_lbl, LV_SYMBOL_LEFT " Back");
    lv_obj_add_style(back_lbl, &style_back_fg, 0);

    /* 3. Centered title */
    lv_obj_t *title_lbl = lv_label_create(bar);
    lv_label_set_text(title_lbl, title ? title : "");
    lv_obj_set_flex_grow(title_lbl, 1);
    lv_obj_set_style_text_align(title_lbl, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_add_style(title_lbl, &style_fg, 0);

    /* 4. Clock just left of close */
    lv_obj_t *clock_lbl = lv_label_create(bar);
    lv_obj_set_style_pad_right(clock_lbl, 12, 0);
    lv_obj_add_style(clock_lbl, &style_fg, 0);

    char buf[16];
    clock_format(buf, sizeof(buf));
    lv_label_set_text(clock_lbl, buf);

    lv_obj_add_event_cb(clock_lbl, clock_unregister_cb, LV_EVENT_DELETE, NULL);
    if(clock_label_cnt < TB_MAX_CLOCKS)
        clock_labels[clock_label_cnt++] = clock_lbl;

    /* 5. Red close button — always present */
    lv_obj_t *close = lv_button_create(bar);
    lv_obj_remove_style_all(close);
    lv_obj_add_style(close, &style_close,         0);
    lv_obj_add_style(close, &style_close_active, LV_STATE_HOVERED);
    lv_obj_add_style(close, &style_close_active, LV_STATE_PRESSED);
    lv_obj_set_size(close, TB_CLOSE_WIDTH, lv_pct(100));
    lv_obj_add_event_cb(close, navigate_back_cb, LV_EVENT_CLICKED, back_to);

    lv_obj_t *x_lbl = lv_label_create(close);
    lv_label_set_text(x_lbl, LV_SYMBOL_CLOSE);
    lv_obj_add_style(x_lbl, &style_close_fg, 0);
    lv_obj_center(x_lbl);

    return bar;
}

/*==========================================================
 *  Public screen factory
 *==========================================================*/
tb_screen_t tb_screen_create(const char *title, lv_obj_t *back_to)
{
    styles_init();

    tb_screen_t s;

    /* NULL parent = fullscreen LVGL screen, not a small window */
    s.screen = lv_obj_create(NULL);
    lv_obj_remove_style_all(s.screen);
    lv_obj_add_style(s.screen, &style_screen, 0);

    lv_display_t *disp = lv_obj_get_display(s.screen);
    if(disp == NULL) disp = lv_display_get_default();

    lv_obj_set_size(s.screen,
                    lv_display_get_horizontal_resolution(disp),
                    lv_display_get_vertical_resolution(disp));

    lv_obj_set_flex_flow(s.screen, LV_FLEX_FLOW_COLUMN);
    lv_obj_clear_flag(s.screen, LV_OBJ_FLAG_SCROLLABLE);

    titlebar_create(s.screen, title, back_to);

    s.content = lv_obj_create(s.screen);
    lv_obj_remove_style_all(s.content);
    lv_obj_add_style(s.content, &style_content, 0);
    lv_obj_set_width(s.content, lv_pct(100));
    lv_obj_set_flex_grow(s.content, 1);

    return s;
}
