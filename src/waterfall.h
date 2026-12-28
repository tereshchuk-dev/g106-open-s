/* Waterfall: a 2D history of the spectrum scope (2D "водопад"), shown in BIG SCOPE when the
 * own WATERFALL setting is on. One row every WF_MS from the current scope columns, WF_ROWS rows
 * deep, drawn as ordered (Bayer) dithering in the 14-row strip under the scope. Noise floor is
 * clamped: values at or below WF_FLOOR stay black, then each WF_STEP of amplitude adds one of
 * the 4 Bayer intensity levels (1=25%, 2=50%, 3=75%, 4=100%). */
#ifndef WATERFALL_H
#define WATERFALL_H

#include <stdint.h>

#define WF_ROWS 16
#define WF_MS   200

/* Call from the main loop when the spectrum frame is fresh. */
void waterfall_poll(uint32_t now_ms);
/* Draw up to WF_ROWS rows starting at y0. Row 0 is the newest one. */
void waterfall_draw(int y0, int h);

#endif
