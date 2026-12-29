/* Host test of the automatic mains hum notch (RBJ band-stop, FS 16000, Q 20)
 * for both mains frequencies, 50 Hz and 60 Hz.
 * Same coefficients and biquad as src/audio.c (notch_design / bq_run).
 *  - the mains tone is suppressed by at least 30 dB;
 *  - 300 Hz and 1000 Hz sines are attenuated by at most 0.5 dB;
 *  - the other mains tone (60 Hz through the 50 Hz notch and vice versa)
 *    is left untouched, |delta| <= 0.5 dB;
 *  - with the notch off (bypass) the mains tone passes unchanged. */
#include <math.h>
#include <stdio.h>

#define FS     16000.0
#define N      16000            /* 1 s */
#define Q      20.0
#define AMP    1.0

typedef struct { float b0, b1, b2, a1, a2, x1, x2, y1, y2; } notch_t;

static void notch_design(notch_t *n, float hz, float q)
{
    float w0 = 2 * (float)M_PI * hz / (float)FS;
    float cw = cosf(w0), sw = sinf(w0);
    float alpha = sw / (2.0f * q);
    float a0 = 1.0f + alpha;
    n->b0 = 1.0f / a0;
    n->b1 = -2.0f * cw / a0;
    n->b2 = 1.0f / a0;
    n->a1 = -2.0f * cw / a0;
    n->a2 = (1.0f - alpha) / a0;
    n->x1 = n->x2 = n->y1 = n->y2 = 0;
}

static float bq_run(notch_t *n, float x)
{
    float y = n->b0 * x + n->b1 * n->x1 + n->b2 * n->x2 - n->a1 * n->y1 - n->a2 * n->y2;
    n->x2 = n->x1; n->x1 = x;
    n->y2 = n->y1; n->y1 = y;
    return y;
}

static int fails;

static void check(const char *what, double got, double lim, int ok)
{
    printf("%-46s %12.4f dB (want <= %6.2f)  %s\n", what, got, lim, ok ? "ok" : "FAIL");
    fails += !ok;
}

/* RMS in dB of the last N samples of a tone at tone_hz through a notch
 * designed at notch_hz (or bypass). */
static double tone_db(float tone_hz, float notch_hz, int bypass)
{
    notch_t n;
    notch_design(&n, notch_hz, (float)Q);
    double acc_in = 0, acc_out = 0;
    for (int k = 0; k < N; k++) {
        float x = (float)(AMP * sin(2.0 * M_PI * tone_hz * k / FS));
        float y = bypass ? x : bq_run(&n, x);
        if (k >= N / 2) {               /* skip the transient */
            acc_in += (double)x * x;
            acc_out += (double)y * y;
        }
    }
    return 10.0 * log10(acc_out / acc_in);
}

/* One mains frequency: notch at notch_hz suppresses itself, passes 300/1000 Hz
 * and the other mains frequency, and bypasses when off. */
static void test_mains(float notch_hz, float other_hz, const char *tag)
{
    char what[64];

    double d_mains = tone_db(notch_hz, notch_hz, 0);
    snprintf(what, sizeof what, "%.0f Hz sine suppressed (%s)", notch_hz, tag);
    check(what, -d_mains, 1e9, d_mains <= -30.0);

    double d300 = tone_db(300.0f, notch_hz, 0);
    snprintf(what, sizeof what, "300 Hz sine attenuated (%s)", tag);
    check(what, -d300, 0.5, fabs(d300) <= 0.5);

    double d1000 = tone_db(1000.0f, notch_hz, 0);
    snprintf(what, sizeof what, "1000 Hz sine attenuated (%s)", tag);
    check(what, -d1000, 0.5, fabs(d1000) <= 0.5);

    double d_other = tone_db(other_hz, notch_hz, 0);
    snprintf(what, sizeof what, "%.0f Hz sine through %.0f Hz notch (%s)", other_hz, notch_hz, tag);
    check(what, -d_other, 0.5, fabs(d_other) <= 0.5);

    double d_bypass = tone_db(notch_hz, notch_hz, 1);
    snprintf(what, sizeof what, "%.0f Hz sine, bypass (%s)", notch_hz, tag);
    check(what, -d_bypass, 1e9, fabs(d_bypass) <= 1e-6);
}

int main(void)
{
    test_mains(50.0f, 60.0f, "50 Hz notch");
    test_mains(60.0f, 50.0f, "60 Hz notch");

    printf(fails ? "%d FAILED\n" : "all ok\n", fails);
    return fails != 0;
}
