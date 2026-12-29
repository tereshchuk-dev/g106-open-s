/* Waterfall: 2D history of the spectrum scope. */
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
