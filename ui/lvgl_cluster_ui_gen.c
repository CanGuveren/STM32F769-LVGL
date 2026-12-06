/**
 * @file lvgl_cluster_ui_gen.c
 */

/*********************
 *      INCLUDES
 *********************/

#include "lvgl_cluster_ui.h"

#if defined(LV_USE_XML) && LV_USE_XML
#endif /* LV_USE_XML */

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void check_font(lv_font_t ** font, const char * name);

/**********************
 *  STATIC VARIABLES
 **********************/

static uint32_t lvgl_cluster_ui_target = LVGL_CLUSTER_UI_COMPILE_TARGET;

/*----------------
 * Translations
 *----------------*/

#ifndef LV_EDITOR_PREVIEW
    static const char * translation_languages[] = {"en", "de", NULL};
    static const char * translation_tags[] = {"dog", "cat", "house", NULL};
    static const char * translation_texts[] = {
        "This is a dog", "Das ist ein Hund", /* dog */
        "A curious little cat", "Eine neugierige kleine Katze", /* cat */
        "The house is cozy and warm", "Das Haus ist gemütlich und warm", /* house */
    };
#endif

/**********************
 *  GLOBAL VARIABLES
 **********************/

/*--------------------
 *  Permanent screens
 *-------------------*/

/*----------------
 * Fonts
 *----------------*/

lv_font_t * font_speed_96;
extern lv_font_t font_speed_96_data;
lv_font_t * font_unit_24;
extern lv_font_t font_unit_24_data;
lv_font_t * font_gear_128;
extern lv_font_t font_gear_128_data;

/*----------------
 * Images
 *----------------*/

/* Targets: any */
const void * power_gauge = NULL;
extern const void * power_gauge_data;
const void * needle_small = NULL;
extern const void * needle_small_data;
const void * inner_group = NULL;
extern const void * inner_group_data;
const void * fuel_group = NULL;
extern const void * fuel_group_data;
const void * fuel_fill = NULL;
extern const void * fuel_fill_data;

/*----------------
 * Global styles
 *----------------*/

/*----------------
 * Subjects
 *----------------*/

lv_subject_t * subject_needle_angle;
lv_subject_t * subject_fuel_level;
lv_subject_t * subject_speed;
lv_subject_t * subject_gear;

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void lvgl_cluster_ui_init_gen(const char * asset_path)
{
    /* When running from the editor the theme set from the XML should overwrite this */
#if !defined(LV_EDITOR_PREVIEW)
#if LV_USE_THEME_SIMPLE
    lv_display_t * disp = lv_display_get_default();
    lv_theme_t * th = lv_theme_simple_init(disp);
    lv_display_set_theme(disp, th);
#else
    LV_LOG_WARN("Simple theme is selected in project.xml but LV_USE_THEME_SIMPLE is disabled");
#endif
#endif /*LV_EDITOR_PREVIEW*/


    /*----------------
     * Fonts
     *----------------*/

    /* Targets: any */

    #if LVGL_CLUSTER_UI_CHECK_COMPILE_TARGET(LVGL_CLUSTER_UI_TARGET_ALL)
    if (lvgl_cluster_ui_check_target(LVGL_CLUSTER_UI_TARGET_ALL)) {
        if (!font_speed_96) {
            /* font_speed_96 */
            /* get font 'font_speed_96' from a C array */
            font_speed_96 = &font_speed_96_data;

        }
        if (!font_unit_24) {
            /* font_unit_24 */
            /* get font 'font_unit_24' from a C array */
            font_unit_24 = &font_unit_24_data;

        }
        if (!font_gear_128) {
            /* font_gear_128 */
            /* get font 'font_gear_128' from a C array */
            font_gear_128 = &font_gear_128_data;

        }
    }
    #endif

    /*----------------
     * Images
     *----------------*/

    /* Targets: any */
    #if LVGL_CLUSTER_UI_CHECK_COMPILE_TARGET(LVGL_CLUSTER_UI_TARGET_ALL)
    if (lvgl_cluster_ui_check_target(LVGL_CLUSTER_UI_TARGET_ALL)) {
        /* power_gauge */
        if (!power_gauge) {
            power_gauge = &power_gauge_data;
        }
        /* needle_small */
        if (!needle_small) {
            needle_small = &needle_small_data;
        }
        /* inner_group */
        if (!inner_group) {
            inner_group = &inner_group_data;
        }
        /* fuel_group */
        if (!fuel_group) {
            fuel_group = &fuel_group_data;
        }
        /* fuel_fill */
        if (!fuel_fill) {
            fuel_fill = &fuel_fill_data;
        }
    }
    #endif

    /*----------------
     * Global styles
     *----------------*/

    /*----------------
     * Subjects
     *----------------*/
    subject_needle_angle = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_needle_angle, 0);
    lv_subject_set_max_value_int(subject_needle_angle, 270);
    lv_subject_set_int(subject_needle_angle, 0);
    subject_fuel_level = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_fuel_level, 0);
    lv_subject_set_max_value_int(subject_fuel_level, 10);
    lv_subject_set_int(subject_fuel_level, 5);
    subject_speed = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_speed, 0);
    lv_subject_set_max_value_int(subject_speed, 999);
    lv_subject_set_int(subject_speed, 100);
    static char subject_gear_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_gear_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_gear = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_gear, subject_gear_buf, subject_gear_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_gear, "N");

    /*----------------
     * Translations
     *----------------*/

    #ifndef LV_EDITOR_PREVIEW
        lv_translation_add_static(translation_languages, translation_tags, translation_texts);
        lv_translation_set_language(translation_languages[0]);
    #endif

#if defined(LV_USE_XML) && LV_USE_XML
    /* Register widgets */

    /* Check all fonts / default if needed. This prevents fonts that are used in one target but
       defined in another from causing assertion failures during rendering of the Preview. */
    check_font(&font_speed_96, "font_speed_96");
    check_font(&font_unit_24, "font_unit_24");
    check_font(&font_gear_128, "font_gear_128");

    /* Register fonts */
    lv_xml_register_font(NULL, "font_speed_96", font_speed_96);
    lv_xml_register_font(NULL, "font_unit_24", font_unit_24);
    lv_xml_register_font(NULL, "font_gear_128", font_gear_128);

    /* Register subjects */
    lv_xml_register_subject(NULL, "subject_needle_angle", subject_needle_angle);
    lv_xml_register_subject(NULL, "subject_fuel_level", subject_fuel_level);
    lv_xml_register_subject(NULL, "subject_speed", subject_speed);
    lv_xml_register_subject(NULL, "subject_gear", subject_gear);

    /* Register callbacks */

    /* Register easing callbacks */
#endif

    /* Register all the global assets so that they won't be created again when globals.xml is parsed.
     * While running in the editor skip this step to update the preview when the XML changes */
#if defined(LV_USE_XML) && LV_USE_XML && !defined(LV_EDITOR_PREVIEW)
    /* Register images */
    lv_xml_register_image(NULL, "power_gauge", power_gauge);
    lv_xml_register_image(NULL, "needle_small", needle_small);
    lv_xml_register_image(NULL, "inner_group", inner_group);
    lv_xml_register_image(NULL, "fuel_group", fuel_group);
    lv_xml_register_image(NULL, "fuel_fill", fuel_fill);
#endif

#if !defined(LV_USE_XML) || LV_USE_XML == 0
    /*--------------------
     *  Permanent screens
     *-------------------*/
    /* If XML is enabled it's assumed that the permanent screens are created
     * manually from XML using lv_xml_create() */
#endif
}

void lvgl_cluster_ui_set_target(uint32_t target)
{
    lvgl_cluster_ui_target = target;
}

uint32_t lvgl_cluster_ui_get_target(void)
{
    return lvgl_cluster_ui_target;
}

bool lvgl_cluster_ui_check_target(uint32_t target)
{
    return (lvgl_cluster_ui_target & target) ? true : false;
}

/* Callbacks */

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void check_font(lv_font_t ** font, const char * name)
{
    if (!(*font)) {
        *font = (lv_font_t *)LV_FONT_DEFAULT;
        LV_LOG_WARN("font `%s` was not set. Using `LV_FONT_DEFAULT` instead", name);
    }
}