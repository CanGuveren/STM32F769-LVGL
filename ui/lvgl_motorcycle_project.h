/**
 * @file lvgl_motorcycle_project.h
 */

#ifndef LVGL_PRO_LVGL_MOTORCYCLE_PROJECT_H
#define LVGL_PRO_LVGL_MOTORCYCLE_PROJECT_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      DEFINES
 *********************/

/* Target(s) select at startup: one or more LVGL_MOTORCYCLE_PROJECT_TARGET_* values OR-ed together. */
#ifndef LVGL_MOTORCYCLE_PROJECT_COMPILE_TARGET
#define LVGL_MOTORCYCLE_PROJECT_COMPILE_TARGET LVGL_MOTORCYCLE_PROJECT_TARGET_ALL
#endif

/*********************
 *      INCLUDES
 *********************/

#include "lvgl_motorcycle_project_gen.h"

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL VARIABLES
 **********************/

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * Initialize the component library
 */
void lvgl_motorcycle_project_init(const char * asset_path);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_LVGL_MOTORCYCLE_PROJECT_H*/