/* VersaClock 5/6 on I2C1 @0x6A. */
#ifndef VERSACLOCK_H
#define VERSACLOCK_H

#include <stdint.h>

int vc_init(void);
int vc_set_output(int ch, uint32_t freq_hz);
/* Own FREQ CAL: reference crystal error in 0.01 ppm. */
void vc_set_ref_cal(int cppm);
int vc_read(uint8_t reg, uint8_t *buf, unsigned n);

#endif
