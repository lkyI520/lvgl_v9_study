#include "./ui/study/inc/slider.h"
#include "lvgl.h"
#include <stdio.h>

static lv_obj_t * g_slider = nullptr;
static lv_obj_t * g_value_label = nullptr;      // 显示滑块值的标签
static lv_obj_t * g_position_label = nullptr;   // 显示knob位置的标签
static lv_obj_t * g_center_label = nullptr;     // 显示knop中心的标签
static lv_obj_t * g_size_label = nullptr;       // 显示knob大小的标签
static lv_obj_t * g_lbl_sli_val = nullptr;

void get_slider_knob_position();

// 更新所有标签显示
static void update_labels()
{
    if (g_slider == nullptr) return;

    // 强制更新滑块布局，确保knob位置是最新的
    lv_obj_update_layout(g_slider);

    // 获取当前滑块值
    int32_t value = lv_slider_get_value(g_slider);

    // 更新值标签
    char value_buf[32];
    snprintf(value_buf, sizeof(value_buf), "Value: %d", value);
    lv_label_set_text(g_value_label, value_buf);

    // 获取knob位置信息
    lv_slider_t * slider = (lv_slider_t *)g_slider;
    lv_area_t knob_area = slider->right_knob_area;

    int32_t knob_x1 = knob_area.x1;
    int32_t knob_y1 = knob_area.y1;
    int32_t knob_x2 = knob_area.x2;
    int32_t knob_y2 = knob_area.y2;
    int32_t knob_center_x = (knob_x1 + knob_x2) / 2;
    int32_t knob_center_y = (knob_y1 + knob_y2) / 2;
    int32_t knob_width = knob_x2 - knob_x1 + 1;
    int32_t knob_height = knob_y2 - knob_y1 + 1;

    // 更新标签文本
    lv_label_set_text_fmt(g_lbl_sli_val, "%d", value);

    // 强制更新布局以获取正确的宽高
    lv_obj_update_layout(g_lbl_sli_val);

    // 获取标签的实际宽高
    lv_coord_t width = lv_obj_get_width(g_lbl_sli_val);
    lv_coord_t height = lv_obj_get_height(g_lbl_sli_val);

    // 计算标签左上角位置，使其中心对齐 knob 中心
    lv_coord_t star_posx = knob_center_x - width / 2;
    lv_coord_t star_posy = knob_center_y - height / 2;

    // 设置标签位置
    lv_obj_set_pos(g_lbl_sli_val, star_posx, star_posy);


    // 更新位置标签
    char pos_buf[64];
    snprintf(pos_buf, sizeof(pos_buf), "Position: (%d, %d) - (%d, %d)",
             knob_x1, knob_y1, knob_x2, knob_y2);
    lv_label_set_text(g_position_label, pos_buf);

    // 更新中心标签
    char center_buf[48];
    snprintf(center_buf, sizeof(center_buf), "Center: (%d, %d)",
             knob_center_x, knob_center_y);
    lv_label_set_text(g_center_label, center_buf);

    // 更新大小标签
    char size_buf[32];
    snprintf(size_buf, sizeof(size_buf), "Size: %d x %d", knob_width, knob_height);
    lv_label_set_text(g_size_label, size_buf);
}

// 滑动条事件回调函数
static void slider_event_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);

    // 在值改变、拖动中、释放后更新标签
    if(code == LV_EVENT_VALUE_CHANGED || code == LV_EVENT_PRESSING || code == LV_EVENT_RELEASED) {

        if(code == LV_EVENT_VALUE_CHANGED) {
            lv_obj_t * slider = (lv_obj_t *)lv_event_get_target(e);
            int32_t value = lv_slider_get_value(slider);
            printf("Slider value changed to: %d\n", value);
        }

        // 更新所有标签显示
        update_labels();
    }
}

void slider_test(lv_obj_t * screen)
{
    // 创建滑块
    g_slider = lv_slider_create(screen);
    lv_obj_set_size(g_slider, LV_PCT(50), LV_PCT(8));
    lv_slider_set_range(g_slider, 0, 100);
    lv_slider_set_value(g_slider, 10, LV_ANIM_ON);
    lv_obj_center(g_slider);
    lv_obj_set_style_bg_color(g_slider, lv_color_hex(0xCCCCFF), LV_PART_KNOB);

    // 添加事件回调 - 监听值改变、拖动和释放事件
    lv_obj_add_event_cb(g_slider, slider_event_cb, LV_EVENT_VALUE_CHANGED, nullptr);
    lv_obj_add_event_cb(g_slider, slider_event_cb, LV_EVENT_PRESSING, nullptr);
    lv_obj_add_event_cb(g_slider, slider_event_cb, LV_EVENT_RELEASED, nullptr);

    // --- 创建显示信息的标签 ---

    // 标题标签
    lv_obj_t * title_label = lv_label_create(screen);
    lv_label_set_text(title_label, "Slider Information");
    lv_obj_set_style_text_font(title_label, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_color(title_label, lv_color_hex(0x000080), 0);
    lv_obj_align(title_label, LV_ALIGN_TOP_MID, 0, 20);

    // 创建容器来放置所有信息标签
    lv_obj_t * info_container = lv_obj_create(screen);
    lv_obj_set_size(info_container, 300, 200);
    lv_obj_set_style_bg_color(info_container, lv_color_hex(0xF0F0F0), 0);
    lv_obj_set_style_border_color(info_container, lv_color_hex(0xCCCCCC), 0);
    lv_obj_set_style_border_width(info_container, 1, 0);
    lv_obj_set_style_radius(info_container, 10, 0);
    lv_obj_align(info_container, LV_ALIGN_BOTTOM_MID, 0, -20);

    // 值标签
    g_value_label = lv_label_create(info_container);
    lv_label_set_text(g_value_label, "Value: 10");
    lv_obj_set_style_text_font(g_value_label, &lv_font_montserrat_14, 0);
    lv_obj_align(g_value_label, LV_ALIGN_TOP_LEFT, 20, 20);

    // 位置标签
    g_position_label = lv_label_create(info_container);
    lv_label_set_text(g_position_label, "Position: (0, 0) - (0, 0)");
    lv_obj_set_style_text_font(g_position_label, &lv_font_montserrat_14, 0);
    lv_obj_align_to(g_position_label, g_value_label, LV_ALIGN_OUT_BOTTOM_LEFT, 0, 15);

    // 中心标签
    g_center_label = lv_label_create(info_container);
    lv_label_set_text(g_center_label, "Center: (0, 0)");
    lv_obj_set_style_text_font(g_center_label, &lv_font_montserrat_14, 0);
    lv_obj_align_to(g_center_label, g_position_label, LV_ALIGN_OUT_BOTTOM_LEFT, 0, 15);

    // 大小标签
    g_size_label = lv_label_create(info_container);
    lv_label_set_text(g_size_label, "Size: 0 x 0");
    lv_obj_set_style_text_font(g_size_label, &lv_font_montserrat_14, 0);
    lv_obj_align_to(g_size_label, g_center_label, LV_ALIGN_OUT_BOTTOM_LEFT, 0, 15);

    // 创建显示在 knob 上的值标签
    g_lbl_sli_val = lv_label_create(screen);
    lv_obj_set_style_text_font(g_lbl_sli_val, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_color(g_lbl_sli_val, lv_color_hex(0x000000), 0);  // 黑色文字
    lv_label_set_text(g_lbl_sli_val, "10");

    // 初始化显示
    update_labels();
}

// 获取 slider knob 的位置信息（保留用于控制台打印）
void get_slider_knob_position()
{
    if (g_slider == nullptr) return;

    lv_slider_t * slider = (lv_slider_t *)g_slider;
    lv_area_t knob_area = slider->right_knob_area;

    int32_t knob_x1 = knob_area.x1;
    int32_t knob_y1 = knob_area.y1;
    int32_t knob_x2 = knob_area.x2;
    int32_t knob_y2 = knob_area.y2;
    int32_t knob_center_x = (knob_x1 + knob_x2) / 2;
    int32_t knob_center_y = (knob_y1 + knob_y2) / 2;
    int32_t knob_width = knob_x2 - knob_x1 + 1;
    int32_t knob_height = knob_y2 - knob_y1 + 1;

    printf("Knob position: (%d, %d) to (%d, %d)\n", knob_x1, knob_y1, knob_x2, knob_y2);
    printf("Knob center: (%d, %d)\n", knob_center_x, knob_center_y);
    printf("Knob size: %d x %d\n\n", knob_width, knob_height);
}
