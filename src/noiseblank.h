/* Impulse noise blanker. */
#ifndef NOISEBLANK_H
#define NOISEBLANK_H

#define NB_LEVEL_MAX     10
#define NB_LEVEL_DEFAULT 5
#define NB_MIN           15
#define NB_MAX           144

typedef struct {
    float env;
    float k;
    int left;
    int age;
} nb_t;

void nb_reset(nb_t *n);
void nb_set_level(nb_t *n, int level);
/* 1 = blank this sample (the caller drops it), 0 = pass it. */
int nb_blank(nb_t *n, float i, float q);

#endif
