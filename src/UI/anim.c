#include "lvgl/lvgl.h"
#include "ui.h"
#include "anim.h"
#include <stdlib.h>
#include <stdio.h>


// 创建动画对象
static lv_anim_t anim;
static lv_anim_t * running_anim = NULL;


// 动画执行回调函数
void anim_exec_cb(void * var, int32_t value)
{
    lv_obj_set_x((lv_obj_t *)var, value);
}

// 按钮回调函数
void btn_anniu_cb(lv_event_t * e)
{
    static uint8_t count_float = 0;
    count_float++;
    // 运行动画
    running_anim = lv_anim_start(&anim);
    if(count_float % 2 == 0) {
        //lv_anim_set_values(&anim, 0, 200);// 设置动画的起始值和结束值
        lv_anim_delete(running_anim->var, running_anim->exec_cb);
        running_anim = NULL;
    } else {
        //lv_anim_set_values(&anim, 200, 0);



    }
    if(count_float > 10) {
        count_float = 1;
    }
}

void anim_my_init(void)
{
// 动画创建
    // 创建屏幕
    lv_obj_t * scr = lv_disp_get_scr_act(NULL);
    // 创建一个子类对象
    lv_obj_t * child = lv_obj_create(scr);
    // 设置子类的大小和位置
    lv_obj_set_size(child, 240, 320);
    lv_obj_align(child, LV_ALIGN_CENTER, 0, 0);
    // 创建一个按钮
    lv_obj_t * btn = lv_button_create(child);
    // 设置按钮的大小和位置
    lv_obj_set_size(btn, 100, 50);
    lv_obj_align(btn, LV_ALIGN_CENTER, 0, 0);
    // 创建按键回调函数
    lv_obj_add_event_cb(btn, btn_anniu_cb, LV_EVENT_CLICKED, "hello");
    // 创建一行文字
    lv_obj_t * label = lv_label_create(child);
    lv_label_set_text(label, "Hello, World!");
    lv_obj_align(label, LV_ALIGN_CENTER, 0, 50);

    lv_anim_init(&anim);
    // 设置动画函数
    lv_anim_set_exec_cb(&anim, (lv_anim_exec_xcb_t)anim_exec_cb);
    // 添加控制对象
    lv_anim_set_var(&anim, label);
    // 设置动画运行时间
    lv_anim_set_time(&anim, 500);
    // 设置动画的起始值和结束值
    lv_anim_set_values(&anim, 0, 200);
    // 添加反向运行
    lv_anim_set_playback_duration(&anim, 500);
    lv_anim_set_playback_delay(&anim, 500);
}
