/* Own impulse noise blanker, see noiseblank.h.
 *
 * Works on the 48 kHz front-end I/Q, before the decimation: an impulse is usually a handful of
 * samples wide, so it has to be caught at the full rate. The envelope is e = |I| + |Q|; the slow
 * estimate env follows the signal between impulses:
 *  - e > env * k starts a window of NB_MIN samples (first sample counted) and blanks it;
 *  - the window blanks at once (left samples to go), and extends itself to NB_MIN again while
 *    the impulse is still above the threshold, but the whole window never grows past NB_MAX;
 *  - otherwise env approaches e with the time constant 1 / 0.002 = 500 samples (10.4 ms).
 * Level 0 sets k = 0: the blanker is off and costs one compare per sample. */
#include <math.h>
#include "noiseblank.h"

#define NB_ENV_A 0.002f

void nb_reset(nb_t *n)
{
    n->env = 0;
    n->left = 0;
    n->age = 0;
}

void nb_set_level(nb_t *n, int level)
{
    if (level <= 0) {
        n->k = 0;
        return;
    }
    if (level > NB_LEVEL_MAX)
        level = NB_LEVEL_MAX;
    n->k = 1.5f + 0.5f * (float)level;
}

int nb_blank(nb_t *n, float i, float q)
{
    float k = n->k;
    if (k == 0)
        return 0;
    float e = fabsf(i) + fabsf(q);
    if (n->left > 0) {
        n->left--;
        n->age++;
        if (e > n->env * k && n->age + NB_MIN <= NB_MAX)
            n->left = NB_MIN;
        return 1;
    }
    if (n->env == 0) {
        n->env = e;
        return 0;
    }
    if (e > n->env * k) {
        n->left = NB_MIN - 1;
        n->age = 1;
        return 1;
    }
    n->env += (e - n->env) * NB_ENV_A;
    return 0;
}
