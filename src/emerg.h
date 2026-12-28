/* Emergency frequencies screen data: a non-erasable (const, in ROM) table. First 14 rows: the
 * Russian emergency block (РАС / ЦРЦ / СИ-БИ), then the international GMDSS / distress set. */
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
