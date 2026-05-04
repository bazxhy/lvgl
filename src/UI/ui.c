#include "ui.h"
#include <stdlib.h>
#include <stdio.h>

// ===== 原来的代码，已注释掉 =====

//事件回调函数，参数是一个指向事件对象的指针
static void btn_event_cb(lv_event_t * e)
    {
        // 获取事件代码
        char * str = lv_event_get_user_data(e);
        // 获取当前是哪个对象触发了回调函数
        lv_obj_t * btn = lv_event_get_target(e);
        // 打印输出
        printf("Button %s clicked\n", str);

        //获取按钮的父类
        lv_obj_t * parent = lv_obj_get_parent(btn);
        lv_obj_t * slider = lv_obj_get_child(parent, 1); // 获取父类的第二个子对象，即滑块对象
        //修改滑块的值，增加1，并启用动画效果
        lv_slider_set_value(slider, lv_slider_get_value(slider) + 1, LV_ANIM_ON);
        lv_obj_send_event(slider, LV_EVENT_CLICKED, NULL); // 发送一个点击事件给滑块对象，触发滑块的事件回调函数

    }

static void btn_huakuai_cb(lv_event_t * e)
    {
        // 获取事件代码
        char * str = lv_event_get_user_data(e);
        // 获取当前是哪个对象触发了回调函数
        lv_obj_t * slider = lv_event_get_target(e);
        // 获取滑块的当前值
        int32_t value = lv_slider_get_value(slider);
        printf("Slider %s value changed: %d\n", str, value);
    }


static void btn_gundong_cb(lv_event_t * e)
    {
        // 精准的获取当前一次的滚动 滚动的方向和距离
        lv_obj_t * gundong = lv_event_get_target(e);

        static int32_t last_scroll_x = 0;
        static int32_t last_scroll_y = 0;

        int32_t scroll_x = lv_obj_get_scroll_x(gundong);
        int32_t scroll_y = lv_obj_get_scroll_y(gundong);

        int32_t diff_x = scroll_x - last_scroll_x;
        int32_t diff_y = scroll_y - last_scroll_y;

        if(diff_x > 0) {
            printf("Scrolled right by %d\n", diff_x);
        } else if(diff_x < 0) {
            printf("Scrolled left by %d\n", -diff_x);
        }
        if(diff_y > 0) {
            printf("Scrolled down by %d\n", diff_y);
        } else if(diff_y < 0) {
            printf("Scrolled up by %d\n", -diff_y);
        }
        last_scroll_x = scroll_x;
        last_scroll_y = scroll_y;
    }



void ui_init(void)
{
    /*回调函数的使用

    lv_obj_t * scr = lv_disp_get_scr_act(NULL);
    lv_obj_t * btn = lv_btn_create(scr);
    lv_obj_t * slider = lv_slider_create(scr);
    lv_obj_set_size(slider, 100, 20);
    lv_obj_align(slider, LV_ALIGN_CENTER, 0, 50);
    lv_obj_set_size(btn, 100, 50);
    lv_obj_align(btn, LV_ALIGN_CENTER, 0, 0);
    // 给按钮添加事件回调函数，监听点击事件，并传递一个字符串参数"hello"
    lv_obj_add_event_cb(btn, btn_event_cb, LV_EVENT_CLICKED, "hello");
    // 给滑块添加事件回调函数，监听点击事件，并传递一个字符串参数"slider"
    lv_obj_add_event_cb(slider, btn_huakuai_cb, LV_EVENT_CLICKED, "slider");

    // 创建mylist对象
    lv_obj_t * mylist_t = lv_mylist_create(scr);
    // 设置mylist的位置和大小
    */

    /*弹性布局
    //设置弹性布局
    // 获取当前屏幕对象
    lv_obj_t * scr = lv_disp_get_scr_act(NULL);
    // 设置屏幕的布局为弹性布局
    lv_obj_set_layout(scr, LV_LAYOUT_FLEX);
    // 设置弹性布局的排列方式为横向排列
    lv_obj_set_flex_flow(scr, LV_FLEX_FLOW_ROW);
    // 创建10个按钮对象，并添加到屏幕上
    for (uint8_t i = 0; i < 10; i++) {
        lv_obj_t * btn = lv_button_create(scr);
    }
        */

    /*网格布局
    //网格布局
    lv_obj_t * scr = lv_screen_active();
    // 设置大小
    lv_obj_set_size(scr, 500, 500);
    // 获取当前屏幕对象
    lv_obj_t * obj = lv_obj_create(scr);

    // 设置屏幕的布局为弹性布局
    lv_obj_set_layout(obj, LV_LAYOUT_GRID);
    //去除边距
    lv_obj_set_style_pad_all(obj, 0, LV_PART_MAIN);
    // 修改大小
    lv_obj_set_size(obj, 500, 500);
    // 设置网格布局的行和列的数目
    static int32_t column_dsc[] = {100, 100, 100 , LV_GRID_TEMPLATE_LAST};
    static int32_t row_dsc[] = {100, 100, 100 , LV_GRID_TEMPLATE_LAST};
    // 设置网格是两列三行
    lv_obj_set_grid_dsc_array(obj, column_dsc, row_dsc);
    for (uint8_t i = 0; i < 9; i++) {
        lv_obj_t * btn = lv_button_create(obj);
        // 设置大小
        lv_obj_set_size(btn, 80, 80);
        // 设置按钮在网格中的位置
        lv_obj_set_grid_cell(btn, LV_GRID_ALIGN_START, i % 3, 1, LV_GRID_ALIGN_START, i / 3, 1);
        // 设置按钮的标签
        lv_obj_t * label = lv_label_create(btn);
        char buf[4];
        sprintf(buf, "%d", i + 1);
        lv_label_set_text(label, buf);
        lv_obj_center(label);

    }

    //隐藏滚动条
    lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
    // 修改滚动条样式
    lv_obj_set_style_bg_color(obj, lv_palette_main(LV_PALETTE_RED), LV_PART_SCROLLBAR);
    lv_obj_set_style_bg_opa(obj, LV_OPA_COVER, LV_PART_SCROLLBAR);
    */

    /*滚动基础
    // 创建屏幕
    lv_obj_t * scr = lv_disp_get_scr_act(NULL);
     // 设置屏幕的布局为弹性布局
    // 创建一个子类对象
    lv_obj_t * child = lv_obj_create(scr);
    lv_obj_set_size(child, 240, 320);
    // 创建一个按钮
    lv_obj_t * btn = lv_button_create(child);
    // 设置按钮的大小和位置
    lv_obj_set_size(btn, 100, 50);
    lv_obj_align(btn, LV_ALIGN_CENTER, 0, 0);
    // 设置滚动条颜色
    lv_obj_set_style_bg_color(child, lv_palette_main(LV_PALETTE_RED), LV_PART_SCROLLBAR);
    // 设置滚动结束的回调函数
    lv_obj_add_event_cb(child, btn_gundong_cb, LV_EVENT_SCROLL_END, "scroll end");
    */


    /*吸附效果
    // 创建屏幕
    lv_obj_t * scr = lv_disp_get_scr_act(NULL);
    //创建子类
    lv_obj_t * child = lv_obj_create(scr);
    // 设置子类的大小和位置
    lv_obj_set_size(child, 240, 320);
    lv_obj_align(child, LV_ALIGN_CENTER, 0, 0);

    // 设置弹性布局
    lv_obj_set_layout(child, LV_LAYOUT_FLEX);
    // 设置水平布局不换行
    lv_obj_set_flex_flow(child, LV_FLEX_FLOW_ROW);
    // 创建十个按钮
    for (uint8_t i = 0; i < 10; i++) {
        lv_obj_t * btn = lv_button_create(child);
        // 设置按钮的大小和位置
        lv_obj_set_size(btn, 80, 50);
        // 设置按钮的标签
        lv_obj_t * label = lv_label_create(btn);
        char buf[4];
        sprintf(buf, "%d", i + 1);
        lv_label_set_text(label, buf);
        lv_obj_center(label);
    }
    // 设置滚动类型为吸附
    lv_obj_set_scroll_snap_x(child, LV_SCROLL_SNAP_CENTER);
    // 设置滚动一次功能
    lv_obj_add_flag(child, LV_OBJ_FLAG_SCROLL_ONE);
    */
    /*折线展示
    // 创建屏幕
    lv_obj_t * scr = lv_disp_get_scr_act(NULL);
    // 创建一个子类对象
    lv_obj_t * child = lv_obj_create(scr);
    // 设置子类的大小和位置
    lv_obj_set_size(child, 240, 320);
    lv_obj_align(child, LV_ALIGN_CENTER, 0, 0);
    // 创建折线对象
    lv_obj_t * line = lv_line_create(child);
    // 设置折线对象的大小和位置
    lv_obj_set_size(line, 200, 200);
    lv_obj_align(line, LV_ALIGN_CENTER, 0, 0);
    // 设置折线样式
    lv_obj_set_style_line_color(line, lv_palette_main(LV_PALETTE_BLUE), LV_PART_MAIN);
    lv_obj_set_style_line_width(line, 2, LV_PART_MAIN);
    // 定义一个数组，包含折线经过的点的坐标
    static lv_point_precise_t points[] = {
        {10, 10},
        {20, 20},
        {30, 15},
        {40, 25},
        {50, 20}
    };
    // 设置折线经过的点的坐标
    lv_line_set_points(line, points, 5);
*/



}
