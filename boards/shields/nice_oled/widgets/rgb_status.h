#pragma once

#include <lvgl.h>

#include "util.h"

// Re-reads the current underglow values into `state`, returning true when any
// of them changed since the previous read (i.e. the canvas needs redrawing).
bool rgb_status_refresh(struct status_state *state);

void draw_rgb_status(lv_obj_t *canvas, const struct status_state *state);
