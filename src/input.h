/* Front panel input: key matrix and encoders. */
#ifndef INPUT_H
#define INPUT_H

#include <stdint.h>

enum { ENC_TUNE, ENC_AUX, ENC_COUNT };

/* Physical front-panel keys (identified on hardware). Power is separate (PC8). */
#define KEY_MODE      0x401
#define KEY_BAND_DOWN 0x402
#define KEY_BAND_UP   0x404
#define KEY_F1        0x101
#define KEY_F2        0x102
#define KEY_F3        0x104
#define KEY_F4        0x201
#define KEY_TUNE_PUSH 0x202
#define KEY_VOL_PUSH  0x204

#define KEY_SHORT         0x0000
#define KEY_LONG          0x4000
#define KEY_CODE(ev)      ((ev) & 0x0FFF)
#define LONG_PRESS_MS     1000
#define TUNE_LONG_PRESS_MS 500

void input_init(void);
void input_tick_1ms(void);
int input_encoder_delta(int enc);
int input_key_event(void);
uint16_t input_keys_down(void);
void input_flush(void);
uint32_t input_raw_misc(void);

#endif
