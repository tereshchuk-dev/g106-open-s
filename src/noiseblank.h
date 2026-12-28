/* Own impulse noise blanker (NB, stock has none): a sample-domain blanker on the 48 kHz I/Q
 * front end of audio.c, see noiseblank.c. Pure logic (no hardware), host-tested by
 * `make test-nb` (tools/nb_test.c). */
#ifndef NOISEBLANK_H
#define NOISEBLANK_H

#define NB_LEVEL_MAX     10             /* levels 1..10 (settings.h has the same value) */
#define NB_LEVEL_DEFAULT 5
#define NB_MIN           15             /* blanking window: 0.31 ms at 48 kHz */
#define NB_MAX           144            /* longest blanking window: 3 ms */

typedef struct {
    float env;          /* envelope estimate, e = |I| + |Q| */
    float k;            /* threshold factor, 0 = off (level 0) */
    int left;           /* samples still to blank in the window */
    int age;            /* samples since the window started */
} nb_t;

void nb_reset(nb_t *n);                 /* env, left, age = 0 (k is kept) */
void nb_set_level(nb_t *n, int level);  /* 0 = off, 1..NB_LEVEL_MAX: k = 1.5 + 0.5 * level */
/* 1 = blank this sample (the caller drops it), 0 = pass it. */
int nb_blank(nb_t *n, float i, float q);

#endif
