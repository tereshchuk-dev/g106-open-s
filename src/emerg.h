/* Emergency frequencies table. */
#ifndef EMERG_H
#define EMERG_H

#include <stdint.h>

typedef struct {
    uint32_t hz;
    uint8_t mode;
    const char *en;
    const char *ru;
} emerg_t;

extern const emerg_t emerg_tab[];
extern const int emerg_count;

#endif
