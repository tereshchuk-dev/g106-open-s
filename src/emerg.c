/* Emergency frequencies table. */
#include "emerg.h"
#include "settings.h"   /* MODE_* only */

const emerg_t emerg_tab[] = {
    /* Russian emergency block (first 14 rows). */
    {1931000, MODE_LSB, "RAS SIB 1.9",  "РАС СИБИРИ 1.9"},
    {3651000, MODE_LSB, "RAS SIB R",    "РАС СИБ. РЕЗ."},
    {3730000, MODE_LSB, "RAS RU 80",    "РАС РОССИИ 80"},
    {3760000, MODE_LSB, "RAS R1 80",    "РАС Р-1 80"},
    {4150000, MODE_USB, "CRC EMER",     "ЦРЦ МЧС"},
    {7090000, MODE_LSB, "RAS SIB R",    "РАС СИБ. РЕЗ."},
    {7110000, MODE_LSB, "RAS R1 40",    "РАС Р-1 40"},
    {14292000, MODE_USB, "RAS RU 20",   "РАС РОССИИ 20"},
    {14300000, MODE_USB, "RAS R1-3 20", "РАС Р-1-3 20"},
    {14347000, MODE_USB, "RAS RU 20",   "РАС РОССИИ 20"},
    {18160000, MODE_USB, "RAS R1-3 17", "РАС Р-1-3 17"},
    {21360000, MODE_USB, "RAS R1-3 15", "РАС Р-1-3 15"},
    {27065000, MODE_AM,  "CB 9 EMER",   "СИ-БИ 9 АВАР"},
    {27185000, MODE_AM,  "CB 19",       "СИ-БИ 19"},
    /* International GMDSS / distress. */
    {2182000, MODE_AM,   "MAR DISTRESS", "МОРЕ БЕДСТВИЕ"},
    {4125000, MODE_USB,  "GMDSS 4",      "GMDSS 4"},
    {6215000, MODE_USB,  "GMDSS 6",      "GMDSS 6"},
    {8291000, MODE_USB,  "GMDSS 8",      "GMDSS 8"},
    {12290000, MODE_USB, "GMDSS 12",     "GMDSS 12"},
    {16420000, MODE_USB, "GMDSS 16",     "GMDSS 16"},
    {3023000, MODE_USB,  "AIR SAR 3",    "АВИА СПАС 3"},
    {5680000, MODE_USB,  "AIR SAR 5",    "АВИА СПАС 5"},
    {4182000, MODE_AM,   "DISTRESS 4",   "БЕДСТВИЕ 4"},
    {8364000, MODE_AM,   "DISTRESS 8",   "БЕДСТВИЕ 8"},
    {12546000, MODE_AM,  "DISTRESS 12",  "БЕДСТВИЕ 12"},
};
const int emerg_count = (int)(sizeof emerg_tab / sizeof emerg_tab[0]);
