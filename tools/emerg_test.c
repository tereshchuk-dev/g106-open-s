/* Host test of the emergency frequency table (src/emerg.c): `make test-emerg`.
 *  - 25 rows, frequencies in 550000..30000000 Hz and unique;
 *  - modes only AM / USB / LSB;
 *  - the first 14 rows are the Russian block (ru text is Cyrillic);
 *  - every row has both an English and a Russian name. */
#include <stdio.h>
#include <string.h>
#include "emerg.h"
#include "settings.h"

static int fails;

static void ok(const char *what, int cond)
{
    printf("%-4s %s\n", cond ? "ok" : "FAIL", what);
    fails += !cond;
}

static int has_cyr(const char *s)
{
    const unsigned char *p = (const unsigned char *)s;
    while (*p) {
        if (*p >= 0xC0)
            return 1;
        p++;
    }
    return 0;
}

int main(void)
{
    char b[64];

    printf("count %d\n", emerg_count);
    ok("count == 25", emerg_count == 25);

    for (int i = 0; i < emerg_count; i++) {
        const emerg_t *e = &emerg_tab[i];
        snprintf(b, sizeof b, "row %2d: hz %lu in range", i, (unsigned long)e->hz);
        ok(b, e->hz >= 550000u && e->hz <= 30000000u);
        snprintf(b, sizeof b, "row %2d: mode %u is AM/USB/LSB", i, (unsigned)e->mode);
        ok(b, e->mode == MODE_AM || e->mode == MODE_USB || e->mode == MODE_LSB);
        snprintf(b, sizeof b, "row %2d: en and ru names", i);
        ok(b, e->en && e->ru && e->en[0] && e->ru[0]);
        int dup = 0;
        for (int j = 0; j < i; j++)
            if (emerg_tab[j].hz == e->hz)
                dup = 1;
        snprintf(b, sizeof b, "row %2d: hz unique", i);
        ok(b, !dup);
    }

    int ru_block = 1;
    for (int i = 0; i < 14 && i < emerg_count; i++)
        if (!has_cyr(emerg_tab[i].ru))
            ru_block = 0;
    ok("first 14 rows are the RU block (Cyrillic ru)", ru_block);

    printf(fails ? "FAILED: %d\n" : "all ok\n", fails);
    return fails != 0;
}
