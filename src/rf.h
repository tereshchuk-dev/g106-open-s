/* RF front end control. */
#ifndef RF_H
#define RF_H

#include <stdint.h>

void rf_init(void);
int rf_set_freq(uint32_t hz);
/* Filters/DAC for the dial frequency `hz`, LO for hz + lo_offset. */
int rf_set_freq_lo(uint32_t hz, int32_t lo_offset);
/* WFM: PA2 bank output 6 (stock 0x0802b394(6, 0)). */
void rf_fm_path(void);
/* Power-off: all PA5 bank relays released (stock 0x0802b034(0) + PA5 latch). */
void rf_off(void);

#endif
