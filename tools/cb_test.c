/* Host test of the CB band (src/bandplan.c): `make test-cb`.
 *  - the 40 CEPT channels (26.965 .. 27.405 MHz, 23 = 27.255, 24 = 27.235, 25 = 27.245), every one
 *    inside the K_CB segment, exact lookup and nearest channel, out-of-range / gaps;
 *  - bandplan_label(): HAM segments with the mode zone (CW / DIG / LSB / USB / AM / NFM), other kinds
 *    as before (BC 49m, BC MW, AIR, SEA, CB / Russian text), at most 8 characters;
 *  - the CB slot default 27.135 MHz (channel 15, AM), read from src/settings.c (not linked: it pulls
 *    in the STM32 registers and the I2C EEPROM). */
#include <stdio.h>
#include <string.h>
#include "bandplan.h"
#include "settings.h"

static int fails;

/* Defined in settings.c (not linked): 0..2 = IARU region 1..3. */
uint8_t band_region;

/* CEPT 40 channels as in bandplan.c (kept independently: channel -> Hz). */
static const uint32_t cept[40] = {
    26965000, 26975000, 26985000, 27005000, 27015000, 27025000, 27035000, 27055000,
    27065000, 27075000, 27085000, 27105000, 27115000, 27125000, 27135000, 27155000,
    27165000, 27175000, 27185000, 27205000, 27215000, 27225000, 27255000, 27235000,
    27245000, 27265000, 27275000, 27285000, 27295000, 27305000, 27315000, 27325000,
    27335000, 27345000, 27355000, 27365000, 27375000, 27385000, 27395000, 27405000,
};

static void ok(const char *what, int cond)
{
    printf("%-4s %s\n", cond ? "ok" : "FAIL", what);
    fails += !cond;
}

static void label_eq(const char *what, uint32_t hz, int lang, const char *want)
{
    char t[16];
    int seg = bandplan_find(hz);
    if (seg >= 0)
        bandplan_label(seg, lang, t, sizeof t);
    else
        t[0] = 0;
    int good = seg >= 0 && !strcmp(t, want) && (lang == LANG_RU || strlen(t) <= 8);
    if (good)
        printf("%-4s %-26s \"%s\"\n", "ok", what, t);
    else
        printf("%-4s %-26s \"%s\" (want \"%s\", %zu bytes)\n", "FAIL", what, seg < 0 ? "(no segment)" : t, want, strlen(t));
    fails += !good;
}

/* slot_defaults[18] in src/settings.c: the CB slot, the 19th entry of the table. */
static int slot18_default_ok(void)
{
    FILE *f = fopen("src/settings.c", "r");
    if (!f)
        return 0;
    char line[512];
    int in = 0, n = 0, ok = 0;
    while (fgets(line, sizeof line, f)) {
        if (strstr(line, "slot_defaults[NUM_BAND_SLOTS]")) {
            in = 1;
            continue;
        }
        if (!in)
            continue;
        if (strstr(line, "};"))
            break;
        const char *p = line;
        while ((p = strchr(p, '{')) != NULL) {
            n++;
            if (n == 19 && !strncmp(p, "{0, 7, 27135000}", 16))
                ok = 1;
            p++;
        }
    }
    fclose(f);
    return ok && n == 21;
}

int main(void)
{
    int all_cb = 1, trip = 1, nearest_exact = 1;
    for (int i = 0; i < 40; i++) {
        all_cb &= bandplan_is_cb(cept[i]);
        trip &= bandplan_cb_freq(i + 1) == cept[i] && bandplan_cb_channel(cept[i]) == i + 1;
        nearest_exact &= bandplan_cb_nearest(cept[i]) == i + 1;
    }
    ok("CEPT: all 40 inside the CB segment", all_cb);
    ok("ch 23 = 27.255, 24 = 27.235, 25 = 27.245", bandplan_cb_freq(23) == 27255000 &&
       bandplan_cb_freq(24) == 27235000 && bandplan_cb_freq(25) == 27245000);
    ok("ch 1..40 -> Hz -> ch round trip", trip);
    ok("ch 15 = 27.135 MHz, AM", bandplan_cb_freq(15) == 27135000 && bandplan_is_cb(27135000) &&
       bandplan_mode(bandplan_find(27135000)) == MODE_AM);
    ok("ch 0 / 41 / negative -> 0", bandplan_cb_freq(0) == 0 && bandplan_cb_freq(41) == 0 && bandplan_cb_freq(-3) == 0);
    ok("non-channel frequency -> channel 0", bandplan_cb_channel(27000000) == 0 && bandplan_cb_channel(27135001) == 0);
    ok("nearest: exact channel gives itself", nearest_exact);
    ok("nearest: 27.000 -> ch 4 (27.005)", bandplan_cb_nearest(27000000) == 4);
    ok("nearest: 27.254 -> 23, 27.236 -> 24", bandplan_cb_nearest(27254000) == 23 && bandplan_cb_nearest(27236000) == 24);
    ok("is_cb: 26.960 in, 26.900 / 27.410 / 28.0 out", bandplan_is_cb(26960000) && !bandplan_is_cb(26900000) &&
       !bandplan_is_cb(27410000) && !bandplan_is_cb(28000000));

    /* Labels: HAM segments add the plan mode zone; other kinds unchanged. Region 1. */
    label_eq("40 m CW (ru)", 7010000, LANG_RU, "40м CW");
    label_eq("40 m CW (en)", 7010000, LANG_EN, "40m CW");
    label_eq("20 m DIG (ru)", 14080000, LANG_RU, "20м DIG");
    label_eq("20 m DIG (en)", 14080000, LANG_EN, "20m DIG");
    label_eq("20 m USB (ru)", 14200000, LANG_RU, "20м USB");
    label_eq("80 m LSB (en)", 3600000, LANG_EN, "80m LSB");
    label_eq("10 m NFM (en)", 29600000, LANG_EN, "10m NFM");
    label_eq("160 m CW (en)", 1810000, LANG_EN, "160m CW");
    label_eq("BC 49m (en, no zone)", 6000000, LANG_EN, "BC 49m");
    label_eq("BC 49m (ru, no zone)", 6000000, LANG_RU, "ВЕЩ 49м");
    label_eq("BC MW (en, no zone)", 1000000, LANG_EN, "BC MW");
    label_eq("AIR (en, no zone)", 3000000, LANG_EN, "AIR");
    label_eq("AIR (ru, no zone)", 3000000, LANG_RU, "АВИА");
    label_eq("SEA (en, no zone)", 17000000, LANG_EN, "SEA");
    label_eq("SEA (ru, no zone)", 17000000, LANG_RU, "МОРЕ");
    label_eq("CB (en, no zone)", 27135000, LANG_EN, "CB");
    label_eq("CB (ru, no zone)", 27135000, LANG_RU, "СИ-БИ");

    /* Region 2: 29.0 MHz is AM (29.2..29.3), 10 m bands differ. */
    band_region = 1;
    label_eq("10 m AM (R2)", 29000000, LANG_EN, "10m AM");
    band_region = 0;

    /* Band scan ranges: 11 ranges, edges and names; index 3 = 40 m (the default scan_band). */
    static const uint32_t lo[11] = {1800000, 3500000, 5330500, 7000000, 10100000, 14000000,
                                    18068000, 21000000, 24890000, 28000000, 26965000};
    static const uint32_t hi[11] = {2000000, 4000000, 5405000, 7300000, 10150000, 14350000,
                                    18168000, 21450000, 24990000, 29700000, 27405000};
    static const char *const en[11] = {"160m", "80m", "60m", "40m", "30m", "20m", "17m", "15m", "12m", "10m", "CB"};
    static const char *const ru[11] = {"160м", "80м", "60м", "40м", "30м", "20м", "17м", "15м", "12м", "10м", "СИ-БИ"};
    int bsc = bandscan_count() == 11, edges = 1, names = 1;
    for (int i = 0; i < 11 && i < bandscan_count(); i++) {
        edges &= bandscan_lo(i) == lo[i] && bandscan_hi(i) == hi[i] && bandscan_lo(i) < bandscan_hi(i);
        names &= !strcmp(bandscan_name(i, LANG_EN), en[i]) && !strcmp(bandscan_name(i, LANG_RU), ru[i]);
    }
    ok("bandscan: 11 ranges", bsc);
    ok("bandscan: lo/hi of every range", edges);
    ok("bandscan: names en / ru", names);
    ok("bandscan: default index 3 = 40 m (7.0..7.3 MHz)", bandscan_lo(3) == 7000000 && bandscan_hi(3) == 7300000 &&
       !strcmp(bandscan_name(3, LANG_EN), "40m"));
    ok("bandscan: out of range", bandscan_name(-1, LANG_EN) == NULL && bandscan_name(11, LANG_EN) == NULL &&
       bandscan_lo(-1) == 0 && bandscan_hi(11) == 0);

    /* Slot default of the CB slot: {0, 7, 27135000} = AM, channel 15. */
    ok("slot_defaults[18] = {0, 7, 27135000} (AM, ch 15)", slot18_default_ok());

    if (fails) {
        printf("%d FAILED\n", fails);
        return 1;
    }
    printf("all ok\n");
    return 0;
}
