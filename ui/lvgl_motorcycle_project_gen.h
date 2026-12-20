/**
 * @file lvgl_motorcycle_project_gen.h
 */

#ifndef LVGL_PRO_LVGL_MOTORCYCLE_PROJECT_GEN_H
#define LVGL_PRO_LVGL_MOTORCYCLE_PROJECT_GEN_H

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

void lvgl_motorcycle_project_set_target(uint32_t target);
uint32_t lvgl_motorcycle_project_get_target(void);
bool lvgl_motorcycle_project_check_target(uint32_t target);

/*********************
 *      DEFINES
 *********************/

#define LVGL_MOTORCYCLE_PROJECT_TARGET_UNDEFINED  (0 << 1)
#define LVGL_MOTORCYCLE_PROJECT_TARGET_TARGET1    (1 << 1)
#define LVGL_MOTORCYCLE_PROJECT_TARGET_ALL        0x0FFFFFFF

/* By default compile for all targets, allowing to switch to any targets at runtime */
#ifndef LVGL_MOTORCYCLE_PROJECT_COMPILE_TARGET
#define LVGL_MOTORCYCLE_PROJECT_COMPILE_TARGET LVGL_MOTORCYCLE_PROJECT_TARGET_ALL
#endif

#define LVGL_MOTORCYCLE_PROJECT_CHECK_COMPILE_TARGET(target) (LVGL_MOTORCYCLE_PROJECT_COMPILE_TARGET & (target) ? 1 : 0)

#ifndef LV_XML_EVAL_STRING_BUF_SIZE
    #define LV_XML_EVAL_STRING_BUF_SIZE 256
#endif

/**
 * Animation path of a style transition with a `bezier(…)` easing. The control
 * points come from the transition descriptor's `user_data`, as a transition
 * descriptor cannot store animation parameters itself.
 */
static inline int32_t lvgl_motorcycle_project_style_transition_bezier_path_helper(const lv_anim_t * a)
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
extern lv_font_t * font_13;
extern lv_font_t * font_16;
extern lv_font_t * font_24;
extern lv_font_t * font_38;
extern lv_font_t * font_60;
extern lv_font_t * font_92;


/*----------------
 * Images
 *----------------*/

/* Targets: any */
extern const void * speedometer;
extern const void * needle;
extern const void * left_bezel;
extern const void * right_bezel;
extern const void * bezel_divider;
extern const void * avg_fuel_icon;
extern const void * coolant_temp;
extern const void * battery_icon;
extern const void * fuel_bar;
extern const void * ride_time_icon;
extern const void * right_arrow_icon;
extern const void * left_arrow_icon;
extern const void * tt_high_beam;
extern const void * tt_position_lamp;
extern const void * tt_low_beam;
extern const void * tt_fog_beam;
extern const void * tt_hazard;
extern const void * tt_tpms;
extern const void * tt_oil;
extern const void * tt_engine;
extern const void * tt_abs;
extern const void * tt_turn_left;
extern const void * tt_turn_right;
extern const void * telltale_divider;

/*----------------
 * Subjects
 *----------------*/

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

void lvgl_motorcycle_project_init_gen(const char * asset_path);

/**********************
 *      MACROS
 **********************/

/**********************
 *   POST INCLUDES
 **********************/

/*Include all the widgets, components and screens of this library*/
#include "components/leftPanel_gen.h"
#include "components/telltaleBar_gen.h"
#include "components/totalMenu_gen.h"
#include "components/tripMenu_gen.h"
#include "screens/speedometer_gen.h"

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_LVGL_MOTORCYCLE_PROJECT_GEN_H*/