/**
 * @file cluster_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "cluster_gen.h"
#include "../lvgl_cluster_ui.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static void cluster_lv_image_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void cluster_lv_image_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void cluster_lv_image_3_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void cluster_lv_image_4_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void cluster_lv_image_5_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void cluster_lv_image_6_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void cluster_lv_image_7_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void cluster_lv_image_8_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void cluster_lv_image_9_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void cluster_lv_image_10_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void cluster_needle_rotation_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * cluster_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_CLUSTER_UI_CHECK_COMPILE_TARGET(LVGL_CLUSTER_UI_TARGET_ALL)
    if (lvgl_cluster_ui_check_target(LVGL_CLUSTER_UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "cluster_#");

        lv_obj_t * speed_value = lv_label_create(lv_obj_0);
        lv_obj_set_name(speed_value, "speed_value");
        lv_label_bind_text(speed_value, subject_speed, NULL);
        lv_obj_set_align(speed_value, LV_ALIGN_CENTER);
        lv_obj_set_x(speed_value, -230);
        lv_obj_set_y(speed_value, 0);
        lv_obj_set_style_text_font(speed_value, font_speed_96, 0);
        lv_obj_set_style_text_color(speed_value, lv_color_hex(0x000000), 0);

        lv_obj_t * speed_unit = lv_label_create(lv_obj_0);
        lv_obj_set_name(speed_unit, "speed_unit");
        lv_label_set_text(speed_unit, "km/h");
        lv_obj_set_align(speed_unit, LV_ALIGN_CENTER);
        lv_obj_set_x(speed_unit, -230);
        lv_obj_set_y(speed_unit, 70);
        lv_obj_set_style_text_font(speed_unit, font_unit_24, 0);
        lv_obj_set_style_text_color(speed_unit, lv_color_hex(0x000000), 0);

        lv_obj_t * lv_image_0 = lv_image_create(lv_obj_0);
        lv_image_set_src(lv_image_0, fuel_group);
        lv_obj_set_align(lv_image_0, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_image_0, 10);
        lv_obj_set_y(lv_image_0, 10);

        lv_obj_t * lv_image_1 = lv_image_create(lv_obj_0);
        lv_image_set_src(lv_image_1, fuel_fill);
        lv_obj_set_align(lv_image_1, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_image_1, 69);
        lv_obj_set_y(lv_image_1, 23);
        lv_subject_add_observer_obj(subject_fuel_level, cluster_lv_image_1_hidden_binding_cb, lv_image_1, NULL);

        lv_obj_t * lv_image_2 = lv_image_create(lv_obj_0);
        lv_image_set_src(lv_image_2, fuel_fill);
        lv_obj_set_align(lv_image_2, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_image_2, 89);
        lv_obj_set_y(lv_image_2, 23);
        lv_subject_add_observer_obj(subject_fuel_level, cluster_lv_image_2_hidden_binding_cb, lv_image_2, NULL);

        lv_obj_t * lv_image_3 = lv_image_create(lv_obj_0);
        lv_image_set_src(lv_image_3, fuel_fill);
        lv_obj_set_align(lv_image_3, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_image_3, 109);
        lv_obj_set_y(lv_image_3, 23);
        lv_subject_add_observer_obj(subject_fuel_level, cluster_lv_image_3_hidden_binding_cb, lv_image_3, NULL);

        lv_obj_t * lv_image_4 = lv_image_create(lv_obj_0);
        lv_image_set_src(lv_image_4, fuel_fill);
        lv_obj_set_align(lv_image_4, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_image_4, 129);
        lv_obj_set_y(lv_image_4, 23);
        lv_subject_add_observer_obj(subject_fuel_level, cluster_lv_image_4_hidden_binding_cb, lv_image_4, NULL);

        lv_obj_t * lv_image_5 = lv_image_create(lv_obj_0);
        lv_image_set_src(lv_image_5, fuel_fill);
        lv_obj_set_align(lv_image_5, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_image_5, 149);
        lv_obj_set_y(lv_image_5, 23);
        lv_subject_add_observer_obj(subject_fuel_level, cluster_lv_image_5_hidden_binding_cb, lv_image_5, NULL);

        lv_obj_t * lv_image_6 = lv_image_create(lv_obj_0);
        lv_image_set_src(lv_image_6, fuel_fill);
        lv_obj_set_align(lv_image_6, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_image_6, 169);
        lv_obj_set_y(lv_image_6, 23);
        lv_subject_add_observer_obj(subject_fuel_level, cluster_lv_image_6_hidden_binding_cb, lv_image_6, NULL);

        lv_obj_t * lv_image_7 = lv_image_create(lv_obj_0);
        lv_image_set_src(lv_image_7, fuel_fill);
        lv_obj_set_align(lv_image_7, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_image_7, 189);
        lv_obj_set_y(lv_image_7, 23);
        lv_subject_add_observer_obj(subject_fuel_level, cluster_lv_image_7_hidden_binding_cb, lv_image_7, NULL);

        lv_obj_t * lv_image_8 = lv_image_create(lv_obj_0);
        lv_image_set_src(lv_image_8, fuel_fill);
        lv_obj_set_align(lv_image_8, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_image_8, 209);
        lv_obj_set_y(lv_image_8, 23);
        lv_subject_add_observer_obj(subject_fuel_level, cluster_lv_image_8_hidden_binding_cb, lv_image_8, NULL);

        lv_obj_t * lv_image_9 = lv_image_create(lv_obj_0);
        lv_image_set_src(lv_image_9, fuel_fill);
        lv_obj_set_align(lv_image_9, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_image_9, 229);
        lv_obj_set_y(lv_image_9, 23);
        lv_subject_add_observer_obj(subject_fuel_level, cluster_lv_image_9_hidden_binding_cb, lv_image_9, NULL);

        lv_obj_t * lv_image_10 = lv_image_create(lv_obj_0);
        lv_image_set_src(lv_image_10, fuel_fill);
        lv_obj_set_align(lv_image_10, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_image_10, 249);
        lv_obj_set_y(lv_image_10, 23);
        lv_subject_add_observer_obj(subject_fuel_level, cluster_lv_image_10_hidden_binding_cb, lv_image_10, NULL);

        lv_obj_t * lv_image_11 = lv_image_create(lv_obj_0);
        lv_image_set_src(lv_image_11, power_gauge);
        lv_obj_set_align(lv_image_11, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_image_11, 328);
        lv_obj_set_y(lv_image_11, 4);

        lv_obj_t * needle = lv_image_create(lv_obj_0);
        lv_obj_set_name(needle, "needle");
        lv_image_set_src(needle, needle_small);
        lv_obj_set_align(needle, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(needle, 559);
        lv_obj_set_y(needle, 240);
        lv_image_set_pivot_x(needle, lv_pct(50));
        lv_image_set_pivot_y(needle, 0);
        lv_subject_add_observer_obj(subject_needle_angle, cluster_needle_rotation_binding_cb, needle, NULL);
        lv_image_set_antialias(needle, true);

        lv_obj_t * lv_image_12 = lv_image_create(lv_obj_0);
        lv_image_set_src(lv_image_12, inner_group);
        lv_obj_set_align(lv_image_12, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_image_12, 460);
        lv_obj_set_y(lv_image_12, 136);

        lv_obj_t * gear_value = lv_label_create(lv_obj_0);
        lv_obj_set_name(gear_value, "gear_value");
        lv_label_bind_text(gear_value, subject_gear, NULL);
        lv_obj_set_align(gear_value, LV_ALIGN_CENTER);
        lv_obj_set_x(gear_value, 165);
        lv_obj_set_y(gear_value, 0);
        lv_obj_set_style_text_font(gear_value, font_gear_128, 0);
        lv_obj_set_style_text_color(gear_value, lv_color_hex(0x78AC60), 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void cluster_lv_image_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_fuel_level) < 1);
}

static void cluster_lv_image_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_fuel_level) < 2);
}

static void cluster_lv_image_3_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_fuel_level) < 3);
}

static void cluster_lv_image_4_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_fuel_level) < 4);
}

static void cluster_lv_image_5_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_fuel_level) < 5);
}

static void cluster_lv_image_6_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_fuel_level) < 6);
}

static void cluster_lv_image_7_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_fuel_level) < 7);
}

static void cluster_lv_image_8_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_fuel_level) < 8);
}

static void cluster_lv_image_9_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_fuel_level) < 9);
}

static void cluster_lv_image_10_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_fuel_level) < 10);
}

static void cluster_needle_rotation_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_image_set_rotation(obj, lv_subject_get_int(subject_needle_angle) * 10);
}

