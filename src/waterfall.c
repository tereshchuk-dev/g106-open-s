/* Waterfall: 2D history of the spectrum scope. */
#include "stm32f4.h"
#include "display.h"
#include "spectrum.h"
#include "waterfall.h"

static uint8_t wf[WF_ROWS][SCOPE_COLS] __attribute__((section(".ccm")));
static uint8_t head;
static uint32_t last_ms;

void waterfall_poll(uint32_t now_ms)
{
    if (last_ms != 0 && now_ms - last_ms < WF_MS)
        return;
    last_ms = now_ms;
    head = (uint8_t)((head + 1) % WF_ROWS);
    const uint16_t *cols = spectrum_columns();
    for (int c = 0; c < SCOPE_COLS; c++) {
        uint16_t v = cols[c];
        wf[head][c] = (uint8_t)(v > 255 ? 255 : v);
    }
}

#define WF_STEP  4

/* own: adaptive floor — median of the newest row's columns + 4 */
static int wf_floor(void)
{
    uint8_t tmp[SCOPE_COLS];
    for (int c = 0; c < SCOPE_COLS; c++)
        tmp[c] = wf[head][c];
    for (int i = 1; i < SCOPE_COLS; i++) {
        uint8_t x = tmp[i];
        int j = i;
        while (j > 0 && tmp[j - 1] > x) { tmp[j] = tmp[j - 1]; j--; }
        tmp[j] = x;
    }
    return tmp[SCOPE_COLS / 2] + 4;
}

void waterfall_draw(int y0, int h)
{
    static const uint8_t bayer[2][2] = {{0, 2}, {3, 1}};
    int floor = wf_floor();
    if (h > WF_ROWS)
        h = WF_ROWS;
    for (int i = 0; i < h; i++) {
        const uint8_t *row = wf[(head - i + WF_ROWS) % WF_ROWS];
        int y = y0 + i;
        for (int x = 0; x < SCOPE_COLS; x++) {
            int v = (int)row[x] - floor;
            int t = v > 0 ? v / WF_STEP : 0;
            if (t > 4)
                t = 4;
            if (bayer[y & 1][x & 1] < t)
                lcd_pixel(x, y, true);
        }
    }
}
