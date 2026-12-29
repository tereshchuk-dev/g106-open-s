/* Automatic notch detector: narrow stable peak in the FFT spectrum.
 * Audio frequency is |bin - n/2| * AN_BIN_HZ, same side of the LO as the selected sideband. */
#include <math.h>
#include <stdlib.h>
#include "autonotch.h"

#define AN_NBINS 62                 /* AN_DMAX - AN_DMIN + 1 */

float auto_notch_feed(auto_notch_t *s, const float *spec, int n, int sign)
{
    int n2 = n / 2;
    float v[AN_NBINS];
    int dmax = AN_DMIN;
    for (int d = AN_DMIN; d <= AN_DMAX; d++) {
        int i = d - AN_DMIN;
        v[i] = spec[n2 + sign * d];
        if (d == AN_DMIN || v[i] > v[dmax - AN_DMIN])
            dmax = d;
    }
    int k = n2 + sign * dmax;
    /* median of the band: insertion sort of a copy */
    for (int i = 1; i < AN_NBINS; i++) {
        float t = v[i];
        int j = i - 1;
        while (j >= 0 && v[j] > t) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = t;
    }
    float med = v[AN_NBINS / 2];

    if (med > 0.0f && spec[k] >= med * AN_THRESH) {
        if (s->cnt > 0 && abs((int)s->bin - k) <= 1) {
            if (s->cnt < 65000)
                s->cnt++;
        } else {
            s->bin = (int16_t)k;
            s->cnt = 1;
        }
        s->silence = 0;
    } else {
        if (s->silence < 0xFFFFu)
            s->silence++;
        if (s->silence > AN_RELEASE && s->hz > 0.0f) {
            s->hz = 0.0f;
            s->cnt = 0;
            s->bin = -1;
            return -1.0f;
        }
    }

    /* tune only from a current candidate: a silent frame keeps the last notch */
    if (s->silence == 0 && s->cnt >= AN_STABLE && k > 0 && k < n - 1) {
        /* parabolic interpolation of the log peak */
        float a = logf(spec[k - 1] + 1e-30f);
        float b = logf(spec[k] + 1e-30f);
        float c = logf(spec[k + 1] + 1e-30f);
        float den = a - 2.0f * b + c;
        float delta = fabsf(den) > 1e-20f ? 0.5f * (a - c) / den : 0.0f;
        if (delta < -0.5f)
            delta = -0.5f;
        else if (delta > 0.5f)
            delta = 0.5f;
        float hz = fabsf((float)k + delta - (float)n2) * AN_BIN_HZ;
        if (hz < 100.0f)
            hz = 100.0f;
        else if (hz > 3000.0f)
            hz = 3000.0f;
        if (s->hz <= 0.0f || fabsf(hz - s->hz) > 2.0f) {
            s->hz = hz;
            return hz;
        }
    }
    return 0.0f;
}
