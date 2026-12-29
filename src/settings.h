/* Persistent settings in the stock EEPROM format. */
#ifndef SETTINGS_H
#define SETTINGS_H

#include <stdbool.h>
#include <stdint.h>

#define NUM_BAND_SLOTS 21
#define NUM_MEMORIES   50
#define NUM_FM_CHANNELS 211     /* 87.0 .. 108.0 MHz, 100 kHz */

enum { MODE_LSB, MODE_LD, MODE_USB, MODE_UD, MODE_CW, MODE_CWR, MODE_NFM, MODE_AM, MODE_COUNT };

typedef struct {
    uint16_t flags;
    uint16_t mode;
    uint32_t freq;
} vfo_t;

/* Stock "work params" at EEPROM 0x0C00 (RAM 0x2000205c in stock). */
typedef struct {
    vfo_t vfo[2];
    uint16_t flags;         /* bit0 memory, bit1 lock, bit2 split, bit4 beep, bit5 FM, bit8 PC11, bit9 full band */
    int16_t page;           /* soft-key page 0..4 */
    uint8_t band;           /* band slot 0..20 */
    uint8_t mem_ch;         /* 0..49 */
    uint8_t cur_vfo;        /* 0 = A, 1 = B */
    uint8_t _pad0;
    int16_t volume;         /* 0..46 */
    int16_t dsp_opt;        /* 0..2 */
    uint32_t fm_freq;
    uint32_t _rsv;
    int16_t digit[3];       /* tuning-step digit per mode group */
    uint16_t _pad1;
    uint32_t crc;
} workparams_t;

_Static_assert(sizeof(workparams_t) == 0x30, "stock work params layout");
_Static_assert(__builtin_offsetof(workparams_t, volume) == 0x18, "stock work params layout");
_Static_assert(__builtin_offsetof(workparams_t, digit) == 0x24, "stock work params layout");
_Static_assert(__builtin_offsetof(workparams_t, crc) == 0x2C, "stock work params layout");

#define WP_FLAG_MEMORY    (1u << 0)
#define WP_FLAG_LOCK      (1u << 1)
#define WP_FLAG_SPLIT     (1u << 2)
#define WP_FLAG_QSK       (1u << 3)
#define WP_FLAG_BEEP      (1u << 4)
#define WP_FLAG_FM        (1u << 5)
#define WP_FLAG_BACKLIGHT (1u << 8)
#define WP_FLAG_FULLBAND  (1u << 9)

/* Stock "settings" block at EEPROM 0x0540 (RAM 0x20001fc4). */
typedef struct {
    int16_t cw_tone;        /* +0x00 500..1000 Hz */
    int16_t qsk_time;       /* +0x02 0..1000 ms */
    int16_t cw_ratio;       /* +0x04 0..4 = dash/dot 2.0..4.0 */
    int16_t cw_filter;      /* +0x06 0..2 = 50/250/500 Hz */
    uint8_t unk08;          /* +0x08 (default 1) */
    uint8_t disp;           /* +0x09 0..2 = SCOPE+S / SCOPE / BIG SCOPE */
    uint8_t key_speed;      /* +0x0A 5..50 WPM */
    uint8_t key_mode;       /* +0x0B 0..2 = MAN / AUTO-L / AUTO-R */
    uint8_t iambic;         /* +0x0C 0..1 = MODE-A / MODE-B */
    uint8_t _pad0d[3];
    int32_t tx_dc_i;        /* +0x10 TX carrier-null DC offset I (x256 int32 units) */
    int32_t tx_dc_q;        /* +0x14 Q */
    int16_t tx_iq[10][2];   /* +0x18 per-band TX IQ {amp 0.005 %, phase 0.005 deg} */
    uint32_t crc;
} stock_settings_t;

_Static_assert(sizeof(stock_settings_t) == 0x44, "stock settings layout");
_Static_assert(__builtin_offsetof(stock_settings_t, tx_dc_i) == 0x10, "stock settings layout");

/* Stock "param2" at EEPROM 0x1000 (RAM 0x2000037c), CRC over 1 word at +4. */
typedef struct {
    uint8_t mic_gain;       /* 0..30 = MICPGA 0..15 dB */
    uint8_t flags;
    uint8_t _pad[2];
    uint32_t crc;
} param2_t;

extern param2_t param2;

/* TX calibration limits (TX IQ CAL editor and the EEPROM load clamp). */
#define CAL_DC_MAX 1000000
#define CAL_IQ_MAX 2000

extern stock_settings_t stock_settings;
extern vfo_t memories[NUM_MEMORIES];

#define MEM_VALID(v) (((v).flags & 0xFF00) == 0xAA00)
extern workparams_t wp;
/* FM channel table: one byte per 100 kHz, 0xAA = stored (SEEK). */
extern uint8_t fm_channels[NUM_FM_CHANNELS];
extern vfo_t band_slots[NUM_BAND_SLOTS];
enum { FILT_SSB, FILT_DATA, FILT_AM, FILT_NFM, FILT_COUNT };
extern uint8_t filt_hi[FILT_COUNT];
extern uint8_t scope_zoom;
extern uint8_t mic_eq[3];
extern uint8_t rx_eq[3];
extern uint8_t comp_level;
extern uint8_t mic_gain;
extern uint8_t agc_mode;
/* Own: squelch threshold, S-meter scale 0..30, 0 = off (own block v31, default SQL_DEFAULT).
 * 10 -> opens at 2*10 = 20 (S-meter scale; -121 dBm at 0, so 20 = -101 dBm): +6 dB over the NFM
 * noise reading (14), +11 dB over SSB (9); closes at 17, still above the NFM noise 14. */
#define SQL_DEFAULT 10
extern uint8_t sql_thr;
/* Own setting: LCD contrast level 0..CONTRAST_MAX. */
#define CONTRAST_MAX   20
#define CONTRAST_STOCK 10       /* stock register value 0x38 */
extern uint8_t lcd_contrast_lvl;
/* Own setting FREQ CAL: VersaClock crystal error in 0.01 ppm. */
#define FREQ_CAL_MAX 5000
extern int16_t freq_cal;
/* Own setting S-METER CAL: dB added to the RX level. */
#define SMETER_CAL_MAX 30
extern int16_t smeter_cal;
/* Own setting LOW CUT: common high-pass, 50..400 Hz. */
#define LOW_CUT_MIN 50
#define LOW_CUT_MAX 400
extern int16_t low_cut_hz;
#define AM_DRIVE_DEFAULT 6
#define AM_DRIVE_MAX     20
extern uint8_t am_drive;
#define CW_DEC_LEVEL_MAX 20
extern uint8_t cw_dec;
extern uint8_t cw_dec_level;
/* Own: receive noise reduction on/off and its level 1..NR_LEVEL_MAX. */
#define NR_LEVEL_DEFAULT 5
extern uint8_t nr_on;
extern uint8_t nr_level;
#define STEP_DOT_DIGIT 2
extern uint8_t step_dot;
/* Own: UI language (own block v14). */
enum { LANG_EN, LANG_RU, LANG_COUNT };
extern uint8_t ui_lang;
/* Own: AM TX chain AM_TX_OWN / AM_TX_G90 / AM_TX_G106 (audio.h), own block v15. */
extern uint8_t am_tx_type;
/* Own: NFM deviation 2.5 / 3.5 / 4 / 5 kHz. */
enum { NFM_DEV_2K5, NFM_DEV_3K5, NFM_DEV_4K, NFM_DEV_5K, NFM_DEV_COUNT };
extern uint8_t nfm_dev;
/* Own: band label on the main screen. */
extern uint8_t band_label;
extern uint8_t auto_mode;
/* Own: controlled envelope SSB on TX. */
extern uint8_t cessb_level;
extern uint8_t band_push;
extern uint8_t tune_push;
/* Own: IARU region of the band plan, 0..2 = Region 1..3 (own block v21). */
extern uint8_t band_region;
/* Own: CW beacon: message and pause after it. */
#define MSG_COUNT 6
#define MSG_LEN   61
#define BEACON_PAUSE_MIN 5
#define BEACON_PAUSE_MAX 600
extern uint8_t beacon_msg;
extern int16_t beacon_pause;
/* Own: waterfall (2D spectrum history) in BIG SCOPE. */
extern uint8_t waterfall;

#define NB_LEVEL_MAX 10
extern uint8_t notch_q, nb_on, nb_level;
extern int16_t notch_hz;
/* Own: notch mode (own block v31, default mains 50 Hz). */
enum { NOTCH_OFF = 0, NOTCH_MANUAL, NOTCH_HUM50, NOTCH_HUM60, NOTCH_AUTO };
extern uint8_t notch_mode;

#define SCAN_DWELL_MIN 200
#define SCAN_DWELL_MAX 2000
#define SCAN_HOLD_MIN  1
#define SCAN_HOLD_MAX  20
#define SCAN_LEVEL_MAX 60
extern uint16_t scan_dwell_ms;
extern uint8_t scan_hold_s, scan_level;
extern uint8_t scan_mask[7];
bool scan_ch_allowed(int ch);
/* Own: band scan range, index into bandplan.c bandscan_* (own block v27). */
extern uint8_t scan_band;

enum {
    FN_NONE, FN_VM, FN_AB, FN_MW, FN_MC, FN_CWF, FN_CWT, FN_CWR, FN_QSK, FN_KS, FN_KM, FN_IMB, FN_CSN,
    FN_SPL, FN_DIS, FN_BP, FN_VER, FN_WFM, FN_BSM, FN_MG, FN_TXP, FN_FILT, FN_ZOOM, FN_SQL, FN_SETT,
    FN_RIT, FN_XIT, FN_NR, FN_AGC, FN_COMP, FN_CESSB, FN_LCUT, FN_DEC, FN_MSG, FN_BCN, FN_SCAN, FN_EMERG, FN_COUNT
};
enum { KEYSET_PHONE, KEYSET_CW, KEYSET_DATA, KEYSET_COUNT };
#define KEY_PAGES 6
#define KEY_SLOTS (KEY_PAGES * 4)
extern uint8_t soft_keys[KEYSET_COUNT][KEY_SLOTS];
void settings_default_keys(int set);
int settings_save_keys(void);
/* Own: CW messages at EEPROM 0x1C00, 64 bytes each; '*' = call sign. */
void settings_read_message(int i, char out[MSG_LEN + 1]);
int settings_write_message(int i, const char *s);

/* Returns 0 if the stock work params were valid (CRC ok). */
int settings_load(void);
/* Call sign record at EEPROM 0x0500 {0xAA, len, char[16]} (stock CSN). */
void settings_read_callsign(char out[16]);
/* Write the call sign (at most 15 characters). */
int settings_write_callsign(const char *s);
int band_slot_of(uint32_t freq);
/* Write one memory channel (stock format). */
int settings_write_memory(int ch, const vfo_t *v);
/* Save stock blocks (CRC recomputed). <0 on EEPROM error. */
int settings_save_settings(void);
int settings_save_param2(void);
int settings_save_workparams(void);
int settings_save_fm_channels(void);
int settings_save_own(void);
/* Stock FACTORY RESET + own block (FREQ CAL and language kept). */
int settings_factory_reset(void);
int memory_find(int ch, int dir);
uint32_t band_slot_default(int slot);

#endif
