/* Host test of the automatic 50 Hz mains hum notch (RBJ band-stop, FS 16000, Q 20).
 * Same coefficients and biquad as src/audio.c (notch_design / bq_run).
 *  - 50 Hz sine suppressed by at least 30 dB;
 *  - 300 Hz and 1000 Hz sines attenuated by at most 0.5 dB;
 *  - with the notch off (bypass) the 50 Hz sine passes unchanged. */
#include <math.h>
#include <stdio.h>

#define FS     16000.0
#define N      16000            /* 1 s */
#define HZ     50.0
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

/* RMS in dB of the last N samples of a tone at hz through the biquad (or bypass). */
static double tone_db(float hz, int bypass)
{
    notch_t n;
    notch_design(&n, (float)HZ, (float)Q);
    double acc_in = 0, acc_out = 0;
    for (int k = 0; k < N; k++) {
        float x = (float)(AMP * sin(2.0 * M_PI * hz * k / FS));
        float y = bypass ? x : bq_run(&n, x);
        if (k >= N / 2) {               /* skip the transient */
            acc_in += (double)x * x;
            acc_out += (double)y * y;
        }
    }
    return 10.0 * log10(acc_out / acc_in);
}

int main(void)
{
    double d50 = tone_db(HZ, 0);
    check("50 Hz sine suppressed", -d50, 1e9, d50 <= -30.0);

    double d300 = tone_db(300.0, 0);
    check("300 Hz sine attenuated", -d300, 0.5, fabs(d300) <= 0.5);

    double d1000 = tone_db(1000.0, 0);
    check("1000 Hz sine attenuated", -d1000, 0.5, fabs(d1000) <= 0.5);

    double d_bypass = tone_db(HZ, 1);
    check("50 Hz sine, bypass", -d_bypass, 1e9, fabs(d_bypass) <= 1e-6);

    printf(fails ? "%d FAILED\n" : "all ok\n", fails);
    return fails != 0;
}
