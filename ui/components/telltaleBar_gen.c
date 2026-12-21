/**
 * @file telltaleBar_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "telltaleBar_gen.h"
#include "../lvgl_motorcycle_project.h"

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

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * telltaleBar_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_MOTORCYCLE_PROJECT_CHECK_COMPILE_TARGET(LVGL_MOTORCYCLE_PROJECT_TARGET_ALL)
    if (lvgl_motorcycle_project_check_target(LVGL_MOTORCYCLE_PROJECT_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "telltaleBar_#");
        lv_obj_set_width(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_set_style_bg_opa(lv_obj_0, 0, 0);
        lv_obj_set_style_border_width(lv_obj_0, 0, 0);
        lv_obj_set_style_radius(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_column(lv_obj_0, 15, 0);

        lv_obj_t * ttHighBeam = lv_image_create(lv_obj_0);
        lv_obj_set_name(ttHighBeam, "ttHighBeam");
        lv_image_set_src(ttHighBeam, tt_high_beam);

        lv_obj_t * ttPositionLamp = lv_image_create(lv_obj_0);
        lv_obj_set_name(ttPositionLamp, "ttPositionLamp");
        lv_image_set_src(ttPositionLamp, tt_position_lamp);

        lv_obj_t * ttLowBeam = lv_image_create(lv_obj_0);
        lv_obj_set_name(ttLowBeam, "ttLowBeam");
        lv_image_set_src(ttLowBeam, tt_low_beam);

        lv_obj_t * ttFogBeam = lv_image_create(lv_obj_0);
        lv_obj_set_name(ttFogBeam, "ttFogBeam");
        lv_image_set_src(ttFogBeam, tt_fog_beam);

        lv_obj_t * ttHazard = lv_image_create(lv_obj_0);
        lv_obj_set_name(ttHazard, "ttHazard");
        lv_image_set_src(ttHazard, tt_hazard);

        lv_obj_t * ttTpms = lv_image_create(lv_obj_0);
        lv_obj_set_name(ttTpms, "ttTpms");
        lv_image_set_src(ttTpms, tt_tpms);

        lv_obj_t * ttOil = lv_image_create(lv_obj_0);
        lv_obj_set_name(ttOil, "ttOil");
        lv_image_set_src(ttOil, tt_oil);

        lv_obj_t * ttEngine = lv_image_create(lv_obj_0);
        lv_obj_set_name(ttEngine, "ttEngine");
        lv_image_set_src(ttEngine, tt_engine);

        lv_obj_t * ttAbs = lv_image_create(lv_obj_0);
        lv_obj_set_name(ttAbs, "ttAbs");
        lv_image_set_src(ttAbs, tt_abs);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

