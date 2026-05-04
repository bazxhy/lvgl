# CLAUDE.md

LVGL PC Simulator (Windows) — 在桌面端开发和调试 LVGL GUI 应用。

## 关键路径

| 路径 | 用途 |
|------|------|
| `lv_conf.h` | LVGL 配置 (颜色/字体/组件开关) |
| `src/main.c` | 程序入口，选择运行的 UI |
| `src/UI/` | ★ 用户 UI 文件目录 |
| `src/hal/hal.c` | SDL2 初始化 |
| `CMakeLists.txt` | 编译目标与源文件列表 |

## 构建 (MSYS2 UCRT64 环境)

```bash
cmake -B build -G Ninja -DCONFIG_LV_BUILD_DEMOS=OFF -DCONFIG_LV_BUILD_EXAMPLES=OFF
cmake --build build
```

**必须使用 MSYS2 shell**: `"d:/mysys2/usr/bin/bash.exe" -lc "..."`

## 添加 UI 文件

1. 创建 `src/UI/xxx.c` + `src/UI/xxx.h`
2. CMakeLists.txt 两处添加：`MAIN_SOURCES` (`.c`) + `add_executable` (`.h`)
3. `src/main.c` include 并调用

## LVGL v9.6 提醒

- 动画: `playback` 不是 `playbake`
- 动画回调签名: `void cb(void * var, int32_t value)`
- 颜色: `lv_color_hex(0xFF0000)` 或 `lv_palette_main(LV_PALETTE_RED)`
- 尺寸: `lv_pct(50)` = 50%, `LV_SIZE_CONTENT` = 自适应
- 样式: `lv_obj_set_style_bg_color(obj, color, 0)` 直接设局部样式
- `lv_anim_set_time` → 已改名 `lv_anim_set_duration`
- `lv_anim_set_playback_time` → 已改名 `lv_anim_set_playback_duration`
