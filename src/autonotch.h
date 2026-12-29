/* Automatic notch detector: narrow stable peak in the FFT spectrum (no hardware). */
#ifndef AUTONOTCH_H
#define AUTONOTCH_H

#include <stdint.h>

#define AN_BIN_HZ  46.875f          /* 48000 / 1024 */
#define AN_DMIN    3                /* 140.6 Hz */
#define AN_DMAX    64               /* 3000 Hz */
#define AN_STABLE  24               /* frames, ~0.5 s */
#define AN_RELEASE 70               /* frames, ~1.5 s without a peak */
#define AN_THRESH  3.981f           /* 12 dB over the median */

typedef struct {
    int16_t bin;
    uint16_t cnt, silence;
    float hz;
} auto_notch_t;

/* One FFT spectrum frame (sign +1 = USB/UD, -1 = LSB/LD).
 * Returns 0 = no change, > 0 = new notch frequency (Hz), < 0 = release the notch. */
float auto_notch_feed(auto_notch_t *s, const float *spec, int n, int sign);

#endif
