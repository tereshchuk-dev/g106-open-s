/* Host test of the impulse noise blanker (src/noiseblank.c): `make test-nb` (SEED=n varies the noise).
 * Signal at 48 kHz: complex tone 1 kHz amplitude 0.1 + uniform noise ~0.01, NB level 5.
 *  - without impulses: a quiet signal must barely be blanked (< 1 %), RMS(y - x) < 2 % of the
 *    RMS signal;
 *  - with impulses (0.5 ms = 24 samples, amplitude 5.0, every 4800 samples): max |y| < 0.5 and
 *    the error against the clean signal at least 15 dB better than the run without NB;
 *  - window: a single-sample impulse blanks exactly 15 samples in a row, a 2 ms (96 samples)
 *    impulse blanks at least 96 and at most 144;
 *  - level 0: nb_blank() is always 0. */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "noiseblank.h"

#define FS    48000.0
#define N     48000            /* 1 s */
#define TONE  1000.0
#define AMP   0.1
#define NOISE 0.01
#define LEVEL 5
#define IMP_A 5.0
#define IMP_N 24               /* 0.5 ms */
#define IMP_EVERY 4800         /* 100 ms */

static int fails;

static void check(const char *what, double got, double want, int ok)
{
    printf("%-46s %12.4f (want %s%.4f)  %s\n", what, got, ok ? "" : "not ", want, ok ? "ok" : "FAIL");
    fails += !ok;
}

static uint64_t rng = 88172645463325252ull;
static double urand(void)
{
    rng ^= rng << 13;
    rng ^= rng >> 7;
    rng ^= rng << 17;
    return (rng >> 11) * (1.0 / 9007199254740992.0);
}

/* Complex tone + noise; impulses added when imp_every != 0. */
static void gen(float *xi, float *xq, int with_imp)
{
    for (int n = 0; n < N; n++) {
        double ph = 2 * M_PI * TONE * n / FS;
        xi[n] = (float)(AMP * cos(ph) + NOISE * (2 * urand() - 1));
        xq[n] = (float)(AMP * sin(ph) + NOISE * (2 * urand() - 1));
        if (with_imp && n % IMP_EVERY > 0 && n % IMP_EVERY <= IMP_N) {
            xi[n] += (float)IMP_A;
            xq[n] -= (float)IMP_A;
        }
    }
}

static void run(const float *xi, const float *xq, float *yi, float *yq, nb_t *nb)
{
    nb_reset(nb);
    nb_set_level(nb, LEVEL);
    for (int n = 0; n < N; n++) {
        if (nb_blank(nb, xi[n], xq[n])) {
            yi[n] = yq[n] = 0;
        } else {
            yi[n] = xi[n];
            yq[n] = xq[n];
        }
    }
}

/* max |I|, |Q| over the output. */
static double max_abs(const float *yi, const float *yq)
{
    double m = 0;
    for (int n = 0; n < N; n++) {
        double a = fabs(yi[n]);
        if (a > m) m = a;
        if (fabs(yq[n]) > m) m = fabs(yq[n]);
    }
    return m;
}

static double rms_diff(const float *yi, const float *yq, const float *xi, const float *xq)
{
    double s = 0;
    for (int n = 0; n < N; n++)
        s += (yi[n] - xi[n]) * (yi[n] - xi[n]) + (yq[n] - xq[n]) * (yq[n] - xq[n]);
    return sqrt(s / N);
}

static double rms(const float *xi, const float *xq)
{
    double s = 0;
    for (int n = 0; n < N; n++)
        s += xi[n] * xi[n] + xq[n] * xq[n];
    return sqrt(s / N);
}

int main(int argc, char **argv)
{
    if (argc > 1)
        rng += strtoull(argv[1], 0, 10) * 0x9E3779B97F4A7C15ull;
    printf("nb_test: 48 kHz, tone %.0f Hz amp %.2f + noise %.2f, NB level %d\n", TONE, AMP, NOISE, LEVEL);

    float *xi = malloc(N * sizeof *xi), *xq = malloc(N * sizeof *xq);
    float *yi = malloc(N * sizeof *yi), *yq = malloc(N * sizeof *yq);
    float *ci = malloc(N * sizeof *ci), *cq = malloc(N * sizeof *cq);   /* clean signal */
    float *bi = malloc(N * sizeof *bi), *bq = malloc(N * sizeof *bq);   /* run without NB */
    nb_t nb;

    /* Clean reference: the same tone, no noise, no impulses. */
    for (int n = 0; n < N; n++) {
        double ph = 2 * M_PI * TONE * n / FS;
        ci[n] = (float)(AMP * cos(ph));
        cq[n] = (float)(AMP * sin(ph));
    }

    /* 1. No impulses: the blanker must stay out of the way. */
    gen(xi, xq, 0);
    run(xi, xq, yi, yq, &nb);
    int blanked = 0;
    for (int n = 0; n < N; n++)
        blanked += yi[n] == 0 && yq[n] == 0;
    double frac = (double)blanked / N;
    check("no impulses: blanked fraction < 1 %", 100 * frac, 1.0, frac < 0.01);
    double err = rms_diff(yi, yq, xi, xq), sig = rms(xi, xq);
    check("no impulses: RMS(y - x) / RMS(x) < 2 %", 100 * err / sig, 2.0, err < 0.02 * sig);

    /* 2. Impulses: output stuck flat, much closer to the clean signal than without NB. */
    gen(xi, xq, 1);
    run(xi, xq, yi, yq, &nb);
    double mo = max_abs(yi, yq);
    check("impulses: max |y| < 0.5", mo, 0.5, mo < 0.5);
    /* Error against the clean tone: with NB vs. raw bypass of the same input (no blanking). */
    for (int n = 0; n < N; n++) {
        bi[n] = xi[n];
        bq[n] = xq[n];
    }
    double e0 = rms_diff(bi, bq, ci, cq), e1 = rms_diff(yi, yq, ci, cq);
    double gain = 20 * log10(e0 / e1);
    printf("impulses: error vs clean: %.4f without NB, %.4f with NB -> %.1f dB better\n", e0, e1, gain);
    check("impulses: error better than bypass by >= 15 dB", gain, 15.0, gain >= 15.0);

    /* 3. Window lengths. */
    memset(xi, 0, N * sizeof *xi);
    memset(xq, 0, N * sizeof *xq);
    for (int n = 0; n < N; n++) {
        double ph = 2 * M_PI * TONE * n / FS;
        xi[n] = (float)(0.1 * cos(ph));
        xq[n] = (float)(0.1 * sin(ph));
    }
    /* Let the envelope estimate settle (4800 samples, 10 time constants) before the impulse. */
    for (int n = 0; n < 4800; n++)
        nb_blank(&nb, xi[n], xq[n]);
    xi[2400] += (float)IMP_A;
    xq[2400] -= (float)IMP_A;
    int run_len = 0, first = -1;
    for (int n = 0; n < N; n++)
        if (nb_blank(&nb, xi[n], xq[n])) {
            if (first < 0) first = n;
            run_len++;
        } else if (first >= 0) {
            break;
        }
    check("1-sample impulse: blanked run = 15", run_len, NB_MIN, run_len == NB_MIN);

    /* 2 ms impulse (96 samples). */
    nb_reset(&nb);
    nb_set_level(&nb, LEVEL);
    memset(xi, 0, N * sizeof *xi);
    memset(xq, 0, N * sizeof *xq);
    for (int n = 0; n < N; n++) {
        double ph = 2 * M_PI * TONE * n / FS;
        xi[n] = (float)(0.1 * cos(ph));
        xq[n] = (float)(0.1 * sin(ph));
    }
    for (int n = 0; n < 4800; n++)
        nb_blank(&nb, xi[n], xq[n]);
    for (int k = 0; k < 96; k++) {
        xi[2400 + k] += (float)IMP_A;
        xq[2400 + k] -= (float)IMP_A;
    }
    run_len = 0;
    first = -1;
    for (int n = 0; n < N; n++)
        if (nb_blank(&nb, xi[n], xq[n])) {
            if (first < 0) first = n;
            run_len++;
        } else if (first >= 0) {
            break;
        }
    int wok = run_len >= 96 && run_len <= NB_MAX;
    check("2 ms impulse: window 96..144", run_len, 96, wok);

    /* 4. Level 0: off, always 0. */
    nb_reset(&nb);
    nb_set_level(&nb, 0);
    int nz = 0;
    for (int n = 0; n < N; n++)
        nz += nb_blank(&nb, (float)IMP_A, (float)-IMP_A);
    check("level 0: nb_blank always 0", nz, 0, nz == 0);

    free(xi); free(xq); free(yi); free(yq); free(ci); free(cq); free(bi); free(bq);
    printf(fails ? "%d FAILED\n" : "all ok\n", fails);
    return fails != 0;
}
