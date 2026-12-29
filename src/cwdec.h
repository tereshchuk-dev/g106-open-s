/* CW (Morse) decoder. */
#ifndef CWDEC_H
#define CWDEC_H

#include <stdbool.h>
#include <stdint.h>

#define CWDEC_FRAME_MS  2
#define CWDEC_TEXT_N    64
#define CWDEC_LEVEL_MAX 20
#define CWDEC_AUTO_SNR  10.0f

/* Detector and timing back to the defaults (20 WPM); the text is kept. */
void cwdec_reset(void);
/* Text cleared. */
void cwdec_clear(void);
/* 0 = AUTO, 1..CWDEC_LEVEL_MAX = threshold in dB over the noise floor. */
void cwdec_set_level(int db);
/* One frame: mean tone power (any linear unit) over CWDEC_FRAME_MS. */
void cwdec_feed(float power);
/* Copies the newest at most n characters (n <= CWDEC_TEXT_N). */
int cwdec_text(char *out, int n);
/* Incremented on every new character (redraw hint). */
uint32_t cwdec_seq(void);
/* Estimated speed in WPM, 0 = unknown (no signal for 10 s). */
int cwdec_wpm(void);
/* Key state seen by the detector (tuning aid). */
bool cwdec_key(void);

#endif
