/* Receive noise reduction. */
#ifndef NR_H
#define NR_H

#include <stdbool.h>
#include <stdint.h>

#define NR_FS        16000
#define NR_N         256
#define NR_HOP       (NR_N / 2)
#define NR_BINS      (NR_N / 2 + 1)
#define NR_DELAY     (NR_N + NR_HOP)
#define NR_LEVEL_MAX 10

typedef struct {
    float in[NR_N];
    float ola[NR_N];
    float out[NR_HOP];
    float buf[NR_N];
    float noise[NR_BINS];
    float s_prev[NR_BINS];
    float spp[NR_BINS];
    float gain[NR_BINS];
    const float *ext_gain;
    float gmin;
    float over;
    unsigned pos;
    unsigned slot;
    unsigned frames;
    uint32_t faults;
} nr_t;

void nr_init(void);
void nr_reset(nr_t *s);
void nr_flush(nr_t *s);
void nr_set_level(nr_t *s, int level);
float nr_process(nr_t *s, float x);

#endif
