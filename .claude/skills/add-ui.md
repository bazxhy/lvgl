---
name: add-ui
description: Add a new UI component to the LVGL PC project. Creates .c/.h files, updates CMakeLists.txt and main.c to wire everything together.
allowed-tools: Bash, Read, Write, Edit, Glob, Grep
---

# 添加 UI 组件

专用的 UI 组件添加技能。按标准流程创建文件、更新构建配置、在主入口中注册。

## 执行步骤

### 1. 确认组件名称

向用户确认:
- 组件名称 (如 `gauge`, `dashboard`, `setting`)
- 中文功能描述

### 2. 创建源文件

在 `src/UI/` 下创建 `<name>.h` 和 `<name>.c`。

头文件模板 `<name>.h`:
```c
#ifndef <NAME_UPPER>_H
#define <NAME_UPPER>_H

#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl/lvgl.h"

void <name>_init(void);

#ifdef __cplusplus
}
#endif

#endif
```

源文件模板 `<name>.c`:
```c
#include "lvgl/lvgl.h"
#include "<name>.h"

void <name>_init(void)
{
    lv_obj_t * scr = lv_screen_active();

    /* TODO: 在此添加 UI 布局代码 */

    // 示例: lv_obj_t * label = lv_label_create(scr);
    // lv_label_set_text(label, "Hello");
    // lv_obj_center(label);
}
```

### 3. 更新 CMakeLists.txt

在 `CMakeLists.txt` 中找到 `MAIN_SOURCES` 行，在末尾添加 `src/UI/<name>.c`:
```cmake
list(APPEND MAIN_SOURCES ... src/UI/<name>.c)
```

在 `add_executable` 行中添加 `src/UI/<name>.h`。

### 4. 更新 main.c

在 `src/main.c` 的 include 区域添加:
```c
#include "UI/<name>.h"
```

### 5. 构建验证

```bash
cmake --build build
```

## 常用 UI 模板片段

### 居中的对象
```c
lv_obj_t * obj = lv_obj_create(parent);
lv_obj_set_size(obj, 200, 150);
lv_obj_center(obj);
```

### 带事件回调的按钮
```c
static void btn_cb(lv_event_t * e) {
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED) {
        /* 处理点击 */
    }
}
lv_obj_t * btn = lv_button_create(parent);
lv_obj_add_event_cb(btn, btn_cb, LV_EVENT_CLICKED, NULL);
```

### Flex 布局容器
```c
lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_ROW_WRAP);
lv_obj_set_flex_align(cont, LV_FLEX_ALIGN_SPACE_EVENLY,
    LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
lv_obj_set_style_pad_all(cont, 10, 0);
lv_obj_set_style_pad_gap(cont, 10, 0);
```

### 动画
```c
lv_anim_t a;
lv_anim_init(&a);
lv_anim_set_var(&a, obj);
lv_anim_set_exec_cb(&a, (lv_anim_exec_xcb_t)lv_obj_set_x);
lv_anim_set_duration(&a, 500);
lv_anim_set_values(&a, 0, 200);
lv_anim_set_path_cb(&a, lv_anim_path_ease_out);
lv_anim_start(&a);
```
