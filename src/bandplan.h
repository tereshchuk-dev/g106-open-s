/* Band plan: band edges and segments. */
#ifndef BANDPLAN_H
#define BANDPLAN_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Segment holding the frequency, or -1 (not in the plan). */
int bandplan_find(uint32_t hz);
/* Usual mode of a segment (MODE_*). */
int bandplan_mode(int seg);
/* "40m CW", "BC 49m", "BC MW", "AIR", "SEA", "CB" or the Russian text. */
void bandplan_label(int seg, int lang, char *t, size_t n);

bool bandplan_is_cb(uint32_t hz);
uint32_t bandplan_cb_freq(int ch);
int bandplan_cb_channel(uint32_t hz);
int bandplan_cb_nearest(uint32_t hz);

/* Band scan: 11 ranges (160/80/60/40/30/20/17/15/12/10 m and CB). */
int bandscan_count(void);
const char *bandscan_name(int i, int lang);
uint32_t bandscan_lo(int i);
uint32_t bandscan_hi(int i);

#endif
