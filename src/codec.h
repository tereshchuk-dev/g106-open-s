/* TLV320AIC3204 codec on I2C2 @0x18. */
#ifndef CODEC_H
#define CODEC_H

#include <stdbool.h>
#include <stdint.h>

enum { CODEC_OK, CODEC_ERR_I2C = -1, CODEC_ERR_VERIFY = -2, CODEC_ERR_POWER = -3 };
void codec_hold_reset(void);
int codec_init(void);
void codec_route_rx_iq(void);
void codec_route_mic_monitor(void);
void codec_route_tx(bool data, uint8_t mic_gain);
void codec_hp_gain(int db);
void codec_hpr_gain(int db);
void codec_micpga(uint8_t half_db);
int volume_set(uint8_t level);

#endif
