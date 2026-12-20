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

        lv_obj_t * lv_obj_1 = lv_obj_create(totalMenuBox);
        lv_obj_set_width(lv_obj_1, 8);
        lv_obj_set_height(lv_obj_1, 8);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_1, 141);
        lv_obj_set_y(lv_obj_1, 21);
        lv_obj_set_style_radius(lv_obj_1, 4, 0);
        lv_obj_set_style_bg_color(lv_obj_1, lv_color_hex(0xffc400), 0);
        lv_obj_set_style_bg_opa(lv_obj_1, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_1, 0, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(totalMenuBox);
        lv_obj_set_width(lv_obj_2, 8);
        lv_obj_set_height(lv_obj_2, 8);
        lv_obj_set_align(lv_obj_2, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_2, 155);
        lv_obj_set_y(lv_obj_2, 21);
        lv_obj_set_style_radius(lv_obj_2, 4, 0);
        lv_obj_set_style_bg_color(lv_obj_2, lv_color_hex(0x5e6773), 0);
        lv_obj_set_style_bg_opa(lv_obj_2, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_2, 0, 0);

        lv_obj_t * lv_obj_3 = lv_obj_create(totalMenuBox);
        lv_obj_set_width(lv_obj_3, 8);
        lv_obj_set_height(lv_obj_3, 8);
        lv_obj_set_align(lv_obj_3, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_3, 169);
        lv_obj_set_y(lv_obj_3, 21);
        lv_obj_set_style_radius(lv_obj_3, 4, 0);
        lv_obj_set_style_bg_color(lv_obj_3, lv_color_hex(0x5e6773), 0);
        lv_obj_set_style_bg_opa(lv_obj_3, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_3, 0, 0);

        lv_obj_t * lv_obj_4 = lv_obj_create(totalMenuBox);
        lv_obj_set_width(lv_obj_4, 8);
        lv_obj_set_height(lv_obj_4, 8);
        lv_obj_set_align(lv_obj_4, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_4, 183);
        lv_obj_set_y(lv_obj_4, 21);
        lv_obj_set_style_radius(lv_obj_4, 4, 0);
        lv_obj_set_style_bg_color(lv_obj_4, lv_color_hex(0x5e6773), 0);
        lv_obj_set_style_bg_opa(lv_obj_4, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_4, 0, 0);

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

        lv_obj_t * lv_label_0 = lv_label_create(totalMenuBox);
        lv_label_set_text(lv_label_0, "AVG FUEL");
        lv_obj_set_style_text_font(lv_label_0, font_16, 0);
        lv_obj_set_style_text_color(lv_label_0, lv_color_hex(0xb6c0cc), 0);
        lv_obj_set_align(lv_label_0, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_0, 60);
        lv_obj_set_y(lv_label_0, 118);

        lv_obj_t * lv_label_1 = lv_label_create(totalMenuBox);
        lv_label_set_text(lv_label_1, "5.8");
        lv_obj_set_style_text_font(lv_label_1, font_24, 0);
        lv_obj_set_style_text_color(lv_label_1, lv_color_hex(0xffffff), 0);
        lv_obj_set_align(lv_label_1, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_1, 60);
        lv_obj_set_y(lv_label_1, 140);

        lv_obj_t * lv_label_2 = lv_label_create(totalMenuBox);
        lv_label_set_text(lv_label_2, "L/100km");
        lv_obj_set_style_text_font(lv_label_2, font_16, 0);
        lv_obj_set_style_text_color(lv_label_2, lv_color_hex(0xb9c2ce), 0);
        lv_obj_set_align(lv_label_2, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_2, 110);
        lv_obj_set_y(lv_label_2, 146);

        lv_obj_t * bezelDivier3 = lv_image_create(totalMenuBox);
        lv_obj_set_name(bezelDivier3, "bezelDivier3");
        lv_image_set_src(bezelDivier3, bezel_divider);
        lv_obj_set_width(bezelDivier3, 148);
        lv_obj_set_height(bezelDivier3, 2);
        lv_obj_set_align(bezelDivier3, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(bezelDivier3, 18);
        lv_obj_set_y(bezelDivier3, 180);

        lv_obj_t * lv_label_3 = lv_label_create(totalMenuBox);
        lv_label_set_text(lv_label_3, "RIDE TIME");
        lv_obj_set_style_text_font(lv_label_3, font_16, 0);
        lv_obj_set_style_text_color(lv_label_3, lv_color_hex(0xb6c0cc), 0);
        lv_obj_set_align(lv_label_3, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_3, 60);
        lv_obj_set_y(lv_label_3, 187);

        lv_obj_t * lv_label_4 = lv_label_create(totalMenuBox);
        lv_label_set_text(lv_label_4, "1:34");
        lv_obj_set_style_text_font(lv_label_4, font_24, 0);
        lv_obj_set_style_text_color(lv_label_4, lv_color_hex(0xffffff), 0);
        lv_obj_set_align(lv_label_4, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_4, 60);
        lv_obj_set_y(lv_label_4, 208);

        lv_obj_t * lv_label_5 = lv_label_create(totalMenuBox);
        lv_label_set_text(lv_label_5, "h");
        lv_obj_set_style_text_font(lv_label_5, font_16, 0);
        lv_obj_set_style_text_color(lv_label_5, lv_color_hex(0xb9c2ce), 0);
        lv_obj_set_align(lv_label_5, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_5, 125);
        lv_obj_set_y(lv_label_5, 214);

        lv_obj_t * bezelDivier4 = lv_image_create(totalMenuBox);
        lv_obj_set_name(bezelDivier4, "bezelDivier4");
        lv_image_set_src(bezelDivier4, bezel_divider);
        lv_obj_set_width(bezelDivier4, 148);
        lv_obj_set_height(bezelDivier4, 2);
        lv_obj_set_align(bezelDivier4, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(bezelDivier4, 18);
        lv_obj_set_y(bezelDivier4, 244);

        lv_obj_t * lv_label_6 = lv_label_create(totalMenuBox);
        lv_label_set_text(lv_label_6, "to switch");
        lv_obj_set_style_text_font(lv_label_6, font_16, 0);
        lv_obj_set_style_text_color(lv_label_6, lv_color_hex(0xb6c0cc), 0);
        lv_obj_set_align(lv_label_6, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_6, 70);
        lv_obj_set_y(lv_label_6, 256);

        lv_obj_t * lv_image_0 = lv_image_create(totalMenuBox);
        lv_image_set_src(lv_image_0, avg_fuel_icon);
        lv_obj_set_align(lv_image_0, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_image_0, 20);
        lv_obj_set_y(lv_image_0, 126);

        lv_obj_t * lv_image_1 = lv_image_create(totalMenuBox);
        lv_image_set_src(lv_image_1, ride_time_icon);
        lv_obj_set_align(lv_image_1, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_image_1, 20);
        lv_obj_set_y(lv_image_1, 192);

        lv_obj_t * lv_image_2 = lv_image_create(totalMenuBox);
        lv_image_set_src(lv_image_2, right_arrow_icon);
        lv_obj_set_align(lv_image_2, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_image_2, 44);
        lv_obj_set_y(lv_image_2, 257);

        lv_obj_t * lv_image_3 = lv_image_create(totalMenuBox);
        lv_image_set_src(lv_image_3, left_arrow_icon);
        lv_obj_set_align(lv_image_3, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_image_3, 153);
        lv_obj_set_y(lv_image_3, 257);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

