#pragma once

#include <stdint.h>

/* CPI currently selected for pointer movement (scroll and snipe are not affected). */
uint32_t pmw3610_get_move_cpi(void);

/* Change the pointer CPI by step, clamped to the configured range, and save it. */
void pmw3610_adjust_move_cpi(int32_t step);
