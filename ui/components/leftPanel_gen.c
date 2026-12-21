/**
 * @file leftPanel_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "leftPanel_gen.h"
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

lv_obj_t * leftPanel_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_MOTORCYCLE_PROJECT_CHECK_COMPILE_TARGET(LVGL_MOTORCYCLE_PROJECT_TARGET_ALL)
    if (lvgl_motorcycle_project_check_target(LVGL_MOTORCYCLE_PROJECT_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "leftPanel_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, lv_pct(100));
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_set_style_bg_opa(lv_obj_0, 0, 0);
        lv_obj_set_style_border_width(lv_obj_0, 0, 0);
        lv_obj_set_style_radius(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);

        lv_obj_t * leftPanelBox = lv_obj_create(lv_obj_0);
        lv_obj_set_name(leftPanelBox, "leftPanelBox");
        lv_obj_set_width(leftPanelBox, 210);
        lv_obj_set_height(leftPanelBox, 294);
        lv_obj_set_align(leftPanelBox, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(leftPanelBox, 0);
        lv_obj_set_y(leftPanelBox, 0);
        lv_obj_set_scrollable(leftPanelBox, false);
        lv_obj_set_style_bg_opa(leftPanelBox, (255 * 0 / 100), 0);
        lv_obj_set_style_border_width(leftPanelBox, 0, 0);
        lv_obj_set_style_radius(leftPanelBox, 0, 0);
        lv_obj_set_style_pad_all(leftPanelBox, 0, 0);
        lv_obj_t * fuelRow = lv_obj_create(leftPanelBox);
        lv_obj_set_name(fuelRow, "fuelRow");
        lv_obj_set_width(fuelRow, 181);
        lv_obj_set_height(fuelRow, 64);
        lv_obj_set_align(fuelRow, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(fuelRow, 15);
        lv_obj_set_y(fuelRow, 28);
        lv_obj_set_style_bg_opa(fuelRow, (255 * 0 / 100), 0);
        lv_obj_set_style_border_width(fuelRow, 0, 0);
        lv_obj_set_style_pad_all(fuelRow, 0, 0);
        lv_obj_set_style_layout(fuelRow, LV_LAYOUT_FLEX, 0);
        lv_obj_set_flex_flow(fuelRow, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_overflow_visible(fuelRow, true);
        lv_obj_set_scrollable(fuelRow, false);
        lv_obj_t * fuelValueRow = lv_obj_create(fuelRow);
        lv_obj_set_name(fuelValueRow, "fuelValueRow");
        lv_obj_set_width(fuelValueRow, lv_pct(100));
        lv_obj_set_height(fuelValueRow, 40);
        lv_obj_set_style_bg_opa(fuelValueRow, (255 * 0 / 100), 0);
        lv_obj_set_style_border_width(fuelValueRow, 0, 0);
        lv_obj_set_style_pad_all(fuelValueRow, 0, 0);
        lv_obj_set_style_pad_left(fuelValueRow, 2, 0);
        lv_obj_set_style_pad_column(fuelValueRow, 9, 0);
        lv_obj_set_style_layout(fuelValueRow, LV_LAYOUT_FLEX, 0);
        lv_obj_set_flex_flow(fuelValueRow, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(fuelValueRow, LV_FLEX_ALIGN_START, 0);
        lv_obj_set_style_flex_cross_place(fuelValueRow, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_overflow_visible(fuelValueRow, true);
        lv_obj_set_scrollable(fuelValueRow, false);
        lv_obj_t * avgFuelIcon = lv_image_create(fuelValueRow);
        lv_obj_set_name(avgFuelIcon, "avgFuelIcon");
        lv_image_set_src(avgFuelIcon, avg_fuel_icon);
        lv_obj_set_style_translate_y(avgFuelIcon, -10, 0);

        lv_obj_t * avgFuelValue = lv_label_create(fuelValueRow);
        lv_obj_set_name(avgFuelValue, "avgFuelValue");
        lv_label_set_text(avgFuelValue, "9260");
        lv_obj_set_style_text_font(avgFuelValue, font_38, 0);
        lv_obj_set_style_text_color(avgFuelValue, lv_color_hex(0xffffff), 0);

        lv_obj_t * avgFuelUnit = lv_label_create(fuelValueRow);
        lv_obj_set_name(avgFuelUnit, "avgFuelUnit");
        lv_label_set_text(avgFuelUnit, "km");
        lv_obj_set_style_text_font(avgFuelUnit, font_16, 0);
        lv_obj_set_style_text_color(avgFuelUnit, lv_color_hex(0xb9c2ce), 0);

        lv_obj_t * fuelBar = lv_image_create(fuelRow);
        lv_obj_set_name(fuelBar, "fuelBar");
        lv_image_set_src(fuelBar, fuel_bar);
        lv_obj_set_width(fuelBar, 181);
        lv_obj_set_height(fuelBar, 24);

        lv_obj_t * coolantRow = lv_obj_create(leftPanelBox);
        lv_obj_set_name(coolantRow, "coolantRow");
        lv_obj_set_width(coolantRow, 181);
        lv_obj_set_height(coolantRow, 64);
        lv_obj_set_align(coolantRow, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(coolantRow, 15);
        lv_obj_set_y(coolantRow, 113);
        lv_obj_set_style_bg_opa(coolantRow, (255 * 0 / 100), 0);
        lv_obj_set_style_border_width(coolantRow, 0, 0);
        lv_obj_set_style_pad_all(coolantRow, 0, 0);
        lv_obj_set_style_transform_width(coolantRow, 5, 0);
        lv_obj_set_style_layout(coolantRow, LV_LAYOUT_FLEX, 0);
        lv_obj_set_flex_flow(coolantRow, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_overflow_visible(coolantRow, true);
        lv_obj_set_scrollable(coolantRow, false);
        lv_obj_t * coolantValueRow = lv_obj_create(coolantRow);
        lv_obj_set_name(coolantValueRow, "coolantValueRow");
        lv_obj_set_width(coolantValueRow, lv_pct(100));
        lv_obj_set_height(coolantValueRow, 40);
        lv_obj_set_style_bg_opa(coolantValueRow, (255 * 0 / 100), 0);
        lv_obj_set_style_border_width(coolantValueRow, 0, 0);
        lv_obj_set_style_pad_all(coolantValueRow, 0, 0);
        lv_obj_set_style_pad_left(coolantValueRow, 2, 0);
        lv_obj_set_style_pad_column(coolantValueRow, 9, 0);
        lv_obj_set_style_transform_width(coolantValueRow, 5, 0);
        lv_obj_set_style_layout(coolantValueRow, LV_LAYOUT_FLEX, 0);
        lv_obj_set_flex_flow(coolantValueRow, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(coolantValueRow, LV_FLEX_ALIGN_START, 0);
        lv_obj_set_style_flex_cross_place(coolantValueRow, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_overflow_visible(coolantValueRow, true);
        lv_obj_set_scrollable(coolantValueRow, false);
        lv_obj_t * coolantIcon = lv_image_create(coolantValueRow);
        lv_obj_set_name(coolantIcon, "coolantIcon");
        lv_image_set_src(coolantIcon, coolant_temp);
        lv_obj_set_style_translate_y(coolantIcon, -10, 0);

        lv_obj_t * coolantValue = lv_label_create(coolantValueRow);
        lv_obj_set_name(coolantValue, "coolantValue");
        lv_label_set_text(coolantValue, "772");
        lv_obj_set_style_text_font(coolantValue, font_38, 0);
        lv_obj_set_style_text_color(coolantValue, lv_color_hex(0xffffff), 0);

        lv_obj_t * coolantUnit = lv_label_create(coolantValueRow);
        lv_obj_set_name(coolantUnit, "coolantUnit");
        lv_label_set_text(coolantUnit, "C");
        lv_obj_set_style_text_font(coolantUnit, font_16, 0);
        lv_obj_set_style_text_color(coolantUnit, lv_color_hex(0xb9c2ce), 0);

        lv_obj_t * coolantBar = lv_image_create(coolantRow);
        lv_obj_set_name(coolantBar, "coolantBar");
        lv_image_set_src(coolantBar, fuel_bar);
        lv_obj_set_width(coolantBar, 181);
        lv_obj_set_height(coolantBar, 24);

        lv_obj_t * batteryRow = lv_obj_create(leftPanelBox);
        lv_obj_set_name(batteryRow, "batteryRow");
        lv_obj_set_width(batteryRow, 181);
        lv_obj_set_height(batteryRow, 64);
        lv_obj_set_align(batteryRow, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(batteryRow, 15);
        lv_obj_set_y(batteryRow, 198);
        lv_obj_set_style_bg_opa(batteryRow, (255 * 0 / 100), 0);
        lv_obj_set_style_border_width(batteryRow, 0, 0);
        lv_obj_set_style_pad_all(batteryRow, 0, 0);
        lv_obj_set_style_layout(batteryRow, LV_LAYOUT_FLEX, 0);
        lv_obj_set_flex_flow(batteryRow, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_overflow_visible(batteryRow, true);
        lv_obj_set_scrollable(batteryRow, false);
        lv_obj_t * batteryValueRow = lv_obj_create(batteryRow);
        lv_obj_set_name(batteryValueRow, "batteryValueRow");
        lv_obj_set_width(batteryValueRow, lv_pct(100));
        lv_obj_set_height(batteryValueRow, 40);
        lv_obj_set_style_bg_opa(batteryValueRow, (255 * 0 / 100), 0);
        lv_obj_set_style_border_width(batteryValueRow, 0, 0);
        lv_obj_set_style_pad_all(batteryValueRow, 0, 0);
        lv_obj_set_style_pad_left(batteryValueRow, 2, 0);
        lv_obj_set_style_pad_column(batteryValueRow, 9, 0);
        lv_obj_set_style_layout(batteryValueRow, LV_LAYOUT_FLEX, 0);
        lv_obj_set_flex_flow(batteryValueRow, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(batteryValueRow, LV_FLEX_ALIGN_START, 0);
        lv_obj_set_style_flex_cross_place(batteryValueRow, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_overflow_visible(batteryValueRow, true);
        lv_obj_set_scrollable(batteryValueRow, false);
        lv_obj_t * batteryIcon = lv_image_create(batteryValueRow);
        lv_obj_set_name(batteryIcon, "batteryIcon");
        lv_image_set_src(batteryIcon, battery_icon);
        lv_obj_set_style_translate_y(batteryIcon, -10, 0);

        lv_obj_t * batteryValue = lv_label_create(batteryValueRow);
        lv_obj_set_name(batteryValue, "batteryValue");
        lv_label_set_text(batteryValue, "14.2");
        lv_obj_set_style_text_font(batteryValue, font_38, 0);
        lv_obj_set_style_text_color(batteryValue, lv_color_hex(0xffffff), 0);

        lv_obj_t * batteryUnit = lv_label_create(batteryValueRow);
        lv_obj_set_name(batteryUnit, "batteryUnit");
        lv_label_set_text(batteryUnit, "V");
        lv_obj_set_style_text_font(batteryUnit, font_16, 0);
        lv_obj_set_style_text_color(batteryUnit, lv_color_hex(0xb9c2ce), 0);

        lv_obj_t * batteryBar = lv_image_create(batteryRow);
        lv_obj_set_name(batteryBar, "batteryBar");
        lv_image_set_src(batteryBar, fuel_bar);
        lv_obj_set_width(batteryBar, 181);
        lv_obj_set_height(batteryBar, 24);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

