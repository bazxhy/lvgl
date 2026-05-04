---
name: lvgl
description: LVGL PC Simulator project skill. Use when the user asks about building, adding UI files, configuring LVGL, or working with LVGL widgets in this project.
allowed-tools: Bash, Read, Write, Edit, Glob, Grep, WebFetch, WebSearch
---

# LVGL PC Simulator 项目技能

## 项目信息

| 项目 | 版本 |
|------|------|
| LVGL | v9.6.0-dev |
| 编译器 | GCC (MSYS2 UCRT64) |
| 构建系统 | CMake + Ninja |
| 显示后端 | SDL2 |
| 平台 | Windows |

## 项目结构

```
D:\lv_port_pc_vscode_new\
├── CMakeLists.txt          # 顶层 CMake，定义编译目标和依赖
├── lv_conf.h               # LVGL 配置文件（颜色深度/字体/组件开关）
├── lvgl/                   # LVGL v9.6.0-dev 库源码
│   ├── CMakeLists.txt
│   ├── lvgl.h              # LVGL 主头文件
│   ├── env_support/cmake/main.cmake  # LVGL 构建逻辑
│   └── src/                # LVGL 源码 (core/widgets/draw/libs 等)
├── src/
│   ├── main.c              # 程序入口 (循环调用 lv_timer_handler)
│   ├── hal/hal.c           # SDL2 初始化: 窗口 + 鼠标 + 键盘 + 滚轮
│   ├── mouse_cursor_icon.c # 鼠标光标图片数据
│   ├── sysmon_helper.c     # 系统监视器辅助
│   ├── UI/                 # ★ 用户 UI 代码目录
│   │   ├── ui.c / ui.h     # 主 UI
│   │   ├── anim.c / anim.h # 动画示例
│   │   ├── lottie.c / lottie.h       # Lottie 动画
│   │   ├── lv_example_lottie_approve.c # Lottie 数据
│   │   ├── mylist.c / mylist.h       # 自定义列表组件
│   │   └── menu.c / menu.h           # 菜单
│   └── Watch_UI/
│       └── watch_ui.c / watch_ui.h   # 模拟手表表盘
├── build/                  # CMake 构建输出
└── bin/
    └── main.exe            # 可执行文件
```

## 构建命令

```bash
# 在 MSYS2 UCRT64 终端中:

# 配置 (首次或 lv_conf.h 变更后)
cmake -B build -G Ninja \
  -DCONFIG_LV_BUILD_DEMOS=OFF \
  -DCONFIG_LV_BUILD_EXAMPLES=OFF

# 编译
cmake --build build

# 运行
./bin/main.exe
```

**重要**: 必须在 MSYS2 UCRT64 环境中运行，编译器路径为 `D:\mysys2\ucrt64\bin\gcc.exe`。

## 添加新 UI 文件

添加新的 UI 功能只需 3 步：

1. 创建 `src/UI/my_feature.c` 和 `src/UI/my_feature.h`
2. 在 CMakeLists.txt 中添加：
   - `list(APPEND MAIN_SOURCES ...)` → 加入 `.c`
   - `add_executable(main ...)` → 加入 `.h`
3. 在 `src/main.c` 中 include 头文件并调用初始化函数

## lv_conf.h 配置速查

```
LV_COLOR_DEPTH 32           # 32位色深
LV_USE_SDL 1                # SDL2 显示/输入驱动
LV_USE_LOTTIE 1             # Lottie 动画 (依赖 thorvg)
LV_USE_THORVG_INTERNAL 1    # 内置 ThorVG 矢量图形
LV_USE_VECTOR_GRAPHIC 1     # 矢量图形支持
LV_USE_MATRIX 1             # 矩阵运算 (ThorVG 需要)
LV_USE_FLOAT 1              # 浮点运算 (matrix 需要)
LV_USE_CANVAS 1             # 画布 (lottie 需要)
LV_FONT_MONTSERRAT_* = 1   # 英文字体
LV_FONT_SOURCE_HAN_SANS_SC_16_CJK = 1  # 中文字体
```

## LVGL v9.6 常用 API

### 对象操作
- `lv_obj_create(parent)` — 创建基础对象
- `lv_obj_set_size(obj, w, h)` / `lv_obj_set_pos(obj, x, y)`
- `lv_obj_align(obj, align, x_ofs, y_ofs)` / `lv_obj_center(obj)`
- `lv_obj_add_flag(obj, flag)` / `lv_obj_add_event_cb(obj, cb, filter, data)`
- `lv_obj_set_style_<prop>(obj, val, selector)` — 局部样式

### 控件
- `lv_button_create(parent)` / `lv_label_create(parent)`
- `lv_label_set_text(label, text)` / `lv_label_set_text_fmt(label, fmt, ...)`
- `lv_image_create(parent)` / `lv_image_set_src(img, src)`
- `lv_slider_create(parent)` / `lv_slider_set_value(slider, val, anim)`
- `lv_arc_create(parent)` / `lv_arc_set_range(arc, min, max)`
- `lv_bar_create(parent)` / `lv_bar_set_value(bar, val, anim)`

### 动画
- `lv_anim_init(&a)` → `lv_anim_set_duration/exec_cb/values/var` → `lv_anim_start(&a)`
- 路径: `lv_anim_path_ease_in/out/in_out/overshoot/bounce/linear`
- 反向播放: `lv_anim_set_playback_duration` / `lv_anim_set_playback_delay`

### Lottie 动画
```c
lv_obj_t * lottie = lv_lottie_create(parent);
lv_lottie_set_src_data(lottie, data_array, data_size);
lv_lottie_set_buffer(lottie, w, h, buf);
lv_obj_center(lottie);
```
**注意**: Lottie JSON 需要用 LVGL 在线工具转换为 C 字节数组。

## 从 MSYS2 运行构建

所有构建命令都需要在 MSYS2 环境中执行：

```bash
MSYS2_PATH="d:/mysys2/usr/bin/bash.exe"
"$MSYS2_PATH" -lc "cd /d/lv_port_pc_vscode_new && cmake -B build -G Ninja -DCONFIG_LV_BUILD_DEMOS=OFF -DCONFIG_LV_BUILD_EXAMPLES=OFF"
"$MSYS2_PATH" -lc "cd /d/lv_port_pc_vscode_new && cmake --build build"
```

## 常见问题

| 问题 | 解决 |
|------|------|
| `lv_font_xxx undeclared` | 在 lv_conf.h 中启用对应字体 |
| `#error "xxx needs LV_USE_XXX"` | 在 lv_conf.h 中启用缺失的组件 |
| Lottie 链接错误 | 添加动画数据 `.c` 文件到编译列表 |
| GCC 找不到 | 必须使用 MSYS2 UCRT64 的 gcc.exe |
| ThorVG 编译失败 | 确保 `LV_USE_THORVG_INTERNAL=1` 且 `<cstdint>` 存在 |

## 切换 UI

在 `src/main.c` 中修改 `sdl_hal_init()` 后的调用：

```c
ui_init();                // 主 UI (flex 布局示例)
anim_my_init();           // 动画示例
lv_example_lottie_1();   // Lottie 动画
watch_ui_init();          // 模拟手表
```
