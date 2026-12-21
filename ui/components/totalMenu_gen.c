/**
 * @file totalMenu_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "totalMenu_gen.h"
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

lv_obj_t * totalMenu_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_MOTORCYCLE_PROJECT_CHECK_COMPILE_TARGET(LVGL_MOTORCYCLE_PROJECT_TARGET_ALL)
    if (lvgl_motorcycle_project_check_target(LVGL_MOTORCYCLE_PROJECT_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "totalMenu_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, lv_pct(100));
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_set_style_bg_opa(lv_obj_0, 0, 0);
        lv_obj_set_style_border_width(lv_obj_0, 0, 0);
        lv_obj_set_style_radius(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);

        lv_obj_t * totalMenuBox = lv_obj_create(lv_obj_0);
        lv_obj_set_name(totalMenuBox, "totalMenuBox");
        lv_obj_set_width(totalMenuBox, 210);
        lv_obj_set_height(totalMenuBox, 294);
        lv_obj_set_align(totalMenuBox, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(totalMenuBox, 0);
        lv_obj_set_y(totalMenuBox, 0);
        lv_obj_set_scrollable(totalMenuBox, false);
        lv_obj_set_style_bg_opa(totalMenuBox, (255 * 0 / 100), 0);
        lv_obj_set_style_bg_color(totalMenuBox, lv_color_hex(0x000000), 0);
        lv_obj_set_style_border_width(totalMenuBox, 0, 0);
        lv_obj_set_style_radius(totalMenuBox, 0, 0);
        lv_obj_set_style_pad_all(totalMenuBox, 0, 0);
        lv_obj_t * totalMenuText = lv_label_create(totalMenuBox);
        lv_obj_set_name(totalMenuText, "totalMenuText");
        lv_label_set_text(totalMenuText, "Total");
        lv_obj_set_style_text_font(totalMenuText, font_24, 0);
        lv_obj_set_style_text_color(totalMenuText, lv_color_hex(0xffffff), 0);
        lv_obj_set_align(totalMenuText, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(totalMenuText, 20);
        lv_obj_set_y(totalMenuText, 16);

        lv_obj_t * totalMenuDot1 = lv_obj_create(totalMenuBox);
        lv_obj_set_name(totalMenuDot1, "totalMenuDot1");
        lv_obj_set_width(totalMenuDot1, 8);
        lv_obj_set_height(totalMenuDot1, 8);
        lv_obj_set_align(totalMenuDot1, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(totalMenuDot1, 141);
        lv_obj_set_y(totalMenuDot1, 21);
        lv_obj_set_style_radius(totalMenuDot1, 4, 0);
        lv_obj_set_style_bg_color(totalMenuDot1, lv_color_hex(0xffc400), 0);
        lv_obj_set_style_bg_opa(totalMenuDot1, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(totalMenuDot1, 0, 0);

        lv_obj_t * totalMenuDot2 = lv_obj_create(totalMenuBox);
        lv_obj_set_name(totalMenuDot2, "totalMenuDot2");
        lv_obj_set_width(totalMenuDot2, 8);
        lv_obj_set_height(totalMenuDot2, 8);
        lv_obj_set_align(totalMenuDot2, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(totalMenuDot2, 155);
        lv_obj_set_y(totalMenuDot2, 21);
        lv_obj_set_style_radius(totalMenuDot2, 4, 0);
        lv_obj_set_style_bg_color(totalMenuDot2, lv_color_hex(0x5e6773), 0);
        lv_obj_set_style_bg_opa(totalMenuDot2, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(totalMenuDot2, 0, 0);

        lv_obj_t * totalMenuDot3 = lv_obj_create(totalMenuBox);
        lv_obj_set_name(totalMenuDot3, "totalMenuDot3");
        lv_obj_set_width(totalMenuDot3, 8);
        lv_obj_set_height(totalMenuDot3, 8);
        lv_obj_set_align(totalMenuDot3, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(totalMenuDot3, 169);
        lv_obj_set_y(totalMenuDot3, 21);
        lv_obj_set_style_radius(totalMenuDot3, 4, 0);
        lv_obj_set_style_bg_color(totalMenuDot3, lv_color_hex(0x5e6773), 0);
        lv_obj_set_style_bg_opa(totalMenuDot3, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(totalMenuDot3, 0, 0);

        lv_obj_t * totalMenuDot4 = lv_obj_create(totalMenuBox);
        lv_obj_set_name(totalMenuDot4, "totalMenuDot4");
        lv_obj_set_width(totalMenuDot4, 8);
        lv_obj_set_height(totalMenuDot4, 8);
        lv_obj_set_align(totalMenuDot4, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(totalMenuDot4, 183);
        lv_obj_set_y(totalMenuDot4, 21);
        lv_obj_set_style_radius(totalMenuDot4, 4, 0);
        lv_obj_set_style_bg_color(totalMenuDot4, lv_color_hex(0x5e6773), 0);
        lv_obj_set_style_bg_opa(totalMenuDot4, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(totalMenuDot4, 0, 0);

        lv_obj_t * bezelDivider1 = lv_image_create(totalMenuBox);
        lv_obj_set_name(bezelDivider1, "bezelDivider1");
        lv_image_set_src(bezelDivider1, bezel_divider);
        lv_obj_set_width(bezelDivider1, 148);
        lv_obj_set_height(bezelDivider1, 2);
        lv_obj_set_align(bezelDivider1, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(bezelDivider1, 18);
        lv_obj_set_y(bezelDivider1, 48     );

        lv_obj_t * totalKmText = lv_label_create(totalMenuBox);
        lv_obj_set_name(totalKmText, "totalKmText");
        lv_label_set_text(totalKmText, "123.4");
        lv_obj_set_style_text_font(totalKmText, font_38, 0);
        lv_obj_set_style_text_color(totalKmText, lv_color_hex(0xffffff), 0);
        lv_obj_set_align(totalKmText, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(totalKmText, 20);
        lv_obj_set_y(totalKmText, 68);

        lv_obj_t * totalKmUnit = lv_label_create(totalMenuBox);
        lv_obj_set_name(totalKmUnit, "totalKmUnit");
        lv_label_set_text(totalKmUnit, "km");
        lv_obj_set_style_text_font(totalKmUnit, font_16, 0);
        lv_obj_set_style_text_color(totalKmUnit, lv_color_hex(0xb9c2ce), 0);
        lv_obj_set_align(totalKmUnit, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(totalKmUnit, 125);
        lv_obj_set_y(totalKmUnit, 80);

        lv_obj_t * bezelDivier2 = lv_image_create(totalMenuBox);
        lv_obj_set_name(bezelDivier2, "bezelDivier2");
        lv_image_set_src(bezelDivier2, bezel_divider);
        lv_obj_set_width(bezelDivier2, 148);
        lv_obj_set_height(bezelDivier2, 2);
        lv_obj_set_align(bezelDivier2, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(bezelDivier2, 18);
        lv_obj_set_y(bezelDivier2, 112);

        lv_obj_t * totalAvgFuelTitle = lv_label_create(totalMenuBox);
        lv_obj_set_name(totalAvgFuelTitle, "totalAvgFuelTitle");
        lv_label_set_text(totalAvgFuelTitle, "AVG FUEL");
        lv_obj_set_style_text_font(totalAvgFuelTitle, font_16, 0);
        lv_obj_set_style_text_color(totalAvgFuelTitle, lv_color_hex(0xb6c0cc), 0);
        lv_obj_set_align(totalAvgFuelTitle, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(totalAvgFuelTitle, 60);
        lv_obj_set_y(totalAvgFuelTitle, 118);

        lv_obj_t * totalAvgFuelValue = lv_label_create(totalMenuBox);
        lv_obj_set_name(totalAvgFuelValue, "totalAvgFuelValue");
        lv_label_set_text(totalAvgFuelValue, "5.8");
        lv_obj_set_style_text_font(totalAvgFuelValue, font_24, 0);
        lv_obj_set_style_text_color(totalAvgFuelValue, lv_color_hex(0xffffff), 0);
        lv_obj_set_align(totalAvgFuelValue, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(totalAvgFuelValue, 60);
        lv_obj_set_y(totalAvgFuelValue, 140);

        lv_obj_t * totalAvgFuelUnit = lv_label_create(totalMenuBox);
        lv_obj_set_name(totalAvgFuelUnit, "totalAvgFuelUnit");
        lv_label_set_text(totalAvgFuelUnit, "L/100km");
        lv_obj_set_style_text_font(totalAvgFuelUnit, font_16, 0);
        lv_obj_set_style_text_color(totalAvgFuelUnit, lv_color_hex(0xb9c2ce), 0);
        lv_obj_set_align(totalAvgFuelUnit, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(totalAvgFuelUnit, 110);
        lv_obj_set_y(totalAvgFuelUnit, 146);

        lv_obj_t * bezelDivier3 = lv_image_create(totalMenuBox);
        lv_obj_set_name(bezelDivier3, "bezelDivier3");
        lv_image_set_src(bezelDivier3, bezel_divider);
        lv_obj_set_width(bezelDivier3, 148);
        lv_obj_set_height(bezelDivier3, 2);
        lv_obj_set_align(bezelDivier3, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(bezelDivier3, 18);
        lv_obj_set_y(bezelDivier3, 180);

        lv_obj_t * totalRideTimeTitle = lv_label_create(totalMenuBox);
        lv_obj_set_name(totalRideTimeTitle, "totalRideTimeTitle");
        lv_label_set_text(totalRideTimeTitle, "RIDE TIME");
        lv_obj_set_style_text_font(totalRideTimeTitle, font_16, 0);
        lv_obj_set_style_text_color(totalRideTimeTitle, lv_color_hex(0xb6c0cc), 0);
        lv_obj_set_align(totalRideTimeTitle, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(totalRideTimeTitle, 60);
        lv_obj_set_y(totalRideTimeTitle, 187);

        lv_obj_t * totalRideTimeValue = lv_label_create(totalMenuBox);
        lv_obj_set_name(totalRideTimeValue, "totalRideTimeValue");
        lv_label_set_text(totalRideTimeValue, "1:34");
        lv_obj_set_style_text_font(totalRideTimeValue, font_24, 0);
        lv_obj_set_style_text_color(totalRideTimeValue, lv_color_hex(0xffffff), 0);
        lv_obj_set_align(totalRideTimeValue, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(totalRideTimeValue, 60);
        lv_obj_set_y(totalRideTimeValue, 208);

        lv_obj_t * totalRideTimeUnit = lv_label_create(totalMenuBox);
        lv_obj_set_name(totalRideTimeUnit, "totalRideTimeUnit");
        lv_label_set_text(totalRideTimeUnit, "h");
        lv_obj_set_style_text_font(totalRideTimeUnit, font_16, 0);
        lv_obj_set_style_text_color(totalRideTimeUnit, lv_color_hex(0xb9c2ce), 0);
        lv_obj_set_align(totalRideTimeUnit, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(totalRideTimeUnit, 125);
        lv_obj_set_y(totalRideTimeUnit, 214);

        lv_obj_t * bezelDivier4 = lv_image_create(totalMenuBox);
        lv_obj_set_name(bezelDivier4, "bezelDivier4");
        lv_image_set_src(bezelDivier4, bezel_divider);
        lv_obj_set_width(bezelDivier4, 148);
        lv_obj_set_height(bezelDivier4, 2);
        lv_obj_set_align(bezelDivier4, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(bezelDivier4, 18);
        lv_obj_set_y(bezelDivier4, 244);

        lv_obj_t * totalSwitchHint = lv_label_create(totalMenuBox);
        lv_obj_set_name(totalSwitchHint, "totalSwitchHint");
        lv_label_set_text(totalSwitchHint, "to switch");
        lv_obj_set_style_text_font(totalSwitchHint, font_16, 0);
        lv_obj_set_style_text_color(totalSwitchHint, lv_color_hex(0xb6c0cc), 0);
        lv_obj_set_align(totalSwitchHint, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(totalSwitchHint, 70);
        lv_obj_set_y(totalSwitchHint, 256);

        lv_obj_t * totalAvgFuelIcon = lv_image_create(totalMenuBox);
        lv_obj_set_name(totalAvgFuelIcon, "totalAvgFuelIcon");
        lv_image_set_src(totalAvgFuelIcon, avg_fuel_icon);
        lv_obj_set_align(totalAvgFuelIcon, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(totalAvgFuelIcon, 20);
        lv_obj_set_y(totalAvgFuelIcon, 126);

        lv_obj_t * totalRideTimeIcon = lv_image_create(totalMenuBox);
        lv_obj_set_name(totalRideTimeIcon, "totalRideTimeIcon");
        lv_image_set_src(totalRideTimeIcon, ride_time_icon);
        lv_obj_set_align(totalRideTimeIcon, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(totalRideTimeIcon, 20);
        lv_obj_set_y(totalRideTimeIcon, 192);

        lv_obj_t * totalRightArrowIcon = lv_image_create(totalMenuBox);
        lv_obj_set_name(totalRightArrowIcon, "totalRightArrowIcon");
        lv_image_set_src(totalRightArrowIcon, right_arrow_icon);
        lv_obj_set_align(totalRightArrowIcon, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(totalRightArrowIcon, 44);
        lv_obj_set_y(totalRightArrowIcon, 257);

        lv_obj_t * totalLeftArrowIcon = lv_image_create(totalMenuBox);
        lv_obj_set_name(totalLeftArrowIcon, "totalLeftArrowIcon");
        lv_image_set_src(totalLeftArrowIcon, left_arrow_icon);
        lv_obj_set_align(totalLeftArrowIcon, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(totalLeftArrowIcon, 153);
        lv_obj_set_y(totalLeftArrowIcon, 257);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

