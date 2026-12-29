/* Broadcast FM receiver chip on I2C1 @0x60. */
#ifndef FM_H
#define FM_H

#include <stdbool.h>
#include <stdint.h>

#define FM_MIN  87000000u
#define FM_MAX  108000000u
#define FM_STEP 100000u

int fm_init(void);
int fm_mute(bool on);
int fm_set_freq(uint32_t hz);
int fm_level(void);

#endif
