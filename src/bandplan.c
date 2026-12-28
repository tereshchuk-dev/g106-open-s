/* Band edges: the SDR++ band plans (GPL-3, root/res/bandplans): russia.json (Raov), gaps filled
 * from united-kingdom.json (John Donkersley: 60 m, 41 m, marine, aeronautical, ...). CW / digital /
 * voice parts of the ham bands: the same file, refined with the IARU Region 1 HF band plan
 * (16 Oct 2020). Deviations:
 *  - the 2 kHz beacon slots inside digital segments (14.100, 18.110, 24.930 MHz) are not separate
 *    (the mode would flip twice while tuning through them);
 *  - FT8 dial frequencies outside the digital segments (5357, 7074 kHz) are 3 kHz U-D segments.
 * Digital = U-D on every band (FT8 / PSK convention).
 * Regions 2 and 3 (`band_region`) have their own 160 / 80 / 60 / 40 m, 41 / 75 m and MW rows: IARU
 * Region 2 band plan (September 2020), Region 3 document R3-004 (3 September 2019), broadcast edges
 * from SDR++ usa.json / australia.json. Where those plans allow phone together with narrow modes the
 * row is phone, with a 3 kHz U-D segment at the FT8 frequency. */
#include <stdio.h>
#include "bandplan.h"
#include "settings.h"

enum { K_HAM, K_BC, K_MW, K_AIR, K_SEA, K_CB };

typedef struct {
    uint32_t lo, hi;        /* 100 Hz units, lo <= f < hi */
    uint8_t kind, metres, mode;
    uint8_t regions;        /* R1 | R2 | R3, ALL = 0 */
} seg_t;

enum { ALL = 0, R1 = 1, R2 = 2, R3 = 4 };

static const seg_t plan[] = {   /* no overlaps within a region */
    {5200, 16065, K_MW, 0, MODE_AM, R1 | R3},
    {5200, 17050, K_MW, 0, MODE_AM, R2},
    {18100, 18380, K_HAM, 160, MODE_CW, R1},
    {18380, 18430, K_HAM, 160, MODE_UD, R1},
    {18430, 20000, K_HAM, 160, MODE_LSB, ALL},
    {18000, 18100, K_HAM, 160, MODE_UD, R2},
    {18100, 18400, K_HAM, 160, MODE_CW, R2},
    {18400, 18430, K_HAM, 160, MODE_UD, R2},
    {18000, 18300, K_HAM, 160, MODE_CW, R3},
    {18300, 18430, K_HAM, 160, MODE_UD, R3},
    {20450, 23000, K_SEA, 0, MODE_USB, ALL},
    {23000, 24950, K_BC, 120, MODE_AM, ALL},
    {25000, 28500, K_SEA, 0, MODE_USB, ALL},
    {28500, 31550, K_AIR, 0, MODE_USB, ALL},
    {32000, 34000, K_BC, 90, MODE_AM, ALL},
    {34000, 35000, K_AIR, 0, MODE_USB, ALL},
    {35000, 35700, K_HAM, 80, MODE_CW, R1 | R2},
    {35700, 36000, K_HAM, 80, MODE_UD, R1 | R2},
    {36000, 38000, K_HAM, 80, MODE_LSB, R1},
    {39000, 40000, K_BC, 75, MODE_AM, R1},
    {36000, 40000, K_HAM, 80, MODE_LSB, R2},
    {35000, 35350, K_HAM, 80, MODE_CW, R3},
    {35350, 35730, K_HAM, 80, MODE_LSB, R3},
    {35730, 35760, K_HAM, 80, MODE_UD, R3},
    {35760, 39000, K_HAM, 80, MODE_LSB, R3},
    {39500, 40000, K_BC, 75, MODE_AM, R3},
    {40630, 44380, K_SEA, 0, MODE_USB, ALL},
    {46500, 47500, K_AIR, 0, MODE_USB, ALL},
    {47500, 50600, K_BC, 60, MODE_AM, ALL},
    {52585, 53515, K_HAM, 60, MODE_USB, R1},
    {53515, 53540, K_HAM, 60, MODE_CW, R1},
    {53540, 53570, K_HAM, 60, MODE_USB, ALL},
    {53570, 53600, K_HAM, 60, MODE_UD, ALL},
    {53600, 54065, K_HAM, 60, MODE_USB, R1},
    {53515, 53540, K_HAM, 60, MODE_CW, R2 | R3},
    {53600, 53660, K_HAM, 60, MODE_USB, R2 | R3},
    {53660, 53665, K_HAM, 60, MODE_UD, R2 | R3},
    {54500, 57300, K_AIR, 0, MODE_USB, ALL},
    {59000, 62000, K_BC, 49, MODE_AM, ALL},
    {62000, 65250, K_SEA, 0, MODE_USB, ALL},
    {65250, 67650, K_AIR, 0, MODE_USB, ALL},
    {70000, 70400, K_HAM, 40, MODE_CW, R1 | R2},
    {70400, 70530, K_HAM, 40, MODE_UD, R1},
    {70530, 70740, K_HAM, 40, MODE_LSB, R1},
    {70740, 70770, K_HAM, 40, MODE_UD, ALL},
    {70770, 72000, K_HAM, 40, MODE_LSB, R1},
    {72000, 74500, K_BC, 41, MODE_AM, R1 | R3},
    {70400, 70500, K_HAM, 40, MODE_UD, R2},
    {70500, 70740, K_HAM, 40, MODE_LSB, R2},
    {70770, 73000, K_HAM, 40, MODE_LSB, R2},
    {73000, 74500, K_BC, 41, MODE_AM, R2},
    {70000, 70300, K_HAM, 40, MODE_CW, R3},
    {70300, 70400, K_HAM, 40, MODE_UD, R3},
    {70400, 70740, K_HAM, 40, MODE_LSB, R3},
    {70770, 72000, K_HAM, 40, MODE_LSB, R3},
    {81950, 88150, K_SEA, 0, MODE_USB, ALL},
    {88150, 90400, K_AIR, 0, MODE_USB, ALL},
    {94000, 99000, K_BC, 31, MODE_AM, ALL},
    {100050, 101000, K_AIR, 0, MODE_USB, ALL},
    {101000, 101300, K_HAM, 30, MODE_CW, ALL},
    {101300, 101500, K_HAM, 30, MODE_UD, ALL},
    {111750, 114000, K_AIR, 0, MODE_USB, ALL},
    {116000, 122300, K_BC, 25, MODE_AM, ALL},
    {122300, 132000, K_SEA, 0, MODE_USB, ALL},
    {132000, 133600, K_AIR, 0, MODE_USB, ALL},
    {135700, 138700, K_BC, 22, MODE_AM, ALL},
    {140000, 140700, K_HAM, 20, MODE_CW, ALL},
    {140700, 141120, K_HAM, 20, MODE_UD, ALL},
    {141120, 143500, K_HAM, 20, MODE_USB, ALL},
    {150100, 151000, K_AIR, 0, MODE_USB, ALL},
    {151000, 158000, K_BC, 19, MODE_AM, ALL},
    {163600, 174100, K_SEA, 0, MODE_USB, ALL},
    {174800, 179000, K_BC, 16, MODE_AM, ALL},
    {179000, 180300, K_AIR, 0, MODE_USB, ALL},
    {180680, 180950, K_HAM, 17, MODE_CW, ALL},
    {180950, 181200, K_HAM, 17, MODE_UD, ALL},
    {181200, 181680, K_HAM, 17, MODE_USB, ALL},
    {187800, 189000, K_SEA, 0, MODE_USB, ALL},
    {189000, 190200, K_BC, 15, MODE_AM, ALL},
    {196800, 199900, K_SEA, 0, MODE_USB, ALL},
    {210000, 210700, K_HAM, 15, MODE_CW, ALL},
    {210700, 211200, K_HAM, 15, MODE_UD, ALL},
    {211200, 211510, K_HAM, 15, MODE_CW, ALL},
    {211510, 214500, K_HAM, 15, MODE_USB, ALL},
    {214500, 218500, K_BC, 13, MODE_AM, ALL},
    {218700, 220000, K_AIR, 0, MODE_USB, ALL},
    {232000, 233500, K_AIR, 0, MODE_USB, ALL},
    {248900, 249150, K_HAM, 12, MODE_CW, ALL},
    {249150, 249400, K_HAM, 12, MODE_UD, ALL},
    {249400, 249900, K_HAM, 12, MODE_USB, ALL},
    {256500, 261000, K_BC, 11, MODE_AM, ALL},
    {269600, 274100, K_CB, 0, MODE_AM, ALL},
    {276000, 280000, K_CB, 0, MODE_NFM, R1},
    {280000, 280700, K_HAM, 10, MODE_CW, ALL},
    {280700, 281900, K_HAM, 10, MODE_UD, ALL},
    {281900, 283000, K_HAM, 10, MODE_CW, ALL},       /* beacons */
    {283000, 283200, K_HAM, 10, MODE_UD, ALL},
    {283200, 291000, K_HAM, 10, MODE_USB, R1 | R3},
    {291000, 293000, K_HAM, 10, MODE_NFM, R1 | R3},
    {283200, 290000, K_HAM, 10, MODE_USB, R2},
    {290000, 292000, K_HAM, 10, MODE_AM, R2},
    {292000, 293000, K_HAM, 10, MODE_USB, R2},
    {293000, 295100, K_HAM, 10, MODE_USB, ALL},      /* satellites */
    {295100, 297000, K_HAM, 10, MODE_NFM, ALL},
};
#define SEGS ((int)(sizeof plan / sizeof plan[0]))

int bandplan_find(uint32_t hz)
{
    for (int i = 0; i < SEGS; i++)
        if ((!plan[i].regions || (plan[i].regions & 1 << band_region)) &&
            hz >= plan[i].lo * 100 && hz < plan[i].hi * 100)
            return i;
    return -1;
}

int bandplan_mode(int seg)
{
    return plan[seg].mode;
}

void bandplan_label(int seg, int lang, char *t, size_t n)
{
    static const char *const fmt[][LANG_COUNT] = {
        [K_HAM] = {"%dm %s", "%dм %s"}, [K_BC] = {"BC %dm", "ВЕЩ %dм"}, [K_MW] = {"BC MW", "ВЕЩ СВ"},
        [K_AIR] = {"AIR", "АВИА"}, [K_SEA] = {"SEA", "МОРЕ"}, [K_CB] = {"CB", "СИ-БИ"},
    };
    static const char *const zone[MODE_COUNT] = {
        [MODE_LSB] = "LSB", [MODE_UD] = "DIG", [MODE_USB] = "USB", [MODE_CW] = "CW",
        [MODE_CWR] = "CW", [MODE_NFM] = "NFM", [MODE_AM] = "AM",
    };
    int ru = lang == LANG_RU;
    if (plan[seg].kind == K_HAM)
        snprintf(t, n, fmt[K_HAM][ru], plan[seg].metres, zone[plan[seg].mode]);
    else
        snprintf(t, n, fmt[plan[seg].kind][ru], plan[seg].metres);
}

/* CB band: the 40 CEPT channels (26.965 .. 27.405 MHz, 10 kHz raster with the 20 kHz gaps between
 * channel pairs 3/4, 7/8, 11/12, 15/16, 19/20, 23/24, 27/28, 31/32, 35/36); numbering as in the CEPT
 * standard: 23 = 27.255, 24 = 27.235, 25 = 27.245. */
static const uint32_t cb_freq[40] = {
    26965000, 26975000, 26985000, 27005000, 27015000, 27025000, 27035000, 27055000,
    27065000, 27075000, 27085000, 27105000, 27115000, 27125000, 27135000, 27155000,
    27165000, 27175000, 27185000, 27205000, 27215000, 27225000, 27255000, 27235000,
    27245000, 27265000, 27275000, 27285000, 27295000, 27305000, 27315000, 27325000,
    27335000, 27345000, 27355000, 27365000, 27375000, 27385000, 27395000, 27405000,
};

bool bandplan_is_cb(uint32_t hz)
{
    int seg = bandplan_find(hz);
    return seg >= 0 && plan[seg].kind == K_CB;
}

uint32_t bandplan_cb_freq(int ch)
{
    return ch >= 1 && ch <= 40 ? cb_freq[ch - 1] : 0;
}

int bandplan_cb_channel(uint32_t hz)
{
    for (int i = 0; i < 40; i++)
        if (cb_freq[i] == hz)
            return i + 1;
    return 0;
}

/* Band scan ranges (Hz): the ham bands 160..10 m (IARU Region 1 edges, as in the plan above) and
 * CB (26.965 .. 27.405 MHz, the CEPT channels and the gaps between them). Order = the menu order. */
static const struct {
    uint32_t lo, hi;
    const char *name[LANG_COUNT];
} bandscan[] = {
    {1800000, 2000000, {"160m", "160м"}},
    {3500000, 4000000, {"80m", "80м"}},
    {5330500, 5405000, {"60m", "60м"}},
    {7000000, 7300000, {"40m", "40м"}},
    {10100000, 10150000, {"30m", "30м"}},
    {14000000, 14350000, {"20m", "20м"}},
    {18068000, 18168000, {"17m", "17м"}},
    {21000000, 21450000, {"15m", "15м"}},
    {24890000, 24990000, {"12m", "12м"}},
    {28000000, 29700000, {"10m", "10м"}},
    {26965000, 27405000, {"CB", "СИ-БИ"}},
};
#define BANDSCAN_N ((int)(sizeof bandscan / sizeof bandscan[0]))

int bandscan_count(void)
{
    return BANDSCAN_N;
}

const char *bandscan_name(int i, int lang)
{
    if (i < 0 || i >= BANDSCAN_N)
        return NULL;
    return bandscan[i].name[lang == LANG_RU ? LANG_RU : LANG_EN];
}

uint32_t bandscan_lo(int i)
{
    return i >= 0 && i < BANDSCAN_N ? bandscan[i].lo : 0;
}

uint32_t bandscan_hi(int i)
{
    return i >= 0 && i < BANDSCAN_N ? bandscan[i].hi : 0;
}

int bandplan_cb_nearest(uint32_t hz)
{
    int best = 1;
    uint32_t dist = cb_freq[0] > hz ? cb_freq[0] - hz : hz - cb_freq[0];
    for (int i = 1; i < 40; i++) {
        uint32_t d = cb_freq[i] > hz ? cb_freq[i] - hz : hz - cb_freq[i];
        if (d < dist) {
            dist = d;
            best = i + 1;
        }
    }
    return best;
}
