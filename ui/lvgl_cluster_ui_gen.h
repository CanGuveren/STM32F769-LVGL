/**
 * @file lvgl_cluster_ui_gen.h
 */

#ifndef LVGL_PRO_LVGL_CLUSTER_UI_GEN_H
#define LVGL_PRO_LVGL_CLUSTER_UI_GEN_H

#ifndef UI_SUBJECT_STRING_LENGTH
#define UI_SUBJECT_STRING_LENGTH 256
#endif

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif

#if defined(LV_USE_XML) && LV_USE_XML
    #include "lv_xml/lv_xml.h"
#endif



/* Prototypes for target functions, needed by responsive const definitions */

void lvgl_cluster_ui_set_target(uint32_t target);
uint32_t lvgl_cluster_ui_get_target(void);
bool lvgl_cluster_ui_check_target(uint32_t target);

/*********************
 *      DEFINES
 *********************/

#define LVGL_CLUSTER_UI_TARGET_UNDEFINED  (0 << 1)
#define LVGL_CLUSTER_UI_TARGET_TARGET1    (1 << 1)
#define LVGL_CLUSTER_UI_TARGET_ALL        0x0FFFFFFF

/* By default compile for all targets, allowing to switch to any targets at runtime */
#ifndef LVGL_CLUSTER_UI_COMPILE_TARGET
#define LVGL_CLUSTER_UI_COMPILE_TARGET LVGL_CLUSTER_UI_TARGET_ALL
#endif

#define LVGL_CLUSTER_UI_CHECK_COMPILE_TARGET(target) (LVGL_CLUSTER_UI_COMPILE_TARGET & (target) ? 1 : 0)

#ifndef LV_XML_EVAL_STRING_BUF_SIZE
    #define LV_XML_EVAL_STRING_BUF_SIZE 256
#endif

/**
 * Animation path of a style transition with a `bezier(…)` easing. The control
 * points come from the transition descriptor's `user_data`, as a transition
 * descriptor cannot store animation parameters itself.
 */
static inline int32_t lvgl_cluster_ui_style_transition_bezier_path_helper(const lv_anim_t * a)
{
    const lv_anim_bezier3_para_t * para = (const lv_anim_bezier3_para_t *)lv_anim_get_user_data(a);
    if(para == NULL) return lv_anim_path_linear(a);

    lv_anim_t a_tmp = *a;
    lv_anim_set_bezier3_param(&a_tmp, para->x1, para->y1, para->x2, para->y2);
    return lv_anim_path_custom_bezier3(&a_tmp);
}

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL VARIABLES
 **********************/

/*-------------------
 * Permanent screens
 *------------------*/

/*----------------
 * Global styles
 *----------------*/

/*----------------
 * Fonts
 *----------------*/

/* Targets: any */
extern lv_font_t * font_speed_96;
extern lv_font_t * font_unit_24;
extern lv_font_t * font_gear_128;


/*----------------
 * Images
 *----------------*/

/* Targets: any */
extern const void * power_gauge;
extern const void * needle_small;
extern const void * inner_group;
extern const void * fuel_group;
extern const void * fuel_fill;

/*----------------
 * Subjects
 *----------------*/

extern lv_subject_t * subject_needle_angle;
extern lv_subject_t * subject_fuel_level;
extern lv_subject_t * subject_speed;
extern lv_subject_t * subject_gear;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/*----------------
 * Event Callbacks
 *----------------*/

/*----------------
 * Easing Callbacks
 *----------------*/

/**
 * Initialize the component library
 */

void lvgl_cluster_ui_init_gen(const char * asset_path);

/**********************
 *      MACROS
 **********************/

/**********************
 *   POST INCLUDES
 **********************/

/*Include all the widgets, components and screens of this library*/
#include "screens/cluster_gen.h"

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_LVGL_CLUSTER_UI_GEN_H*/