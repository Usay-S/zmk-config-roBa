/*
 * SPDX-License-Identifier: MIT
 *
 * Keeps a layer active while key output goes to one Bluetooth profile.
 * Following the output, rather than the BT_SEL key, also covers waking from
 * deep sleep. Layer changes are watched because "&to 0" turns the layer off.
 */

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include <zmk/endpoints.h>
#include <zmk/event_manager.h>
#include <zmk/events/endpoint_changed.h>
#include <zmk/events/layer_state_changed.h>
#include <zmk/keymap.h>

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

#define PROFILE CONFIG_ROBA_PROFILE_LAYER_PROFILE
#define LAYER CONFIG_ROBA_PROFILE_LAYER_LAYER

BUILD_ASSERT(LAYER > 0 && LAYER < ZMK_KEYMAP_LAYERS_LEN, "Invalid profile layer");

static int profile_layer_listener(const zmk_event_t *eh) {
    struct zmk_endpoint_instance output = zmk_endpoints_selected();
    bool wanted = output.transport == ZMK_TRANSPORT_BLE && output.ble.profile_index == PROFILE;

    if (wanted != zmk_keymap_layer_active(LAYER)) {
        if (wanted) {
            zmk_keymap_layer_activate(LAYER);
        } else {
            zmk_keymap_layer_deactivate(LAYER);
        }
    }

    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(profile_layer, profile_layer_listener);
ZMK_SUBSCRIPTION(profile_layer, zmk_endpoint_changed);
ZMK_SUBSCRIPTION(profile_layer, zmk_layer_state_changed);
