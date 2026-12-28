/* Host test of the RDS PS parser (fm_rds_feed / fm_rds_ps in src/fm.c): `make test-rds`.
 * Pure block parsing, no I2C: block B (group/version/address) and block D (two characters). */
#include <stdio.h>
#include <string.h>
#include "fm.h"
#include "i2c.h"

/* Pulled in by src/fm.c but unused here: the parser is pure. */
void i2c_init(int bus) { (void)bus; }
int i2c_probe(int bus, uint8_t addr) { (void)bus; (void)addr; return -1; }
int i2c_write(int bus, uint8_t addr, const uint8_t *data, unsigned len)
{
    (void)bus; (void)addr; (void)data; (void)len;
    return -1;
}
int i2c_write_read(int bus, uint8_t addr, const uint8_t *w, unsigned wlen, uint8_t *r, unsigned rlen)
{
    (void)bus; (void)addr; (void)w; (void)wlen; (void)r; (void)rlen;
    return -1;
}

static int fails;

static void ok(const char *what, int cond)
{
    printf("%-4s %s\n", cond ? "ok" : "FAIL", what);
    fails += !cond;
}

/* group 0A/0B block B: group=0, version bit 11 = 0 (0A) or 1 (0B), PTY bits 9:5, seg bits 1:0. */
static uint16_t grp0(uint16_t seg, int version)
{
    return (uint16_t)((version ? 0x0800 : 0) | (0u << 11) | (seg & 3));
}

static uint16_t chars(char a, char b)
{
    return (uint16_t)((uint8_t)a << 8 | (uint8_t)b);
}

int main(void)
{
    fm_rds_reset();
    ok("no PS before any block", !strcmp(fm_rds_ps(), ""));

    /* "RADIO 1" = RA | DI | O  | 1   in segments 0..3, group 0A. */
    ok("seg0 no change", fm_rds_feed(grp0(0, 0), chars('R', 'A')) == 0);
    ok("seg1 no change", fm_rds_feed(grp0(1, 0), chars('D', 'I')) == 0);
    ok("seg2 no change", fm_rds_feed(grp0(2, 0), chars('O', ' ')) == 0);
    ok("no PS until all 4 segments", !strcmp(fm_rds_ps(), ""));
    ok("seg3 completes (change)", fm_rds_feed(grp0(3, 0), chars('1', ' ')) == 1);
    ok("PS = \"RADIO 1\"", !strcmp(fm_rds_ps(), "RADIO 1"));
    /* Repeating the same group must not report a change. */
    ok("repeat seg3: no change", fm_rds_feed(grp0(3, 0), chars('1', ' ')) == 0);

    /* Group 0B (version bit 11 set) is accepted too. */
    fm_rds_reset();
    fm_rds_feed(grp0(0, 1), chars('R', 'A'));
    fm_rds_feed(grp0(1, 1), chars('D', 'I'));
    fm_rds_feed(grp0(2, 1), chars('O', ' '));
    ok("group 0B accepted", fm_rds_feed(grp0(3, 1), chars('1', ' ')) == 1 &&
       !strcmp(fm_rds_ps(), "RADIO 1"));

    /* Segment out of order: the mask still completes after all four. */
    fm_rds_reset();
    fm_rds_feed(grp0(2, 0), chars('O', ' '));
    fm_rds_feed(grp0(0, 0), chars('R', 'A'));
    fm_rds_feed(grp0(3, 0), chars('1', ' '));
    ok("out of order: still empty", !strcmp(fm_rds_ps(), ""));
    ok("out of order: completes", fm_rds_feed(grp0(1, 0), chars('D', 'I')) == 1 &&
       !strcmp(fm_rds_ps(), "RADIO 1"));

    /* Non-printable characters are rejected (and never reach the name). */
    fm_rds_reset();
    fm_rds_feed(grp0(0, 0), chars('R', 'A'));
    fm_rds_feed(grp0(1, 0), chars('D', 'I'));
    fm_rds_feed(grp0(2, 0), chars('O', ' '));
    ok("non-printable seg3 rejected", fm_rds_feed(grp0(3, 0), chars(0x01, 'X')) == 0);
    ok("name still empty", !strcmp(fm_rds_ps(), ""));
    ok("non-printable low byte rejected", fm_rds_feed(grp0(3, 0), chars('1', 0x7F)) == 0);
    ok("printable seg3 still accepted", fm_rds_feed(grp0(3, 0), chars('1', ' ')) == 1);
    ok("PS has no control chars", !strcmp(fm_rds_ps(), "RADIO 1"));

    /* Trailing blanks are trimmed. */
    fm_rds_reset();
    fm_rds_feed(grp0(0, 0), chars('T', 'E'));
    fm_rds_feed(grp0(1, 0), chars('S', 'T'));
    fm_rds_feed(grp0(2, 0), chars(' ', ' '));
    fm_rds_feed(grp0(3, 0), chars(' ', ' '));
    ok("trailing blanks trimmed", !strcmp(fm_rds_ps(), "TEST"));

    /* Groups other than 0/1 are ignored (e.g. 2A = text). */
    fm_rds_reset();
    fm_rds_feed(grp0(0, 0), chars('R', 'A'));
    fm_rds_feed(grp0(1, 0), chars('D', 'I'));
    fm_rds_feed(grp0(2, 0), chars('O', ' '));
    ok("group 2 ignored", fm_rds_feed((uint16_t)(2u << 11 | 3u), chars('1', ' ')) == 0);
    ok("still incomplete after group 2", !strcmp(fm_rds_ps(), ""));

    if (fails) {
        printf("%d FAILED\n", fails);
        return 1;
    }
    printf("all ok\n");
    return 0;
}
