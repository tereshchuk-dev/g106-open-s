/* USART1 on PA9 / PA10: the CAT port. */
#ifndef UART_H
#define UART_H

#include <stdint.h>

void uart_init(uint32_t baud);
int uart_getc(void);
void uart_write(const uint8_t *p, unsigned n);

#endif
