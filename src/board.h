/* G106 board pins. */
#ifndef BOARD_H
#define BOARD_H

#include <stdbool.h>

void board_init(void);
void board_rf_rx_state(void);
void board_rf_off_state(void);
bool power_key_pressed(void);
void power_off(void) __attribute__((noreturn));
void led_set(bool on);
void led_toggle(void);

#endif
