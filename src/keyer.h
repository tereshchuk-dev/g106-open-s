/* CW keyer, ticked at 1 kHz. */
#ifndef KEYER_H
#define KEYER_H

#include <stdbool.h>

void keyer_init(void);
void keyer_set_speed(int wpm);
void keyer_set_mode(int mode);
void keyer_set_iambic(int b);
void keyer_set_ratio(float ratio);
void keyer_set_hang(int ms);
void keyer_set_tone(int hz);
void keyer_set_qsk(bool on);
bool keyer_qsk(void);

void keyer_enable(bool on);
void keyer_set_ready(bool ready);
bool keyer_request(void);
bool keyer_active(void);
bool keyer_down(void);

void keyer_send(const char *text);
void keyer_stop(void);
bool keyer_sending(void);
const char *keyer_text(int *pos);
bool keyer_send_aborted(void);
#define KEYER_TEXT_MAX 255

void keyer_tick_1ms(void);

#endif
