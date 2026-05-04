#include "mylist.h"
#include <stdlib.h>
#include <stdio.h>

static void btn_key_cb(lv_event_t * e)
{
    // 获取事件代码
    mylist_t * mylist = lv_event_get_user_data(e);
    mylist->count++;
    printf("mylist count: %d\n", mylist->count);

}
/**
 * @brief 创建一个自定义的列表对象
 *
 * @param parent 父对象
 * @return lv_obj_t* 创建的列表对象
 */
lv_obj_t * lv_mylist_create(lv_obj_t * parent)
{
    // 创建mylist作为返回值
    mylist_t * mylist = lv_malloc_zeroed(sizeof(mylist_t));
    //创建一个底层结构体  => 屏幕
    lv_obj_t * obj = lv_list_create(parent);

    // 根据按钮的样式进行修改
    // 删除边框
    lv_obj_set_style_border_width(obj, 0, 0);
    // 修改颜色 设置为蓝色
    lv_obj_set_style_bg_color(obj, lv_palette_main(LV_PALETTE_BLUE), LV_PART_MAIN);
    // 设置默认大小
    lv_obj_set_size(obj, 40, 20);
    // 设置默认位置
    lv_obj_set_pos(obj, 10, 10);
    // 修改圆角 设置为10像素
    lv_obj_set_style_radius(obj, 10, LV_PART_MAIN);
    // 添加阴影
    lv_obj_set_style_shadow_color(obj, lv_palette_main(LV_PALETTE_GREY), LV_PART_MAIN);
    // 设置阴影宽度为10像素
    lv_obj_set_style_shadow_width(obj, 10, LV_PART_MAIN);
    // 设置阴影偏移为(2, 3)
    lv_obj_set_style_shadow_offset_x(obj, 2, LV_PART_MAIN);
    lv_obj_set_style_shadow_offset_y(obj, 3, LV_PART_MAIN);
    //添加标志，可点击
    lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
    // 添加事件回调函数，监听点击事件，并传递一个字符串参数"mylist"
    lv_obj_add_event_cb(obj, btn_key_cb, LV_EVENT_CLICKED, mylist);

    mylist->btn = obj;
    mylist->count = 0;

    // 将mylist数据附加到lv_obj对象上，避免内存泄漏
    lv_obj_set_user_data(obj, mylist);

    return obj;

}
