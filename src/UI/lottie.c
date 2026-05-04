#include "lvgl/lvgl.h"
#include "lottie.h"
#include <stdlib.h>
#include <stdio.h>

/**
 * @title Lottie animation from memory
 * @brief Play a Lottie JSON animation embedded as a C byte array.
 *
 * An `lv_lottie` widget on the active screen receives the approve
 * animation through `lv_lottie_set_src_data`, pointing at the
 * `lv_example_lottie_approve` byte array and its size. A 64x64
 * ARGB8888 premultiplied buffer is attached with
 * `lv_lottie_set_buffer` when the draw buffer alignment allows, or an
 * `LV_DRAW_BUF_DEFINE_STATIC` draw buffer via `lv_lottie_set_draw_buf`
 * otherwise, then the widget is centered.
 */
void lv_example_lottie_1(void)
{
    /* TODO: 需要 Lottie 动画数据文件(.json 转换为 C 字节数组)
     * 使用 LVGL 在线工具 https://lvgl.io/tools/lottie 转换
     * 转换后将生成的 .c 文件加入编译，取消下面的注释即可:
     */

    // 示例动画数据和大小，实际使用时请替换为自己的动画数据
    extern const uint8_t lv_example_lottie_approve[];
    extern const size_t lv_example_lottie_approve_size;
    // 创建 Lottie 对象
    lv_obj_t * lottie = lv_lottie_create(lv_screen_active());
    // 设置 Lottie 动画数据
    //lv_lottie_set_src_data(lottie, lv_example_lottie_approve, lv_example_lottie_approve_size);
    // 设置图片绝对路径
    lv_lottie_set_src_file(lottie, "D:/lv_port_pc_vscode_new/Loader_animation.json");

    // 设置 Lottie 绘制缓冲区->根据动画尺寸和颜色格式调整缓冲区大小
    static uint8_t buf[124 * 124 * 4];
    lv_lottie_set_buffer(lottie, 124, 124, buf);

    lv_obj_center(lottie);

}
