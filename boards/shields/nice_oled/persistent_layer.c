/*
 * Copyright (c) 2026 caophuoclong
 *
 * SPDX-License-Identifier: MIT
 */

#include <zephyr/kernel.h>
#include <zephyr/init.h>
#include <zephyr/settings/settings.h>
#include <zephyr/logging/log.h>

#include <zmk/event_manager.h>
#include <zmk/events/layer_state_changed.h>
#include <zmk/keymap.h>

LOG_MODULE_REGISTER(persistent_layer, CONFIG_ZMK_LOG_LEVEL);

#define PERSIST_LAYER_ID ((zmk_keymap_layer_id_t)CONFIG_NICE_OLED_PERSISTENT_LAYER_ID)

static bool persisted_state;

static int persistent_layer_settings_set(const char *name, size_t len, settings_read_cb read_cb,
                                          void *cb_arg) {
    const char *next;

    if (settings_name_steq(name, "state", &next) && !next) {
        if (len != sizeof(persisted_state)) {
            return -EINVAL;
        }

        int rc = read_cb(cb_arg, &persisted_state, sizeof(persisted_state));
        if (rc < 0) {
            return rc;
        }

        if (persisted_state) {
            zmk_keymap_layer_activate(PERSIST_LAYER_ID, false);
        }

        return 0;
    }

    return -ENOENT;
}

static struct settings_handler persistent_layer_settings_handler = {
    .name = "persist_layer",
    .h_set = persistent_layer_settings_set,
};

static int persistent_layer_event_listener(const zmk_event_t *eh) {
    const struct zmk_layer_state_changed *ev = as_zmk_layer_state_changed(eh);

    if (ev == NULL || ev->layer != PERSIST_LAYER_ID || ev->state == persisted_state) {
        return ZMK_EV_EVENT_BUBBLE;
    }

    persisted_state = ev->state;
    settings_save_one("persist_layer/state", &persisted_state, sizeof(persisted_state));

    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(persistent_layer, persistent_layer_event_listener);
ZMK_SUBSCRIPTION(persistent_layer, zmk_layer_state_changed);

static int persistent_layer_init(void) {
    return settings_register(&persistent_layer_settings_handler);
}

SYS_INIT(persistent_layer_init, APPLICATION, CONFIG_APPLICATION_INIT_PRIORITY);
