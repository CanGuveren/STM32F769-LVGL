/**
 * @file tripMenu_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "tripMenu_gen.h"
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

lv_obj_t * tripMenu_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_MOTORCYCLE_PROJECT_CHECK_COMPILE_TARGET(LVGL_MOTORCYCLE_PROJECT_TARGET_ALL)
    if (lvgl_motorcycle_project_check_target(LVGL_MOTORCYCLE_PROJECT_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "tripMenu_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, lv_pct(100));
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_set_style_bg_opa(lv_obj_0, 0, 0);
        lv_obj_set_style_border_width(lv_obj_0, 0, 0);
        lv_obj_set_style_radius(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);

        lv_obj_t * tripMenuBox = lv_obj_create(lv_obj_0);
        lv_obj_set_name(tripMenuBox, "tripMenuBox");
        lv_obj_set_width(tripMenuBox, 210);
        lv_obj_set_height(tripMenuBox, 294);
        lv_obj_set_align(tripMenuBox, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(tripMenuBox, 0);
        lv_obj_set_y(tripMenuBox, 0);
        lv_obj_set_scrollable(tripMenuBox, false);
        lv_obj_set_style_bg_opa(tripMenuBox, (255 * 0 / 100), 0);
        lv_obj_set_style_bg_color(tripMenuBox, lv_color_hex(0x000000), 0);
        lv_obj_set_style_border_width(tripMenuBox, 0, 0);
        lv_obj_set_style_radius(tripMenuBox, 0, 0);
        lv_obj_set_style_pad_all(tripMenuBox, 0, 0);
        lv_obj_t * tripMenuText = lv_label_create(tripMenuBox);
        lv_obj_set_name(tripMenuText, "tripMenuText");
        lv_label_set_text(tripMenuText, "Trip");
        lv_obj_set_style_text_font(tripMenuText, font_24, 0);
        lv_obj_set_style_text_color(tripMenuText, lv_color_hex(0xffffff), 0);
        lv_obj_set_align(tripMenuText, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(tripMenuText, 20);
        lv_obj_set_y(tripMenuText, 16);

        lv_obj_t * tripMenuDot1 = lv_obj_create(tripMenuBox);
        lv_obj_set_name(tripMenuDot1, "tripMenuDot1");
        lv_obj_set_width(tripMenuDot1, 8);
        lv_obj_set_height(tripMenuDot1, 8);
        lv_obj_set_align(tripMenuDot1, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(tripMenuDot1, 141);
        lv_obj_set_y(tripMenuDot1, 21);
        lv_obj_set_style_radius(tripMenuDot1, 4, 0);
        lv_obj_set_style_bg_color(tripMenuDot1, lv_color_hex(0xffc400), 0);
        lv_obj_set_style_bg_opa(tripMenuDot1, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(tripMenuDot1, 0, 0);

        lv_obj_t * tripMenuDot2 = lv_obj_create(tripMenuBox);
        lv_obj_set_name(tripMenuDot2, "tripMenuDot2");
        lv_obj_set_width(tripMenuDot2, 8);
        lv_obj_set_height(tripMenuDot2, 8);
        lv_obj_set_align(tripMenuDot2, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(tripMenuDot2, 155);
        lv_obj_set_y(tripMenuDot2, 21);
        lv_obj_set_style_radius(tripMenuDot2, 4, 0);
        lv_obj_set_style_bg_color(tripMenuDot2, lv_color_hex(0x5e6773), 0);
        lv_obj_set_style_bg_opa(tripMenuDot2, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(tripMenuDot2, 0, 0);

        lv_obj_t * tripMenuDot3 = lv_obj_create(tripMenuBox);
        lv_obj_set_name(tripMenuDot3, "tripMenuDot3");
        lv_obj_set_width(tripMenuDot3, 8);
        lv_obj_set_height(tripMenuDot3, 8);
        lv_obj_set_align(tripMenuDot3, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(tripMenuDot3, 169);
        lv_obj_set_y(tripMenuDot3, 21);
        lv_obj_set_style_radius(tripMenuDot3, 4, 0);
        lv_obj_set_style_bg_color(tripMenuDot3, lv_color_hex(0x5e6773), 0);
        lv_obj_set_style_bg_opa(tripMenuDot3, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(tripMenuDot3, 0, 0);

        lv_obj_t * tripMenuDot4 = lv_obj_create(tripMenuBox);
        lv_obj_set_name(tripMenuDot4, "tripMenuDot4");
        lv_obj_set_width(tripMenuDot4, 8);
        lv_obj_set_height(tripMenuDot4, 8);
        lv_obj_set_align(tripMenuDot4, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(tripMenuDot4, 183);
        lv_obj_set_y(tripMenuDot4, 21);
        lv_obj_set_style_radius(tripMenuDot4, 4, 0);
        lv_obj_set_style_bg_color(tripMenuDot4, lv_color_hex(0x5e6773), 0);
        lv_obj_set_style_bg_opa(tripMenuDot4, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(tripMenuDot4, 0, 0);

        lv_obj_t * tripBezelDivider1 = lv_image_create(tripMenuBox);
        lv_obj_set_name(tripBezelDivider1, "tripBezelDivider1");
        lv_image_set_src(tripBezelDivider1, bezel_divider);
        lv_obj_set_width(tripBezelDivider1, 148);
        lv_obj_set_height(tripBezelDivider1, 2);
        lv_obj_set_align(tripBezelDivider1, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(tripBezelDivider1, 18);
        lv_obj_set_y(tripBezelDivider1, 48);

        lv_obj_t * tripKmText = lv_label_create(tripMenuBox);
        lv_obj_set_name(tripKmText, "tripKmText");
        lv_label_set_text(tripKmText, "123.4");
        lv_obj_set_style_text_font(tripKmText, font_38, 0);
        lv_obj_set_style_text_color(tripKmText, lv_color_hex(0xffffff), 0);
        lv_obj_set_align(tripKmText, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(tripKmText, 20);
        lv_obj_set_y(tripKmText, 68);

        lv_obj_t * tripKmUnit = lv_label_create(tripMenuBox);
        lv_obj_set_name(tripKmUnit, "tripKmUnit");
        lv_label_set_text(tripKmUnit, "km");
        lv_obj_set_style_text_font(tripKmUnit, font_16, 0);
        lv_obj_set_style_text_color(tripKmUnit, lv_color_hex(0xb9c2ce), 0);
        lv_obj_set_align(tripKmUnit, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(tripKmUnit, 125);
        lv_obj_set_y(tripKmUnit, 80);

        lv_obj_t * tripBezelDivider2 = lv_image_create(tripMenuBox);
        lv_obj_set_name(tripBezelDivider2, "tripBezelDivider2");
        lv_image_set_src(tripBezelDivider2, bezel_divider);
        lv_obj_set_width(tripBezelDivider2, 148);
        lv_obj_set_height(tripBezelDivider2, 2);
        lv_obj_set_align(tripBezelDivider2, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(tripBezelDivider2, 18);
        lv_obj_set_y(tripBezelDivider2, 112);

        lv_obj_t * tripAvgFuelTitle = lv_label_create(tripMenuBox);
        lv_obj_set_name(tripAvgFuelTitle, "tripAvgFuelTitle");
        lv_label_set_text(tripAvgFuelTitle, "AVG FUEL");
        lv_obj_set_style_text_font(tripAvgFuelTitle, font_16, 0);
        lv_obj_set_style_text_color(tripAvgFuelTitle, lv_color_hex(0xb6c0cc), 0);
        lv_obj_set_align(tripAvgFuelTitle, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(tripAvgFuelTitle, 60);
        lv_obj_set_y(tripAvgFuelTitle, 118);

        lv_obj_t * tripAvgFuelValue = lv_label_create(tripMenuBox);
        lv_obj_set_name(tripAvgFuelValue, "tripAvgFuelValue");
        lv_label_set_text(tripAvgFuelValue, "5.8");
        lv_obj_set_style_text_font(tripAvgFuelValue, font_24, 0);
        lv_obj_set_style_text_color(tripAvgFuelValue, lv_color_hex(0xffffff), 0);
        lv_obj_set_align(tripAvgFuelValue, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(tripAvgFuelValue, 60);
        lv_obj_set_y(tripAvgFuelValue, 140);

        lv_obj_t * tripAvgFuelUnit = lv_label_create(tripMenuBox);
        lv_obj_set_name(tripAvgFuelUnit, "tripAvgFuelUnit");
        lv_label_set_text(tripAvgFuelUnit, "L/100km");
        lv_obj_set_style_text_font(tripAvgFuelUnit, font_16, 0);
        lv_obj_set_style_text_color(tripAvgFuelUnit, lv_color_hex(0xb9c2ce), 0);
        lv_obj_set_align(tripAvgFuelUnit, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(tripAvgFuelUnit, 110);
        lv_obj_set_y(tripAvgFuelUnit, 146);

        lv_obj_t * tripBezelDivider3 = lv_image_create(tripMenuBox);
        lv_obj_set_name(tripBezelDivider3, "tripBezelDivider3");
        lv_image_set_src(tripBezelDivider3, bezel_divider);
        lv_obj_set_width(tripBezelDivider3, 148);
        lv_obj_set_height(tripBezelDivider3, 2);
        lv_obj_set_align(tripBezelDivider3, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(tripBezelDivider3, 18);
        lv_obj_set_y(tripBezelDivider3, 180);

        lv_obj_t * tripRideTimeTitle = lv_label_create(tripMenuBox);
        lv_obj_set_name(tripRideTimeTitle, "tripRideTimeTitle");
        lv_label_set_text(tripRideTimeTitle, "RIDE TIME");
        lv_obj_set_style_text_font(tripRideTimeTitle, font_16, 0);
        lv_obj_set_style_text_color(tripRideTimeTitle, lv_color_hex(0xb6c0cc), 0);
        lv_obj_set_align(tripRideTimeTitle, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(tripRideTimeTitle, 60);
        lv_obj_set_y(tripRideTimeTitle, 185);

        lv_obj_t * tripRideTimeValue = lv_label_create(tripMenuBox);
        lv_obj_set_name(tripRideTimeValue, "tripRideTimeValue");
        lv_label_set_text(tripRideTimeValue, "2:34");
        lv_obj_set_style_text_font(tripRideTimeValue, font_24, 0);
        lv_obj_set_style_text_color(tripRideTimeValue, lv_color_hex(0xffffff), 0);
        lv_obj_set_align(tripRideTimeValue, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(tripRideTimeValue, 60);
        lv_obj_set_y(tripRideTimeValue, 208);

        lv_obj_t * tripRideTimeUnit = lv_label_create(tripMenuBox);
        lv_obj_set_name(tripRideTimeUnit, "tripRideTimeUnit");
        lv_label_set_text(tripRideTimeUnit, "h");
        lv_obj_set_style_text_font(tripRideTimeUnit, font_16, 0);
        lv_obj_set_style_text_color(tripRideTimeUnit, lv_color_hex(0xb9c2ce), 0);
        lv_obj_set_align(tripRideTimeUnit, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(tripRideTimeUnit, 125);
        lv_obj_set_y(tripRideTimeUnit, 214);

        lv_obj_t * tripBezelDivider4 = lv_image_create(tripMenuBox);
        lv_obj_set_name(tripBezelDivider4, "tripBezelDivider4");
        lv_image_set_src(tripBezelDivider4, bezel_divider);
        lv_obj_set_width(tripBezelDivider4, 148);
        lv_obj_set_height(tripBezelDivider4, 2);
        lv_obj_set_align(tripBezelDivider4, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(tripBezelDivider4, 18);
        lv_obj_set_y(tripBezelDivider4, 244);

        lv_obj_t * tripSwitchHint = lv_label_create(tripMenuBox);
        lv_obj_set_name(tripSwitchHint, "tripSwitchHint");
        lv_label_set_text(tripSwitchHint, "to switch");
        lv_obj_set_style_text_font(tripSwitchHint, font_13, 0);
        lv_obj_set_style_text_color(tripSwitchHint, lv_color_hex(0xb6c0cc), 0);
        lv_obj_set_align(tripSwitchHint, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(tripSwitchHint, 73);
        lv_obj_set_y(tripSwitchHint, 256);

        lv_obj_t * tripAvgFuelIcon = lv_image_create(tripMenuBox);
        lv_obj_set_name(tripAvgFuelIcon, "tripAvgFuelIcon");
        lv_image_set_src(tripAvgFuelIcon, avg_fuel_icon);
        lv_obj_set_align(tripAvgFuelIcon, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(tripAvgFuelIcon, 20);
        lv_obj_set_y(tripAvgFuelIcon, 126);

        lv_obj_t * tripRideTimeIcon = lv_image_create(tripMenuBox);
        lv_obj_set_name(tripRideTimeIcon, "tripRideTimeIcon");
        lv_image_set_src(tripRideTimeIcon, ride_time_icon);
        lv_obj_set_align(tripRideTimeIcon, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(tripRideTimeIcon, 20);
        lv_obj_set_y(tripRideTimeIcon, 192);

        lv_obj_t * tripRightArrowIcon = lv_image_create(tripMenuBox);
        lv_obj_set_name(tripRightArrowIcon, "tripRightArrowIcon");
        lv_image_set_src(tripRightArrowIcon, right_arrow_icon);
        lv_obj_set_align(tripRightArrowIcon, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(tripRightArrowIcon, 44);
        lv_obj_set_y(tripRightArrowIcon, 257);

        lv_obj_t * tripLeftArrowIcon = lv_image_create(tripMenuBox);
        lv_obj_set_name(tripLeftArrowIcon, "tripLeftArrowIcon");
        lv_image_set_src(tripLeftArrowIcon, left_arrow_icon);
        lv_obj_set_align(tripLeftArrowIcon, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(tripLeftArrowIcon, 153);
        lv_obj_set_y(tripLeftArrowIcon, 257);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

