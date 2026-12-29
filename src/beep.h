/* Beeper. */
#ifndef BEEP_H
#define BEEP_H

#include <stdint.h>

void beep_init(void);
void beep(uint32_t freq_hz, uint32_t ms);
void beep_tick_1ms(void);

#endif
