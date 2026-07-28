#include "rgb_status.h"

#include <stdio.h>
#include <zephyr/kernel.h>

#include <fonts.h>
#include <zmk/rgb_underglow.h>

/**
 * The underglow behavior is BEHAVIOR_LOCALITY_GLOBAL and its relative commands
 * are converted to absolute ones before being forwarded, so the peripheral
 * runs its own rgb_underglow with the same values as the central. That means
 * this widget can just read the local state - no split communication needed.
 *
 * ZMK exposes no getter for the full state, but the calc_* helpers are pure:
 * they copy the current state and apply a step of `direction`, so passing 0
 * reads the current value back unchanged.
 */

// Mirrors ZMK's private enum rgb_underglow_effect ordering. Anything past
// SWRL only exists on forks that add extra effects; an out of range index
// falls back to the first name rather than reading past the array.
static const char *const effect_names[] = {"SOLID", "BRTH", "SPEC", "SWRL", "CHSE",
                                           "TWNK",  "FIRE", "GRAD", "NAME", "LOCT", "BITS"};

#if IS_ENABLED(CONFIG_NICE_OLED_WIDGET_RGB_STATUS_FONT_16)
#define RGB_STATUS_FONT &pixel_operator_mono_16
#elif IS_ENABLED(CONFIG_NICE_OLED_WIDGET_RGB_STATUS_FONT_8)
#define RGB_STATUS_FONT &pixel_operator_mono_8
#else
#define RGB_STATUS_FONT &pixel_operator_mono_12
#endif

bool rgb_status_refresh(struct status_state *state) {
    bool on = false;
    zmk_rgb_underglow_get_state(&on);

    struct zmk_led_hsb color = zmk_rgb_underglow_calc_hue(0);
    int effect = zmk_rgb_underglow_calc_effect(0);

    if (effect < 0 || effect >= ARRAY_SIZE(effect_names)) {
        effect = 0;
    }

    if (state->rgb_on == on && state->rgb_hue == color.h && state->rgb_sat == color.s &&
        state->rgb_brt == color.b && state->rgb_effect == effect) {
        return false;
    }

    state->rgb_on = on;
    state->rgb_hue = color.h;
    state->rgb_sat = color.s;
    state->rgb_brt = color.b;
    state->rgb_effect = effect;

    return true;
}

void draw_rgb_status(lv_obj_t *canvas, const struct status_state *state) {
    lv_draw_label_dsc_t label_dsc;
    init_label_dsc(&label_dsc, LVGL_FOREGROUND, RGB_STATUS_FONT, LV_TEXT_ALIGN_LEFT);

    const lv_coord_t x = CONFIG_NICE_OLED_WIDGET_RGB_STATUS_CUSTOM_X;
    const lv_coord_t y = CONFIG_NICE_OLED_WIDGET_RGB_STATUS_CUSTOM_Y;
    const lv_coord_t line = CONFIG_NICE_OLED_WIDGET_RGB_STATUS_LINE_HEIGHT;
    const lv_coord_t w = CANVAS_WIDTH - x;

    if (!state->rgb_on) {
        lv_canvas_draw_text(canvas, x, y, w, &label_dsc, "RGB");
        lv_canvas_draw_text(canvas, x, y + line, w, &label_dsc, "OFF");
        return;
    }

    char text[12] = {};

    snprintf(text, sizeof(text), "H%u", state->rgb_hue);
    lv_canvas_draw_text(canvas, x, y, w, &label_dsc, text);

    snprintf(text, sizeof(text), "S%u", state->rgb_sat);
    lv_canvas_draw_text(canvas, x, y + line, w, &label_dsc, text);

    snprintf(text, sizeof(text), "B%u", state->rgb_brt);
    lv_canvas_draw_text(canvas, x, y + (line * 2), w, &label_dsc, text);

    lv_canvas_draw_text(canvas, x, y + (line * 3), w, &label_dsc,
                        effect_names[state->rgb_effect]);
}
