/* Broadcast FM receiver chip on I2C1: RDA5807M (0x10 sequential, 0x11 random access; it also
 * ACKs the legacy TEA5767 address 0x60 that stock drives it at). RDS PS is decoded on the fly.
 * Its audio reaches the speaker amplifier directly (stock mutes the codec HP drivers in WFM);
 * the level is set by the digipot @0x2E. */
#ifndef FM_H
#define FM_H

#include <stdbool.h>
#include <stdint.h>

#define FM_MIN  87000000u
#define FM_MAX  108000000u
#define FM_STEP 100000u

int fm_init(void);                  /* register image 0x02..0x07, muted */
int fm_mute(bool on);
int fm_set_freq(uint32_t hz);
int fm_level(void);                 /* RSSI 0..15 (seek threshold > 9), <0 on error */

/* RDS program service name: pure parser (no I2C) + I2C poll. */
int fm_rds_feed(uint16_t blockB, uint16_t blockD);   /* 1 = PS text changed */
void fm_rds_reset(void);
const char *fm_rds_ps(void);                          /* "" until a full name is received */
int fm_rds_poll(uint32_t now);                        /* 1 = PS text changed, at most 20 Hz */

#endif
