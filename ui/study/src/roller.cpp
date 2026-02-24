#include "roller.h"

static lv_obj_t * g_roller1 = nullptr;

void roller_test(lv_obj_t * sreen)
{
    g_roller1 = lv_roller_create(sreen);
    lv_obj_set_size(g_roller1, LV_PCT(50), LV_PCT(30));
    lv_obj_center(g_roller1);
}
