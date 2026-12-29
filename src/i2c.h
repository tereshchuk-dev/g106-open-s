/* Polled I2C master, 100 kHz. */
#ifndef I2C_H
#define I2C_H

#include <stdint.h>

enum { I2C_BUS1 = 1, I2C_BUS2 = 2 };

void i2c_init(int bus);
int i2c_probe(int bus, uint8_t addr);
int i2c_write(int bus, uint8_t addr, const uint8_t *data, unsigned len);
/* Write `wlen` bytes (e.g. register address), repeated start, read `rlen` bytes. */
int i2c_write_read(int bus, uint8_t addr, const uint8_t *w, unsigned wlen, uint8_t *r, unsigned rlen);

void i2c_regs(int bus, uint32_t r[4]);
extern uint32_t i2c_fails[3], i2c_inits[3], i2c_last[3][3];

#endif
