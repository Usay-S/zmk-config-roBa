/*
 * SPDX-License-Identifier: MIT
 *
 * Pointer CPI that can be changed at runtime and survives a power cycle.
 * The driver applies the value on the next motion report.
 */

#include <zephyr/kernel.h>
#include <zephyr/settings/settings.h>
#include <zephyr/logging/log.h>

#include "pmw3610_cpi.h"

LOG_MODULE_DECLARE(pmw3610, CONFIG_INPUT_LOG_LEVEL);

#define CPI_STEP 200

BUILD_ASSERT(CONFIG_PMW3610_CPI_MIN <= CONFIG_PMW3610_CPI_MAX,
             "PMW3610_CPI_MIN must not exceed PMW3610_CPI_MAX");

static uint32_t move_cpi = CONFIG_PMW3610_CPI;

uint32_t pmw3610_get_move_cpi(void) { return move_cpi; }

#if IS_ENABLED(CONFIG_SETTINGS)
static int cpi_settings_set(const char *name, size_t len, settings_read_cb read_cb, void *cb_arg) {
    const char *next;

    if (!settings_name_steq(name, "cpi", &next) || next) {
        return -ENOENT;
    }

    uint32_t saved;
    if (len != sizeof(saved)) {
        return -EINVAL;
    }

    int rc = read_cb(cb_arg, &saved, sizeof(saved));
    if (rc < 0) {
        return rc;
    }

    // ignore a value that no longer fits the configured range
    if (saved >= CONFIG_PMW3610_CPI_MIN && saved <= CONFIG_PMW3610_CPI_MAX &&
        saved % CPI_STEP == 0) {
        move_cpi = saved;
    }

    return 0;
}

SETTINGS_STATIC_HANDLER_DEFINE(pmw3610, "pmw3610", NULL, cpi_settings_set, NULL, NULL);

static void cpi_save_work_handler(struct k_work *work) {
    uint32_t cpi = move_cpi;
    int err = settings_save_one("pmw3610/cpi", &cpi, sizeof(cpi));
    if (err) {
        LOG_ERR("Failed to save CPI: %d", err);
    }
}

static K_WORK_DELAYABLE_DEFINE(cpi_save_work, cpi_save_work_handler);
#endif

void pmw3610_adjust_move_cpi(int32_t step) {
    uint32_t cpi = CLAMP((int32_t)move_cpi + step, CONFIG_PMW3610_CPI_MIN, CONFIG_PMW3610_CPI_MAX);

    if (cpi == move_cpi) {
        return;
    }

    move_cpi = cpi;
    LOG_INF("Pointer CPI is now %u", cpi);

#if IS_ENABLED(CONFIG_SETTINGS)
    k_work_reschedule(&cpi_save_work, K_MSEC(CONFIG_ZMK_SETTINGS_SAVE_DEBOUNCE));
#endif
}
