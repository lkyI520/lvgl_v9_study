#include "./ui/study/inc/bar.h"

lv_obj_t * g_bar = nullptr;


void bar_test(lv_obj_t * parent)
{
    g_bar = lv_bar_create(parent);
    lv_obj_set_size(g_bar,  LV_PCT(50), LV_PCT(10));
    lv_obj_center(g_bar);
    lv_bar_set_range(g_bar, 0, 100);

}
