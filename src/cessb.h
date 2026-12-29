/* Controlled envelope SSB (CESSB). */
#ifndef CESSB_H
#define CESSB_H

#define CESSB_FS     16000
#define CESSB_N      97
#define CESSB_DELAY  (CESSB_N)

void cessb_set_band(float lo_hz, float hi_hz);
/* Drop the signal history. */
void cessb_reset(void);
/* One sample of the analytic signal (upper sideband: q = Hilbert(i)), in place. */
void cessb_run(float *i, float *q);

#endif
