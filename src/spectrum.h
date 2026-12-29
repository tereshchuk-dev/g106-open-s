/* Spectrum scope and FFT-based S-meter. */
#ifndef SPECTRUM_H
#define SPECTRUM_H

#include <stdbool.h>
#include <stdint.h>

#define SCOPE_COLS 128

void spectrum_init(void);
/* Call from the main loop. */
bool spectrum_poll(int mode, int disp_mode, bool preamp, float zoom, bool tx,
                   float lo_hz, float hi_hz);
const uint16_t *spectrum_columns(void);
float spectrum_dbm(void);

/* Diagnostics: reference level dB, S-meter dBm, highest column. */
void spectrum_diag(float *ref, float *level, int *max_col, uint32_t *bad_frames);

#endif
