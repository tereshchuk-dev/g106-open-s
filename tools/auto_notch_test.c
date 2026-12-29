/* Host test of the automatic notch detector (src/autonotch.c): `make test-auto`.
 * Synthetic FFT spectra: flat noise, a narrow peak (24 frames to tune, release after 70 silent
 * frames), LSB side and a jumping peak that never qualifies. */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "autonotch.h"

#define N 1024

static int fails;

static void check(const char *what, int ok)
{
    printf("%-52s %s\n", what, ok ? "ok" : "FAIL");
    fails += !ok;
}

static void flat(float *spec)
{
    for (int k = 0; k < N; k++)
        spec[k] = 1.0f;
}

int main(void)
{
    float spec[N];
    auto_notch_t an;
    float f;
    int ok, i;

    /* flat noise: no candidate ever */
    memset(&an, 0, sizeof an);
    flat(spec);
    ok = 1;
    for (i = 0; i < 100; i++)
        if (auto_notch_feed(&an, spec, N, 1) != 0.0f)
            ok = 0;
    check("flat noise 100 frames -> 0", ok);

    /* USB peak at bin 512+21 = 984.4 Hz: silent for 23 frames, tunes on the 24th */
    memset(&an, 0, sizeof an);
    flat(spec);
    spec[N / 2 + 21] = 50.0f;
    ok = 1;
    for (i = 1; i < AN_STABLE; i++)
        if (auto_notch_feed(&an, spec, N, 1) != 0.0f)
            ok = 0;
    check("peak bin 512+21: 0 for the first 23 frames", ok);
    f = auto_notch_feed(&an, spec, N, 1);
    printf("  tuned %.2f Hz (want ~984)\n", f);
    ok = f > 984.4f - 40.0f && f < 984.4f + 40.0f;
    check("24th frame tunes ~984 Hz", ok);

    /* same peak continues: no retune */
    ok = 1;
    for (i = 0; i < 10; i++)
        if (auto_notch_feed(&an, spec, N, 1) != 0.0f)
            ok = 0;
    check("next 10 frames with the same peak -> 0", ok);

    /* peak gone: 70 silent frames, release on the 71st (or later) */
    flat(spec);
    ok = 1;
    for (i = 0; i < AN_RELEASE; i++)
        if (auto_notch_feed(&an, spec, N, 1) != 0.0f)
            ok = 0;
    check("peak removed: 0 for 70 frames", ok);
    f = auto_notch_feed(&an, spec, N, 1);
    check("71st frame releases the notch (<0)", f < 0.0f);

    /* LSB (sign -1), peak at 512-30: 1406 Hz */
    memset(&an, 0, sizeof an);
    flat(spec);
    spec[N / 2 - 30] = 50.0f;
    ok = 1;
    for (i = 1; i < AN_STABLE; i++)
        if (auto_notch_feed(&an, spec, N, -1) != 0.0f)
            ok = 0;
    f = auto_notch_feed(&an, spec, N, -1);
    printf("  tuned %.2f Hz (want ~1406)\n", f);
    ok = ok && f > 1406.25f - 40.0f && f < 1406.25f + 40.0f;
    check("LSB peak bin 512-30: tuned on the 24th frame ~1406 Hz", ok);

    /* jumping peak: a different bin every frame, no stability */
    memset(&an, 0, sizeof an);
    ok = 1;
    for (i = 0; i < 100; i++) {
        flat(spec);
        static const int jump[3] = {10, 40, 20};
        spec[N / 2 + jump[i % 3]] = 50.0f;
        if (auto_notch_feed(&an, spec, N, 1) != 0.0f)
            ok = 0;
    }
    check("jumping peak 100 frames -> 0", ok);

    printf(fails ? "%d FAILED\n" : "all ok\n", fails);
    return fails != 0;
}
