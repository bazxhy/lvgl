#include "watch_ui.h"
#include <time.h>
#include <math.h>

#ifndef PI
#define PI 3.14159265359f
#endif

#define WATCH_SIZE   280
#define CX           (WATCH_SIZE / 2)
#define CY           (WATCH_SIZE / 2)
#define TICK_RAD     120
#define NUM_RAD      88

static lv_obj_t *hour_hand;
static lv_obj_t *minute_hand;
static lv_obj_t *second_hand;
static lv_obj_t *second_tail;
static lv_obj_t *time_label;
static lv_obj_t *date_label;
static lv_obj_t *day_label;
static lv_obj_t *bezel;
static lv_obj_t *face;
static lv_obj_t *date_win;
static lv_obj_t *date_win_label;
static lv_obj_t *cap_outer;
static lv_obj_t *cap_inner;
static lv_obj_t *brand;
static lv_obj_t *sub_text;
static lv_obj_t *inner_ring;

static uint32_t base_tick;
static double   base_secs;
static int      current_theme;  /* 0=dark gold, 1=light cream */

/* ==================== THEME DATA ==================== */
typedef struct {
    lv_color_t screen_bg;
    lv_color_t bezel_bg;
    lv_color_t bezel_border;
    lv_color_t face_bg;
    lv_color_t face_ring;
    lv_color_t tick_hour;
    lv_color_t tick_min;
    lv_color_t numeral;
    lv_color_t hour_hand_col;
    lv_color_t minute_hand_col;
    lv_color_t second_hand_col;
    lv_color_t cap_outer_col;
    lv_color_t cap_inner_col;
    lv_color_t brand_col;
    lv_color_t sub_col;
    lv_color_t time_col;
    lv_color_t date_col;
    lv_color_t day_col;
    lv_color_t date_win_bg;
    lv_color_t date_win_text;
    lv_color_t glow_col;
} theme_t;

static const theme_t themes[2] = {
    /* 0: Midnight Gold */
    {
        .screen_bg      = {0x0d, 0x0d, 0x18},
        .bezel_bg       = {0x1c, 0x1c, 0x30},
        .bezel_border   = {0x5a, 0x4a, 0x30},
        .face_bg        = {0x14, 0x14, 0x2a},
        .face_ring      = {0x2a, 0x2a, 0x4a},
        .tick_hour      = {0xcc, 0xbb, 0x80},
        .tick_min       = {0x44, 0x44, 0x66},
        .numeral        = {0xdd, 0xd0, 0xa0},
        .hour_hand_col  = {0xcc, 0xcc, 0xdd},
        .minute_hand_col= {0xe0, 0xe0, 0xee},
        .second_hand_col= {0xcc, 0xbb, 0x80},
        .cap_outer_col  = {0xcc, 0xbb, 0x80},
        .cap_inner_col  = {0xff, 0xff, 0xff},
        .brand_col      = {0x66, 0x66, 0x88},
        .sub_col        = {0x44, 0x44, 0x66},
        .time_col       = {0xee, 0xee, 0xff},
        .date_col       = {0xaa, 0xaa, 0xbb},
        .day_col        = {0xcc, 0xbb, 0x80},
        .date_win_bg    = {0x22, 0x22, 0x3a},
        .date_win_text  = {0xcc, 0xbb, 0x80},
        .glow_col       = {0xcc, 0xbb, 0x80},
    },
    /* 1: Ivory Cream */
    {
        .screen_bg      = {0xe8, 0xe3, 0xda},
        .bezel_bg       = {0xdc, 0xd6, 0xcb},
        .bezel_border   = {0x8a, 0x7a, 0x55},
        .face_bg        = {0xf5, 0xf1, 0xe8},
        .face_ring      = {0xd0, 0xca, 0xbf},
        .tick_hour      = {0x33, 0x33, 0x33},
        .tick_min       = {0x99, 0x99, 0x99},
        .numeral        = {0x2a, 0x2a, 0x2a},
        .hour_hand_col  = {0x2a, 0x2a, 0x2a},
        .minute_hand_col= {0x3a, 0x3a, 0x3a},
        .second_hand_col= {0x8a, 0x6a, 0x3a},
        .cap_outer_col  = {0x8a, 0x6a, 0x3a},
        .cap_inner_col  = {0x22, 0x22, 0x22},
        .brand_col      = {0x99, 0x99, 0x99},
        .sub_col        = {0xaa, 0xaa, 0xaa},
        .time_col       = {0x2a, 0x2a, 0x2a},
        .date_col       = {0x55, 0x55, 0x55},
        .day_col        = {0x8a, 0x6a, 0x3a},
        .date_win_bg    = {0xdd, 0xd5, 0xca},
        .date_win_text  = {0x2a, 0x2a, 0x2a},
        .glow_col       = {0x8a, 0x6a, 0x3a},
    },
};

static void apply_theme(int idx)
{
    const theme_t *t = &themes[idx];

    lv_obj_set_style_bg_color(lv_disp_get_scr_act(NULL), t->screen_bg, LV_PART_MAIN);
    lv_obj_set_style_bg_color(bezel, t->bezel_bg, LV_PART_MAIN);
    lv_obj_set_style_border_color(bezel, t->bezel_border, LV_PART_MAIN);
    lv_obj_set_style_bg_color(face, t->face_bg, LV_PART_MAIN);
    lv_obj_set_style_border_color(inner_ring, t->face_ring, LV_PART_MAIN);
    lv_obj_set_style_text_color(time_label, t->time_col, LV_PART_MAIN);
    lv_obj_set_style_text_color(date_label, t->date_col, LV_PART_MAIN);
    lv_obj_set_style_text_color(day_label, t->day_col, LV_PART_MAIN);
    lv_obj_set_style_bg_color(hour_hand, t->hour_hand_col, LV_PART_MAIN);
    lv_obj_set_style_bg_color(minute_hand, t->minute_hand_col, LV_PART_MAIN);
    lv_obj_set_style_bg_color(second_hand, t->second_hand_col, LV_PART_MAIN);
    lv_obj_set_style_bg_color(second_tail, t->second_hand_col, LV_PART_MAIN);
    lv_obj_set_style_bg_color(cap_outer, t->cap_outer_col, LV_PART_MAIN);
    lv_obj_set_style_bg_color(cap_inner, t->cap_inner_col, LV_PART_MAIN);
    lv_obj_set_style_text_color(brand, t->brand_col, LV_PART_MAIN);
    lv_obj_set_style_text_color(sub_text, t->sub_col, LV_PART_MAIN);
    lv_obj_set_style_bg_color(date_win, t->date_win_bg, LV_PART_MAIN);
    lv_obj_set_style_text_color(date_win_label, t->date_win_text, LV_PART_MAIN);
    lv_obj_set_style_shadow_color(bezel, t->glow_col, LV_PART_MAIN);
    lv_obj_set_style_shadow_color(second_hand, t->second_hand_col, LV_PART_MAIN);

    /* update tick/hour-mark colors for all children of face */
    uint32_t child_cnt = lv_obj_get_child_cnt(face);
    for(uint32_t i = 0; i < child_cnt; i++) {
        lv_obj_t *child = lv_obj_get_child(face, (int32_t)i);
        if(child == inner_ring || child == hour_hand || child == minute_hand ||
           child == second_hand || child == second_tail || child == cap_outer ||
           child == cap_inner || child == brand || child == sub_text ||
           child == date_win) continue;
        lv_obj_t *gc = lv_obj_get_child(child, 0);
        if(gc && lv_obj_check_type(gc, &lv_label_class)) continue; /* skip numeral labels */
        /* set tick color */
        lv_color_t c = lv_obj_get_style_bg_color(child, LV_PART_MAIN);
        if(c.blue > 0x60) /* was minute tick (dark blue) */
            lv_obj_set_style_bg_color(child, t->tick_min, LV_PART_MAIN);
        else /* hour tick */
            lv_obj_set_style_bg_color(child, t->tick_hour, LV_PART_MAIN);
    }
    /* update numeral labels */
    for(uint32_t i = 0; i < child_cnt; i++) {
        lv_obj_t *child = lv_obj_get_child(face, (int32_t)i);
        lv_obj_t *gc = lv_obj_get_child(child, 0);
        if(gc && lv_obj_check_type(gc, &lv_label_class))
            lv_obj_set_style_text_color(gc, t->numeral, LV_PART_MAIN);
    }
}

static void watch_click_cb(lv_event_t *e)
{
    current_theme = (current_theme + 1) % 2;
    apply_theme(current_theme);
}

/* breathing glow on bezel */
static void glow_timer_cb(lv_timer_t *timer)
{
    static uint32_t phase = 0;
    phase++;
    float v = sinf(phase * 0.03f) * 0.5f + 0.5f;
    int opa = (int)(10 + v * 18);
    lv_obj_set_style_shadow_opa(bezel, (lv_opa_t)opa, LV_PART_MAIN);
}

/* ==================== WATCH TIMER ==================== */
static void watch_timer_cb(lv_timer_t *timer)
{
    uint32_t tick = lv_tick_get();
    double total_s = base_secs + (tick - base_tick) / 1000.0;

    float angle_s = (float)(total_s * 6.0);
    float angle_m = (float)(total_s * 0.1);
    float angle_h = (float)(total_s * (360.0 / 43200.0));

    int32_t rot_s = (int32_t)(angle_s * 10);
    int32_t rot_m = (int32_t)(angle_m * 10);
    int32_t rot_h = (int32_t)(angle_h * 10);

    lv_obj_set_style_transform_rotation(second_hand, rot_s, LV_PART_MAIN);
    lv_obj_set_style_transform_rotation(second_tail, rot_s, LV_PART_MAIN);
    lv_obj_set_style_transform_rotation(minute_hand, rot_m, LV_PART_MAIN);
    lv_obj_set_style_transform_rotation(hour_hand,   rot_h, LV_PART_MAIN);

    static int last_sec = -1;
    time_t now = time(NULL);
    struct tm *ti = localtime(&now);
    int s = ti->tm_sec;
    if(s != last_sec) {
        last_sec = s;
        int h = ti->tm_hour;
        int m = ti->tm_min;

        char buf[16];
        snprintf(buf, sizeof(buf), "%02d:%02d:%02d", h, m, s);
        lv_label_set_text(time_label, buf);

        char dbuf[32];
        snprintf(dbuf, sizeof(dbuf), "%d年%d月%d日",
                 ti->tm_year + 1900, ti->tm_mon + 1, ti->tm_mday);
        lv_label_set_text(date_label, dbuf);

        const char *wd[] = {"星期日","星期一","星期二","星期三","星期四","星期五","星期六"};
        lv_label_set_text(day_label, wd[ti->tm_wday]);

        char dwbuf[4];
        snprintf(dwbuf, sizeof(dwbuf), "%d", ti->tm_mday);
        lv_label_set_text(date_win_label, dwbuf);
    }
}

static void reset_base_time(void)
{
    base_tick = lv_tick_get();
    time_t now = time(NULL);
    struct tm *ti = localtime(&now);
    base_secs = ti->tm_hour * 3600.0 + ti->tm_min * 60.0 + ti->tm_sec;
}

/* ==================== INIT ==================== */
void watch_ui_init(void)
{
    current_theme = 0;
    const theme_t *t = &themes[0];

    lv_obj_t *scr = lv_disp_get_scr_act(NULL);
    lv_obj_set_style_bg_color(scr, t->screen_bg, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(scr, 0, LV_PART_MAIN);

    /* ---------- digital time ---------- */
    time_label = lv_label_create(scr);
    lv_obj_align(time_label, LV_ALIGN_TOP_MID, 0, 8);
    lv_obj_set_style_text_color(time_label, t->time_col, LV_PART_MAIN);
    lv_obj_set_style_text_font(time_label, &lv_font_montserrat_28, LV_PART_MAIN);
    lv_label_set_text(time_label, "00:00:00");

    /* ---------- date ---------- */
    date_label = lv_label_create(scr);
    lv_obj_align(date_label, LV_ALIGN_BOTTOM_MID, -55, -25);
    lv_obj_set_style_text_color(date_label, t->date_col, LV_PART_MAIN);
    lv_obj_set_style_text_font(date_label, &lv_font_source_han_sans_sc_16_cjk, LV_PART_MAIN);
    lv_label_set_text(date_label, "2026年1月1日");

    /* day of week */
    day_label = lv_label_create(scr);
    lv_obj_align(day_label, LV_ALIGN_BOTTOM_MID, 60, -25);
    lv_obj_set_style_text_color(day_label, t->day_col, LV_PART_MAIN);
    lv_obj_set_style_text_font(day_label, &lv_font_source_han_sans_sc_16_cjk, LV_PART_MAIN);
    lv_label_set_text(day_label, "星期日");

    /* ---------- outer bezel ---------- */
    bezel = lv_obj_create(scr);
    lv_obj_set_size(bezel, WATCH_SIZE + 24, WATCH_SIZE + 24);
    lv_obj_align(bezel, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_radius(bezel, (WATCH_SIZE + 24) / 2, LV_PART_MAIN);
    lv_obj_set_style_bg_color(bezel, t->bezel_bg, LV_PART_MAIN);
    lv_obj_set_style_border_color(bezel, t->bezel_border, LV_PART_MAIN);
    lv_obj_set_style_border_width(bezel, 2, LV_PART_MAIN);
    lv_obj_set_style_pad_all(bezel, 0, LV_PART_MAIN);
    lv_obj_set_style_shadow_color(bezel, t->glow_col, LV_PART_MAIN);
    lv_obj_set_style_shadow_opa(bezel, LV_OPA_10, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(bezel, 30, LV_PART_MAIN);
    lv_obj_set_style_shadow_spread(bezel, 4, LV_PART_MAIN);
    lv_obj_clear_flag(bezel, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(bezel, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(bezel, watch_click_cb, LV_EVENT_CLICKED, NULL);

    /* ---------- watch face ---------- */
    face = lv_obj_create(bezel);
    lv_obj_set_size(face, WATCH_SIZE, WATCH_SIZE);
    lv_obj_center(face);
    lv_obj_set_style_radius(face, WATCH_SIZE / 2, LV_PART_MAIN);
    lv_obj_set_style_bg_color(face, t->face_bg, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(face, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(face, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(face, 0, LV_PART_MAIN);
    lv_obj_clear_flag(face, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_clip_corner(face, true, LV_PART_MAIN);

    /* ---------- decorative concentric rings ---------- */
    inner_ring = lv_obj_create(face);
    lv_obj_set_size(inner_ring, WATCH_SIZE - 10, WATCH_SIZE - 10);
    lv_obj_center(inner_ring);
    lv_obj_set_style_radius(inner_ring, (WATCH_SIZE - 10) / 2, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(inner_ring, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_color(inner_ring, t->face_ring, LV_PART_MAIN);
    lv_obj_set_style_border_width(inner_ring, 1, LV_PART_MAIN);
    lv_obj_set_style_border_opa(inner_ring, LV_OPA_30, LV_PART_MAIN);
    lv_obj_set_style_pad_all(inner_ring, 0, LV_PART_MAIN);
    lv_obj_clear_flag(inner_ring, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t *ring2 = lv_obj_create(face);
    lv_obj_set_size(ring2, WATCH_SIZE - 30, WATCH_SIZE - 30);
    lv_obj_center(ring2);
    lv_obj_set_style_radius(ring2, (WATCH_SIZE - 30) / 2, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ring2, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_color(ring2, t->face_ring, LV_PART_MAIN);
    lv_obj_set_style_border_width(ring2, 1, LV_PART_MAIN);
    lv_obj_set_style_border_opa(ring2, LV_OPA_20, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ring2, 0, LV_PART_MAIN);
    lv_obj_clear_flag(ring2, LV_OBJ_FLAG_SCROLLABLE);

    /* ---------- 60 minute ticks ---------- */
    for(int i = 0; i < 60; i++) {
        if(i % 5 == 0) continue;
        float rad = i * 6.0f * PI / 180.0f;
        int tx = CX + (int)(sinf(rad) * TICK_RAD);
        int ty = CY - (int)(cosf(rad) * TICK_RAD);
        lv_obj_t *tk = lv_obj_create(face);
        lv_obj_set_size(tk, 2, 4);
        lv_obj_set_pos(tk, tx - 1, ty - 2);
        lv_obj_set_style_radius(tk, 1, LV_PART_MAIN);
        lv_obj_set_style_bg_color(tk, t->tick_min, LV_PART_MAIN);
        lv_obj_set_style_bg_opa(tk, LV_OPA_40, LV_PART_MAIN);
        lv_obj_set_style_border_width(tk, 0, LV_PART_MAIN);
        lv_obj_set_style_pad_all(tk, 0, LV_PART_MAIN);
    }

    /* ---------- 12 hour ticks ---------- */
    for(int i = 0; i < 12; i++) {
        float rad = i * 30.0f * PI / 180.0f;
        int tx = CX + (int)(sinf(rad) * TICK_RAD);
        int ty = CY - (int)(cosf(rad) * TICK_RAD);
        int w = (i % 3 == 0) ? 4 : 3;
        int h = (i % 3 == 0) ? 15 : 9;
        lv_obj_t *tk = lv_obj_create(face);
        lv_obj_set_size(tk, w, h);
        lv_obj_set_pos(tk, tx - w/2, ty - h/2);
        lv_obj_set_style_radius(tk, w/2, LV_PART_MAIN);
        lv_obj_set_style_bg_color(tk, t->tick_hour, LV_PART_MAIN);
        lv_obj_set_style_bg_opa(tk, LV_OPA_90, LV_PART_MAIN);
        lv_obj_set_style_border_width(tk, 0, LV_PART_MAIN);
        lv_obj_set_style_pad_all(tk, 0, LV_PART_MAIN);
    }

    /* ---------- hour numerals ---------- */
    const char *nums[] = {"12","1","2","3","4","5","6","7","8","9","10","11"};
    for(int i = 0; i < 12; i++) {
        float rad = i * 30.0f * PI / 180.0f;
        int nx = CX + (int)(sinf(rad) * NUM_RAD);
        int ny = CY - (int)(cosf(rad) * NUM_RAD);
        lv_obj_t *label = lv_label_create(face);
        lv_label_set_text(label, nums[i]);
        lv_obj_set_style_text_color(label, t->numeral, LV_PART_MAIN);
        lv_obj_set_style_text_font(label, &lv_font_montserrat_20, LV_PART_MAIN);
        lv_obj_align(label, LV_ALIGN_CENTER, nx - CX, ny - CY);
    }

    /* ---------- date window (at 3 o'clock) ---------- */
    date_win = lv_obj_create(face);
    lv_obj_set_size(date_win, 38, 24);
    lv_obj_set_pos(date_win, CX + 52, CY - 12);
    lv_obj_set_style_radius(date_win, 5, LV_PART_MAIN);
    lv_obj_set_style_bg_color(date_win, t->date_win_bg, LV_PART_MAIN);
    lv_obj_set_style_border_width(date_win, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(date_win, 0, LV_PART_MAIN);
    lv_obj_clear_flag(date_win, LV_OBJ_FLAG_SCROLLABLE);

    date_win_label = lv_label_create(date_win);
    lv_obj_center(date_win_label);
    lv_obj_set_style_text_color(date_win_label, t->date_win_text, LV_PART_MAIN);
    lv_obj_set_style_text_font(date_win_label, &lv_font_montserrat_18, LV_PART_MAIN);
    lv_label_set_text(date_win_label, "1");

    /* ---------- brand ---------- */
    brand = lv_label_create(face);
    lv_label_set_text(brand, "LVGL");
    lv_obj_align(brand, LV_ALIGN_CENTER, 0, -50);
    lv_obj_set_style_text_color(brand, t->brand_col, LV_PART_MAIN);
    lv_obj_set_style_text_font(brand, &lv_font_montserrat_14, LV_PART_MAIN);

    sub_text = lv_label_create(face);
    lv_label_set_text(sub_text, "AUTOMATIC");
    lv_obj_align(sub_text, LV_ALIGN_CENTER, 0, 76);
    lv_obj_set_style_text_color(sub_text, t->sub_col, LV_PART_MAIN);
    lv_obj_set_style_text_font(sub_text, &lv_font_montserrat_12, LV_PART_MAIN);

    /* ---------- hour hand ---------- */
    hour_hand = lv_obj_create(face);
    lv_obj_set_size(hour_hand, 10, 70);
    lv_obj_set_pos(hour_hand, CX - 5, CY - 70);
    lv_obj_set_style_radius(hour_hand, 5, LV_PART_MAIN);
    lv_obj_set_style_bg_color(hour_hand, t->hour_hand_col, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(hour_hand, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(hour_hand, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(hour_hand, 0, LV_PART_MAIN);
    lv_obj_set_style_shadow_color(hour_hand, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_shadow_opa(hour_hand, LV_OPA_30, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(hour_hand, 6, LV_PART_MAIN);
    lv_obj_set_style_shadow_ofs_x(hour_hand, 3, LV_PART_MAIN);
    lv_obj_set_style_shadow_ofs_y(hour_hand, 3, LV_PART_MAIN);
    lv_obj_set_style_transform_pivot_x(hour_hand, 5, LV_PART_MAIN);
    lv_obj_set_style_transform_pivot_y(hour_hand, 70, LV_PART_MAIN);

    /* ---------- minute hand ---------- */
    minute_hand = lv_obj_create(face);
    lv_obj_set_size(minute_hand, 6, 105);
    lv_obj_set_pos(minute_hand, CX - 3, CY - 105);
    lv_obj_set_style_radius(minute_hand, 3, LV_PART_MAIN);
    lv_obj_set_style_bg_color(minute_hand, t->minute_hand_col, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(minute_hand, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(minute_hand, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(minute_hand, 0, LV_PART_MAIN);
    lv_obj_set_style_shadow_color(minute_hand, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_shadow_opa(minute_hand, LV_OPA_30, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(minute_hand, 5, LV_PART_MAIN);
    lv_obj_set_style_shadow_ofs_x(minute_hand, 2, LV_PART_MAIN);
    lv_obj_set_style_shadow_ofs_y(minute_hand, 3, LV_PART_MAIN);
    lv_obj_set_style_transform_pivot_x(minute_hand, 3, LV_PART_MAIN);
    lv_obj_set_style_transform_pivot_y(minute_hand, 105, LV_PART_MAIN);

    /* ---------- second hand ---------- */
    second_hand = lv_obj_create(face);
    lv_obj_set_size(second_hand, 2, 120);
    lv_obj_set_pos(second_hand, CX - 1, CY - 110);
    lv_obj_set_style_radius(second_hand, 1, LV_PART_MAIN);
    lv_obj_set_style_bg_color(second_hand, t->second_hand_col, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(second_hand, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(second_hand, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(second_hand, 0, LV_PART_MAIN);
    lv_obj_set_style_shadow_color(second_hand, t->second_hand_col, LV_PART_MAIN);
    lv_obj_set_style_shadow_opa(second_hand, LV_OPA_40, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(second_hand, 8, LV_PART_MAIN);
    lv_obj_set_style_transform_pivot_x(second_hand, 1, LV_PART_MAIN);
    lv_obj_set_style_transform_pivot_y(second_hand, 110, LV_PART_MAIN);

    /* second hand tail */
    second_tail = lv_obj_create(face);
    lv_obj_set_size(second_tail, 2, 22);
    lv_obj_set_pos(second_tail, CX - 1, CY);
    lv_obj_set_style_radius(second_tail, 1, LV_PART_MAIN);
    lv_obj_set_style_bg_color(second_tail, t->second_hand_col, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(second_tail, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(second_tail, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(second_tail, 0, LV_PART_MAIN);
    lv_obj_set_style_transform_pivot_x(second_tail, 1, LV_PART_MAIN);
    lv_obj_set_style_transform_pivot_y(second_tail, 0, LV_PART_MAIN);

    /* ---------- center cap ---------- */
    cap_outer = lv_obj_create(face);
    lv_obj_set_size(cap_outer, 14, 14);
    lv_obj_set_pos(cap_outer, CX - 7, CY - 7);
    lv_obj_set_style_radius(cap_outer, 7, LV_PART_MAIN);
    lv_obj_set_style_bg_color(cap_outer, t->cap_outer_col, LV_PART_MAIN);
    lv_obj_set_style_border_width(cap_outer, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(cap_outer, 0, LV_PART_MAIN);

    cap_inner = lv_obj_create(face);
    lv_obj_set_size(cap_inner, 5, 5);
    lv_obj_set_pos(cap_inner, CX - 2, CY - 2);
    lv_obj_set_style_radius(cap_inner, 2, LV_PART_MAIN);
    lv_obj_set_style_bg_color(cap_inner, t->cap_inner_col, LV_PART_MAIN);
    lv_obj_set_style_border_width(cap_inner, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(cap_inner, 0, LV_PART_MAIN);

    /* ---------- timers ---------- */
    reset_base_time();
    lv_timer_create(watch_timer_cb, 50, NULL);
    lv_timer_create(glow_timer_cb, 50, NULL);
    watch_timer_cb(NULL);
}
