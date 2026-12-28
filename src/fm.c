/* RDA5807M broadcast FM receiver on I2C1 (7-bit 0x10 = sequential write, 0x11 = random access).
 * The chip also answers the legacy TEA5767 address 0x60, which is what stock uses.
 * Its audio reaches the speaker amplifier directly (stock mutes the codec HP drivers in WFM);
 * the level is set by the digipot @0x2E. */
#include "i2c.h"
#include "system.h"
#include "fm.h"

#define FM_ADDR_SEQ  0x10   /* sequential write of a register file (word after word) */
#define FM_ADDR_REG  0x11   /* random access: write [reg, hi, lo] / read [reg] then N bytes */

/* Registers 0x02..0x0F (16-bit, big-endian on the wire). */
#define R_CTRL    0x02
#define R_CHAN    0x03
#define R_CTRL_04 0x04      /* 0x0800 = 50 us de-emphasis */
#define R_VOL     0x05      /* SEEKTH (0x0F00), VOLUME (0x000F) */
#define R_STATUSA 0x0A
#define R_STATUSB 0x0B
#define R_READCH  0x0C      /* RDS block A */

#define CTRL_DHIZ   0x8000
#define CTRL_DMUTE  0x4000
#define CTRL_MONO   0x2000
#define CTRL_RDS_EN 0x0008
#define CTRL_NEWM   0x0004
#define CTRL_ENABLE 0x0001

#define CHAN_TUNE   0x0010
#define CHAN_BAND   0x000C      /* 0 = 87..108 MHz */
#define CHAN_SPACE  0x0003      /* 0 = 100 kHz */

#define STAT_A_RDSR 0x8000
#define STAT_A_STC  0x4000
#define STAT_A_RDSS 0x1000

#define STAT_B_RSSI_MASK 0x7F

#define RDS_POLL_MS 50
#define RDS_FIFO    12          /* 0x0A..0x0F */

static uint16_t ctrl_shadow = CTRL_DHIZ | CTRL_RDS_EN | CTRL_NEWM | CTRL_ENABLE;

/* ---- pure RDS parser (no I2C: host-testable, see tools/rds_test.c) ---------------- */

static char ps_raw[8];
static uint8_t ps_mask;
static char ps_name[9];

/* A completed name: printable only (chars are filtered on entry), trailing blanks cut. */
static void ps_finish(void)
{
    int n = 8;
    while (n > 0 && (ps_raw[n - 1] == ' ' || ps_raw[n - 1] == 0))
        n--;
    for (int i = 0; i < n; i++)
        ps_name[i] = ps_raw[i];
    ps_name[n] = 0;
}

/* Feed one RDS block pair (group 0/1 block B and block D). Returns 1 when the PS text changed. */
int fm_rds_feed(uint16_t blockB, uint16_t blockD)
{
    unsigned group = (blockB >> 11) & 0x1F;
    if (group > 1)                  /* only 0A/0B/1A/1B carry the program service name */
        return 0;
    unsigned seg = blockB & 3;
    uint8_t c0 = blockD >> 8, c1 = blockD & 0xFF;
    if (c0 < 0x20 || c0 > 0x7E || c1 < 0x20 || c1 > 0x7E)
        return 0;                   /* not printable: drop the segment */
    ps_raw[2 * seg] = (char)c0;
    ps_raw[2 * seg + 1] = (char)c1;
    ps_mask |= 1u << seg;
    if (ps_mask != 0x0F)
        return 0;
    char old[9];
    for (int i = 0; i < 9; i++)
        old[i] = ps_name[i];
    ps_finish();
    for (int i = 0; i < 9; i++)
        if (old[i] != ps_name[i])
            return 1;
    return 0;
}

void fm_rds_reset(void)
{
    *ps_name = 0;
    ps_mask = 0;
    for (int i = 0; i < 8; i++)
        ps_raw[i] = 0;
}

const char *fm_rds_ps(void)
{
    return ps_name;
}

/* ---- I2C driver ------------------------------------------------------------------ */

static int reg_write(uint8_t reg, uint16_t val)
{
    uint8_t b[3] = {reg, (uint8_t)(val >> 8), (uint8_t)(val & 0xFF)};
    return i2c_write(I2C_BUS1, FM_ADDR_REG, b, sizeof b);
}

/* Read `n` bytes starting at register `reg` (0x11: write [reg], repeated start, read n). */
static int reg_read(uint8_t reg, uint8_t *buf, unsigned n)
{
    return i2c_write_read(I2C_BUS1, FM_ADDR_REG, &reg, 1, buf, n);
}

/* Initial register image 0x02..0x07, written sequentially from 0x02 (one 0x10 burst). */
static const uint16_t init_regs[6] = {
    0x800D,     /* 02: DHIZ | RDS_EN | NEW_METHOD | ENABLE, muted (DMUTE=0), CLK=32.768 kHz */
    0x0000,     /* 03: CHAN = 0, BAND = 0 (87..108), SPACE = 0 (100 kHz), TUNE = 0 */
    0x0800,     /* 04: 50 us de-emphasis */
    0x080F,     /* 05: SEEKTH = 0x0800, VOLUME = 15 (max) */
    0x0000,     /* 06: open */
    0x0000,     /* 07: open */
};

int fm_init(void)
{
    uint8_t b[2 * 6];
    for (unsigned i = 0; i < 6; i++) {
        b[2 * i] = (uint8_t)(init_regs[i] >> 8);
        b[2 * i + 1] = (uint8_t)(init_regs[i] & 0xFF);
    }
    ctrl_shadow = CTRL_DHIZ | CTRL_RDS_EN | CTRL_NEWM | CTRL_ENABLE;
    ps_name[0] = 0;
    ps_mask = 0;
    for (int i = 0; i < 8; i++)
        ps_raw[i] = 0;
    return i2c_write(I2C_BUS1, FM_ADDR_SEQ, b, sizeof b);
}

int fm_mute(bool on)
{
    ctrl_shadow = (uint16_t)(CTRL_DHIZ | CTRL_RDS_EN | CTRL_NEWM | CTRL_ENABLE | (on ? 0 : CTRL_DMUTE));
    return reg_write(R_CTRL, ctrl_shadow);
}

int fm_set_freq(uint32_t hz)
{
    uint32_t fk = hz / 1000;
    if (fk < 87000)
        fk = 87000;
    uint32_t chan = (fk - 87000) / 100;
    fm_rds_reset();
    return reg_write(R_CHAN, (uint16_t)((chan << 6) | CHAN_TUNE));
}

/* Status 0x0A..0x0F (12 bytes): RSSI is in 0x0B bits 15:9, scaled to the 0..15 level scale the
 * WFM seek threshold uses (> 9 = station). */
int fm_level(void)
{
    uint8_t r[12];
    if (reg_read(R_STATUSA, r, sizeof r) < 0)
        return -1;
    uint16_t regB = (uint16_t)(r[2] << 8) | r[3];
    return (int)(((uint16_t)(regB >> 9) & 0x7F) * 15u / 127u);
}

/* Poll RDS, at most every 50 ms. A group is valid when RDSR is set and the block errors of
 * block B are zero. Returns 1 when the station name changed. */
int fm_rds_poll(uint32_t now)
{
    static uint32_t last;
    static bool ever;
    if (ever && now - last < RDS_POLL_MS)
        return 0;
    ever = true;
    last = now;
    uint8_t r[12];
    if (reg_read(R_STATUSA, r, sizeof r) < 0)
        return 0;
    uint16_t regA = (uint16_t)(r[0] << 8) | r[1];
    uint16_t regB = (uint16_t)(r[2] << 8) | r[3];
    if (!(regA & STAT_A_RDSR))
        return 0;
    if ((regB & 3) != 0)            /* blocks with errors */
        return 0;
    uint16_t blockB = (uint16_t)(r[6] << 8) | r[7];
    uint16_t blockD = (uint16_t)(r[10] << 8) | r[11];
    return fm_rds_feed(blockB, blockD);
}
