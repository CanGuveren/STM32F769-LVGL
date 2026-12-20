/**
 * @file speedometer_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "speedometer_gen.h"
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

lv_obj_t * speedometer_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_MOTORCYCLE_PROJECT_CHECK_COMPILE_TARGET(LVGL_MOTORCYCLE_PROJECT_TARGET_ALL)
    if (lvgl_motorcycle_project_check_target(LVGL_MOTORCYCLE_PROJECT_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "speedometer_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, lv_pct(100));
        lv_obj_set_style_bg_color(lv_obj_0, lv_color_hex(0x000000), 0);
        lv_obj_set_style_bg_opa(lv_obj_0, (255 * 100 / 100), 0);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);

        lv_obj_t * lv_image_0 = lv_image_create(lv_obj_0);
        lv_image_set_src(lv_image_0, speedometer);
        lv_obj_set_width(lv_image_0, 380);
        lv_obj_set_height(lv_image_0, 380);
        lv_obj_set_align(lv_image_0, LV_ALIGN_CENTER);

        lv_obj_t * lv_image_1 = lv_image_create(lv_obj_0);
        lv_image_set_src(lv_image_1, left_bezel);
        lv_obj_set_width(lv_image_1, 229);
        lv_obj_set_height(lv_image_1, 287);
        lv_obj_set_align(lv_image_1, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_image_1, 3);
        lv_obj_set_y(lv_image_1, 91);

        lv_obj_t * leftPanel_0 = leftPanel_create(lv_obj_0);
        lv_obj_set_align(leftPanel_0, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(leftPanel_0, 3);
        lv_obj_set_y(leftPanel_0, 91);
        lv_obj_set_width(leftPanel_0, 210);
        lv_obj_set_height(leftPanel_0, 294);

        lv_obj_t * lv_image_2 = lv_image_create(lv_obj_0);
        lv_image_set_src(lv_image_2, right_bezel);
        lv_obj_set_width(lv_image_2, 229);
        lv_obj_set_height(lv_image_2, 287);
        lv_obj_set_align(lv_image_2, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_image_2, 568);
        lv_obj_set_y(lv_image_2, 91);

        lv_obj_t * totalMenu_0 = totalMenu_create(lv_obj_0);
        lv_obj_set_align(totalMenu_0, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(totalMenu_0, 590);
        lv_obj_set_y(totalMenu_0, 89);
        lv_obj_set_width(totalMenu_0, 210);
        lv_obj_set_height(totalMenu_0, 294);

        lv_obj_t * tripMenu_0 = tripMenu_create(lv_obj_0);
        lv_obj_set_align(tripMenu_0, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(tripMenu_0, 590);
        lv_obj_set_y(tripMenu_0, 89);
        lv_obj_set_width(tripMenu_0, 210);
        lv_obj_set_height(tripMenu_0, 294);

        lv_obj_t * speedText = lv_label_create(lv_obj_0);
        lv_obj_set_name(speedText, "speedText");
        lv_label_set_text(speedText, "100");
        lv_obj_set_style_text_font(speedText, font_92, 0);
        lv_obj_set_style_text_color(speedText, lv_color_hex(0xffffff), 0);
        lv_obj_set_align(speedText, LV_ALIGN_CENTER);
        lv_obj_set_y(speedText, -28);

        lv_obj_t * speedUnitText = lv_label_create(lv_obj_0);
        lv_obj_set_name(speedUnitText, "speedUnitText");
        lv_label_set_text(speedUnitText, "km/h");
        lv_obj_set_style_text_font(speedUnitText, font_16, 0);
        lv_obj_set_style_text_color(speedUnitText, lv_color_hex(0xffffff), 0);
        lv_obj_set_align(speedUnitText, LV_ALIGN_CENTER);
        lv_obj_set_y(speedUnitText, 18);

        lv_obj_t * gearText = lv_label_create(lv_obj_0);
        lv_obj_set_name(gearText, "gearText");
        lv_label_set_text(gearText, "N");
        lv_obj_set_style_text_font(gearText, font_60, 0);
        lv_obj_set_style_text_color(gearText, lv_color_hex(0x55ff3f), 0);
        lv_obj_set_align(gearText, LV_ALIGN_CENTER);
        lv_obj_set_y(gearText, 60);

        lv_obj_t * temperatureText = lv_label_create(lv_obj_0);
        lv_obj_set_name(temperatureText, "temperatureText");
        lv_label_set_text(temperatureText, "24°C");
        lv_obj_set_style_text_font(temperatureText, font_38, 0);
        lv_obj_set_style_text_color(temperatureText, lv_color_hex(0xffffff), 0);
        lv_obj_set_align(temperatureText, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_x(temperatureText, 20);
        lv_obj_set_y(temperatureText, 2);

        lv_obj_t * clockText = lv_label_create(lv_obj_0);
        lv_obj_set_name(clockText, "clockText");
        lv_label_set_text(clockText, "19:05");
        lv_obj_set_style_text_font(clockText, font_38, 0);
        lv_obj_set_style_text_color(clockText, lv_color_hex(0xffffff), 0);
        lv_obj_set_align(clockText, LV_ALIGN_BOTTOM_RIGHT);
        lv_obj_set_x(clockText, -20);
        lv_obj_set_y(clockText, 2);

        lv_obj_t * turnLeftIcon = lv_image_create(lv_obj_0);
        lv_obj_set_name(turnLeftIcon, "turnLeftIcon");
        lv_image_set_src(turnLeftIcon, tt_turn_left);
        lv_obj_set_align(turnLeftIcon, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(turnLeftIcon, 30);
        lv_obj_set_y(turnLeftIcon, 10);

        lv_obj_t * turnRightIcon = lv_image_create(lv_obj_0);
        lv_obj_set_name(turnRightIcon, "turnRightIcon");
        lv_image_set_src(turnRightIcon, tt_turn_right);
        lv_obj_set_align(turnRightIcon, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(turnRightIcon, 730);
        lv_obj_set_y(turnRightIcon, 10);

        lv_obj_t * telltaleBar_0 = telltaleBar_create(lv_obj_0);
        lv_obj_set_align(telltaleBar_0, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(telltaleBar_0, 160);
        lv_obj_set_y(telltaleBar_0, 430);

        lv_obj_t * telltaleDividerLeft = lv_image_create(lv_obj_0);
        lv_obj_set_name(telltaleDividerLeft, "telltaleDividerLeft");
        lv_image_set_src(telltaleDividerLeft, telltale_divider);
        lv_obj_set_align(telltaleDividerLeft, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(telltaleDividerLeft, 137);
        lv_obj_set_y(telltaleDividerLeft, 430);

        lv_obj_t * telltaleDividerRight = lv_image_create(lv_obj_0);
        lv_obj_set_name(telltaleDividerRight, "telltaleDividerRight");
        lv_image_set_src(telltaleDividerRight, telltale_divider);
        lv_obj_set_align(telltaleDividerRight, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(telltaleDividerRight, 667);
        lv_obj_set_y(telltaleDividerRight, 430);

        lv_obj_t * needle_obj = lv_image_create(lv_obj_0);
        lv_obj_set_name(needle_obj, "needle_obj");
        lv_image_set_src(needle_obj, needle);
        lv_obj_set_width(needle_obj, 190);
        lv_obj_set_height(needle_obj, 9);
        lv_obj_set_align(needle_obj, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(needle_obj, 210);
        lv_obj_set_y(needle_obj, 235);
        lv_image_set_pivot_x(needle_obj, 189);
        lv_image_set_pivot_y(needle_obj, 4);
        lv_image_set_rotation(needle_obj, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

