/* CAT (Icom CI-V) on USART1. */
#ifndef CAT_H
#define CAT_H

#include <stdbool.h>

void cat_init(void);
void cat_poll(void);
bool cat_ptt(void);
bool cat_link(void);

#endif
