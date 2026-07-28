#include "name_tag.h"

#include <zephyr/kernel.h>

#include <fonts.h>

#if IS_ENABLED(CONFIG_NICE_OLED_WIDGET_NAME_TAG_FONT_16)
#define NAME_TAG_FONT &pixel_operator_mono_16
#elif IS_ENABLED(CONFIG_NICE_OLED_WIDGET_NAME_TAG_FONT_8)
#define NAME_TAG_FONT &pixel_operator_mono_8
#else
#define NAME_TAG_FONT &pixel_operator_mono_12
#endif

void draw_name_tag(lv_obj_t *canvas) {
    lv_draw_label_dsc_t label_dsc;
    init_label_dsc(&label_dsc, LVGL_FOREGROUND, NAME_TAG_FONT, LV_TEXT_ALIGN_LEFT);

    const lv_coord_t x = CONFIG_NICE_OLED_WIDGET_NAME_TAG_CUSTOM_X;

    lv_canvas_draw_text(canvas, x, CONFIG_NICE_OLED_WIDGET_NAME_TAG_CUSTOM_Y, CANVAS_WIDTH - x,
                        &label_dsc, CONFIG_NICE_OLED_WIDGET_NAME_TAG_TEXT);
}
