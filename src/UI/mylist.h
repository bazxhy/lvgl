#ifndef MYLIST_H
#define MYLIST_H

#include "lvgl/lvgl.h"
#include <stdlib.h>
#include <stdio.h>

typedef struct {
    lv_obj_t * btn; // 列表对象
    uint32_t count;// 其他成员变量可以根据需要添加
} mylist_t;

/**
 * @brief 创建一个自定义的列表对象
 *
 * @param parent 父对象
 * @return lv_obj_t* 创建的列表对象
 */
lv_obj_t * lv_mylist_create(lv_obj_t * parent);

#endif // MYLIST_H
