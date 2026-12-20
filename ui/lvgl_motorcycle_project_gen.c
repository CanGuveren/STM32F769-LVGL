/**
 * @file lvgl_motorcycle_project_gen.c
 */

/*********************
 *      INCLUDES
 *********************/

#include "lvgl_motorcycle_project.h"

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

static uint32_t lvgl_motorcycle_project_target = LVGL_MOTORCYCLE_PROJECT_COMPILE_TARGET;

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

lv_font_t * font_13;
extern lv_font_t font_13_data;
lv_font_t * font_16;
extern lv_font_t font_16_data;
lv_font_t * font_24;
extern lv_font_t font_24_data;
lv_font_t * font_38;
extern uint8_t Oxanium_SemiBold_ttf_data[];
extern size_t Oxanium_SemiBold_ttf_data_size;
lv_font_t * font_60;
extern lv_font_t font_60_data;
lv_font_t * font_92;
extern lv_font_t font_92_data;

/*----------------
 * Images
 *----------------*/

/* Targets: any */
const void * speedometer = NULL;
extern const void * speedometer_data;
const void * needle = NULL;
extern const void * needle_data;
const void * left_bezel = NULL;
extern const void * left_bezel_data;
const void * right_bezel = NULL;
extern const void * right_bezel_data;
const void * bezel_divider = NULL;
extern const void * bezel_divider_data;
const void * avg_fuel_icon = NULL;
extern const void * avg_fuel_icon_data;
const void * coolant_temp = NULL;
extern const void * coolant_temp_data;
const void * battery_icon = NULL;
extern const void * battery_icon_data;
const void * fuel_bar = NULL;
extern const void * fuel_bar_data;
const void * ride_time_icon = NULL;
extern const void * ride_time_icon_data;
const void * right_arrow_icon = NULL;
extern const void * right_arrow_icon_data;
const void * left_arrow_icon = NULL;
extern const void * left_arrow_icon_data;
const void * tt_high_beam = NULL;
extern const void * tt_high_beam_data;
const void * tt_position_lamp = NULL;
extern const void * tt_position_lamp_data;
const void * tt_low_beam = NULL;
extern const void * tt_low_beam_data;
const void * tt_fog_beam = NULL;
extern const void * tt_fog_beam_data;
const void * tt_hazard = NULL;
extern const void * tt_hazard_data;
const void * tt_tpms = NULL;
extern const void * tt_tpms_data;
const void * tt_oil = NULL;
extern const void * tt_oil_data;
const void * tt_engine = NULL;
extern const void * tt_engine_data;
const void * tt_abs = NULL;
extern const void * tt_abs_data;
const void * tt_turn_left = NULL;
extern const void * tt_turn_left_data;
const void * tt_turn_right = NULL;
extern const void * tt_turn_right_data;
const void * telltale_divider = NULL;
extern const void * telltale_divider_data;

/*----------------
 * Global styles
 *----------------*/

/*----------------
 * Subjects
 *----------------*/

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void lvgl_motorcycle_project_init_gen(const char * asset_path)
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

    #if LVGL_MOTORCYCLE_PROJECT_CHECK_COMPILE_TARGET(LVGL_MOTORCYCLE_PROJECT_TARGET_ALL)
    if (lvgl_motorcycle_project_check_target(LVGL_MOTORCYCLE_PROJECT_TARGET_ALL)) {
        if (!font_13) {
            /* font_13 */
            /* get font 'font_13' from a C array */
            font_13 = &font_13_data;

        }
        if (!font_16) {
            /* font_16 */
            /* get font 'font_16' from a C array */
            font_16 = &font_16_data;

        }
        if (!font_24) {
            /* font_24 */
            /* get font 'font_24' from a C array */
            font_24 = &font_24_data;

        }
        if (!font_38) {
            /* font_38 */
            /* create tiny ttf font 'font_38' from C array */
            font_38 = lv_tiny_ttf_create_data(Oxanium_SemiBold_ttf_data, Oxanium_SemiBold_ttf_data_size, 38);

        }
        if (!font_60) {
            /* font_60 */
            /* get font 'font_60' from a C array */
            font_60 = &font_60_data;

        }
        if (!font_92) {
            /* font_92 */
            /* get font 'font_92' from a C array */
            font_92 = &font_92_data;

        }
    }
    #endif

    /*----------------
     * Images
     *----------------*/

    /* Targets: any */
    #if LVGL_MOTORCYCLE_PROJECT_CHECK_COMPILE_TARGET(LVGL_MOTORCYCLE_PROJECT_TARGET_ALL)
    if (lvgl_motorcycle_project_check_target(LVGL_MOTORCYCLE_PROJECT_TARGET_ALL)) {
        /* speedometer */
        if (!speedometer) {
            speedometer = &speedometer_data;
        }
        /* needle */
        if (!needle) {
            needle = &needle_data;
        }
        /* left_bezel */
        if (!left_bezel) {
            left_bezel = &left_bezel_data;
        }
        /* right_bezel */
        if (!right_bezel) {
            right_bezel = &right_bezel_data;
        }
        /* bezel_divider */
        if (!bezel_divider) {
            bezel_divider = &bezel_divider_data;
        }
        /* avg_fuel_icon */
        if (!avg_fuel_icon) {
            avg_fuel_icon = &avg_fuel_icon_data;
        }
        /* coolant_temp */
        if (!coolant_temp) {
            coolant_temp = &coolant_temp_data;
        }
        /* battery_icon */
        if (!battery_icon) {
            battery_icon = &battery_icon_data;
        }
        /* fuel_bar */
        if (!fuel_bar) {
            fuel_bar = &fuel_bar_data;
        }
        /* ride_time_icon */
        if (!ride_time_icon) {
            ride_time_icon = &ride_time_icon_data;
        }
        /* right_arrow_icon */
        if (!right_arrow_icon) {
            right_arrow_icon = &right_arrow_icon_data;
        }
        /* left_arrow_icon */
        if (!left_arrow_icon) {
            left_arrow_icon = &left_arrow_icon_data;
        }
        /* tt_high_beam */
        if (!tt_high_beam) {
            tt_high_beam = &tt_high_beam_data;
        }
        /* tt_position_lamp */
        if (!tt_position_lamp) {
            tt_position_lamp = &tt_position_lamp_data;
        }
        /* tt_low_beam */
        if (!tt_low_beam) {
            tt_low_beam = &tt_low_beam_data;
        }
        /* tt_fog_beam */
        if (!tt_fog_beam) {
            tt_fog_beam = &tt_fog_beam_data;
        }
        /* tt_hazard */
        if (!tt_hazard) {
            tt_hazard = &tt_hazard_data;
        }
        /* tt_tpms */
        if (!tt_tpms) {
            tt_tpms = &tt_tpms_data;
        }
        /* tt_oil */
        if (!tt_oil) {
            tt_oil = &tt_oil_data;
        }
        /* tt_engine */
        if (!tt_engine) {
            tt_engine = &tt_engine_data;
        }
        /* tt_abs */
        if (!tt_abs) {
            tt_abs = &tt_abs_data;
        }
        /* tt_turn_left */
        if (!tt_turn_left) {
            tt_turn_left = &tt_turn_left_data;
        }
        /* tt_turn_right */
        if (!tt_turn_right) {
            tt_turn_right = &tt_turn_right_data;
        }
        /* telltale_divider */
        if (!telltale_divider) {
            telltale_divider = &telltale_divider_data;
        }
    }
    #endif

    /*----------------
     * Global styles
     *----------------*/

    /*----------------
     * Subjects
     *----------------*/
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
    check_font(&font_13, "font_13");
    check_font(&font_16, "font_16");
    check_font(&font_24, "font_24");
    check_font(&font_38, "font_38");
    check_font(&font_60, "font_60");
    check_font(&font_92, "font_92");

    /* Register fonts */
    lv_xml_register_font(NULL, "font_13", font_13);
    lv_xml_register_font(NULL, "font_16", font_16);
    lv_xml_register_font(NULL, "font_24", font_24);
    lv_xml_register_font(NULL, "font_38", font_38);
    lv_xml_register_font(NULL, "font_60", font_60);
    lv_xml_register_font(NULL, "font_92", font_92);

    /* Register subjects */

    /* Register callbacks */

    /* Register easing callbacks */
#endif

    /* Register all the global assets so that they won't be created again when globals.xml is parsed.
     * While running in the editor skip this step to update the preview when the XML changes */
#if defined(LV_USE_XML) && LV_USE_XML && !defined(LV_EDITOR_PREVIEW)
    /* Register images */
    lv_xml_register_image(NULL, "speedometer", speedometer);
    lv_xml_register_image(NULL, "needle", needle);
    lv_xml_register_image(NULL, "left_bezel", left_bezel);
    lv_xml_register_image(NULL, "right_bezel", right_bezel);
    lv_xml_register_image(NULL, "bezel_divider", bezel_divider);
    lv_xml_register_image(NULL, "avg_fuel_icon", avg_fuel_icon);
    lv_xml_register_image(NULL, "coolant_temp", coolant_temp);
    lv_xml_register_image(NULL, "battery_icon", battery_icon);
    lv_xml_register_image(NULL, "fuel_bar", fuel_bar);
    lv_xml_register_image(NULL, "ride_time_icon", ride_time_icon);
    lv_xml_register_image(NULL, "right_arrow_icon", right_arrow_icon);
    lv_xml_register_image(NULL, "left_arrow_icon", left_arrow_icon);
    lv_xml_register_image(NULL, "tt_high_beam", tt_high_beam);
    lv_xml_register_image(NULL, "tt_position_lamp", tt_position_lamp);
    lv_xml_register_image(NULL, "tt_low_beam", tt_low_beam);
    lv_xml_register_image(NULL, "tt_fog_beam", tt_fog_beam);
    lv_xml_register_image(NULL, "tt_hazard", tt_hazard);
    lv_xml_register_image(NULL, "tt_tpms", tt_tpms);
    lv_xml_register_image(NULL, "tt_oil", tt_oil);
    lv_xml_register_image(NULL, "tt_engine", tt_engine);
    lv_xml_register_image(NULL, "tt_abs", tt_abs);
    lv_xml_register_image(NULL, "tt_turn_left", tt_turn_left);
    lv_xml_register_image(NULL, "tt_turn_right", tt_turn_right);
    lv_xml_register_image(NULL, "telltale_divider", telltale_divider);
#endif

#if !defined(LV_USE_XML) || LV_USE_XML == 0
    /*--------------------
     *  Permanent screens
     *-------------------*/
    /* If XML is enabled it's assumed that the permanent screens are created
     * manually from XML using lv_xml_create() */
#endif
}

void lvgl_motorcycle_project_set_target(uint32_t target)
{
    lvgl_motorcycle_project_target = target;
}

uint32_t lvgl_motorcycle_project_get_target(void)
{
    return lvgl_motorcycle_project_target;
}

bool lvgl_motorcycle_project_check_target(uint32_t target)
{
    return (lvgl_motorcycle_project_target & target) ? true : false;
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