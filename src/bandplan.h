/* Band plan 0.55..30 MHz for the band label and AUTO MODE (own; stock has neither). */
#ifndef BANDPLAN_H
#define BANDPLAN_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Segment holding the frequency, or -1 (not in the plan). */
int bandplan_find(uint32_t hz);
/* Usual mode of a segment (MODE_*). */
int bandplan_mode(int seg);
/* "40m CW", "BC 49m", "BC MW", "AIR", "SEA", "CB" or the Russian text, at most 8 characters. */
void bandplan_label(int seg, int lang, char *t, size_t n);

/* CB (K_CB segment in the plan, 26.96..27.41 MHz): the 40 CEPT channels, 26.965..27.405 MHz, AM.
 * Channel 23 = 27.255, 24 = 27.235, 25 = 27.245 (CEPT numbering, not monotonic). */
bool bandplan_is_cb(uint32_t hz);       /* frequency in the K_CB segment */
uint32_t bandplan_cb_freq(int ch);      /* ch 1..40 -> Hz; otherwise 0 */
int bandplan_cb_channel(uint32_t hz);   /* 1..40 on an exact channel, otherwise 0 */
int bandplan_cb_nearest(uint32_t hz);   /* 1..40 nearest channel (ties: the lower one) */

/* Band scan: 11 ranges (160/80/60/40/30/20/17/15/12/10 m and CB), scanned in 1 kHz steps. */
int bandscan_count(void);
const char *bandscan_name(int i, int lang);     /* NULL if i is out of range */
uint32_t bandscan_lo(int i);                    /* Hz; 0 if i is out of range */
uint32_t bandscan_hi(int i);                    /* Hz; 0 if i is out of range */

#endif
