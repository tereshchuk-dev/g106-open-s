/* I2S2 audio with the codec. */
#ifndef AUDIO_H
#define AUDIO_H

#include <stdbool.h>
#include <stdint.h>

#define AUDIO_FS     48000
#define AUDIO_BLOCK  32

typedef enum {
    AUDIO_OFF,
    AUDIO_TONE,
    AUDIO_MIC,
    AUDIO_IQ,
    AUDIO_USB,
    AUDIO_LSB,
    AUDIO_CW,
    AUDIO_CWR,
    AUDIO_AM,
    AUDIO_NFM,
    AUDIO_TX_CARRIER,
    AUDIO_TX_USB,
    AUDIO_TX_LSB,
    AUDIO_TX_SSB_U,
    AUDIO_TX_SSB_L,
    AUDIO_TX_AM,
    AUDIO_TX_NFM,
    AUDIO_TX_NULL,
} audio_mode_t;

void audio_set_swap(bool in, bool out);
/* Debug menu: state of the I2S2 slaves. */
typedef struct {
    uint32_t rx_sr, tx_sr, rx_pos, tx_pos, restarts;
    int last;
    bool ws, swap_in, swap_out;
} audio_i2s_info_t;
void audio_i2s_info(audio_i2s_info_t *o);
/* Re-lock both slaves on the running codec clocks (see audio.c). 0 ok. */
int audio_i2s_restart(void);
void audio_stop(void);
int audio_start(void);
void audio_set_mode(audio_mode_t m);
void audio_set_gain(float g);
/* Peak |input| per channel since last call, as fraction of full scale. */
void audio_stats(float *peak_l, float *peak_r, uint32_t *blocks);
/* Demodulator: input level before AGC. */
float audio_signal_level(void);
float audio_agc_gain(void);
/* TX output: power factor, DC offsets; tx_level() is the current ramp 0..1. */
void audio_set_tx(float power, int32_t dc_i, int32_t dc_q);
void audio_tx_ramp(bool up);           /* 10 ms ramp, as stock CW keying */
/* TX I/Q balance: amp in 0.005 %, phase in 0.005 degrees. */
void audio_set_tx_iq(int amp, int phase);
/* Own: mic equaliser (TX, mic only), each band -12..+12 dB. */
void audio_set_mic_eq(int low_db, int mid_db, int high_db);
/* Own: RX equaliser (not in L-D / U-D). */
void audio_set_rx_eq(int low_db, int mid_db, int high_db);
/* Own: speech compressor 0 = off .. 10. */
void audio_set_comp(int level);
/* Own: controlled envelope SSB; level 0 = off, 1.. = 0..12 dB drive. */
#define CESSB_LEVEL_MAX 13
void audio_set_cessb(int level);
/* TX audio source: false = microphone (left ADC). */
void audio_set_tx_source(bool data);
float audio_tx_level(void);
/* Diagnostics: DSP interrupt CPU load in % of the block period since last call. */
void audio_cpu_load(uint32_t *avg_pct, uint32_t *max_pct);
/* Spectrum: start capturing n front-end I/Q pairs (interleaved) into buf. */
void audio_spectrum_capture(float *buf, unsigned n);
bool audio_spectrum_ready(void);
/* Diagnostics: accumulated cycles per RX stage. */
void audio_profile(uint32_t out[4]);
/* NaN/inf guard: DSP state resets and first bad variable; 0 = never. */
void audio_dsp_faults(uint32_t *resets, uint32_t *first);
/* Adaptive RX I/Q balance in use: I gain and Q += phase * I. */
void audio_iq_balance(float *gain, float *phase);
/* Power at the SSB/CW demodulator output for both sidebands. */
void audio_sideband_power(float *usb, float *lsb);
/* Diagnostics: capture n raw I/Q pairs (interleaved I, Q; blocks until done). */
void audio_capture_iq(float *buf, unsigned n);
/* TX voice: peak level before the limiter, 1.0 = limiter threshold. */
float audio_tx_peak(void);
/* Upper AGC gain limit in dB (stock-like AGC; tuning aid). */
void audio_set_agc_max(float db);
/* Own: AGC speed (HARD = stock). */
enum { AGC_OFF, AGC_SOFT, AGC_MED, AGC_HARD };
void audio_set_agc(int speed);
/* SSB/AM receive band-pass (16 kHz FIR, up to 6 kHz), lo..hi Hz. */
void audio_set_rx_filter(float lo_hz, float hi_hz);
/* Own: LOW CUT. */
void audio_set_low_cut(float hz);
/* Own: AM TX carrier level 1..20. */
void audio_set_am_drive(int level);
enum { AM_TX_OWN, AM_TX_G90, AM_TX_G106, AM_TX_COUNT };
void audio_set_am_type(int type);
/* Own: NFM peak deviation (RX and TX), Hz. */
void audio_set_nfm_dev(int hz);
/* Own: NFM squelch gate. */
void audio_set_sql_gate(bool open);
/* CW band-pass: tone and bandwidth in Hz. */
void audio_set_cw_filter(float tone_hz, float bw_hz);
void audio_cwdec_enable(bool on);
int audio_cwdec_read(float *p, int max);
void audio_set_nr(int level);
#define NOTCH_HZ_LO  20      /* DSP floor: mains hum 50/60 Hz лежит ниже диапазона настройки NOTCH_HZ_MIN */
#define NOTCH_HZ_MIN 100      /* настройка: set_notch_hz и audio_auto_tune */
#define NOTCH_HZ_MAX 3000
#define NOTCH_Q_MIN  10
#define NOTCH_Q_MAX  50
#define NOTCH_AUTO_Q 20       /* mains hum and automatic notch */
/* One notch biquad: manual / mains hum 50 or 60 Hz. */
void audio_set_notch(int on, int hz, int q);
/* Own: automatic notch (SSB, Q NOTCH_AUTO_Q): enable, tune to Hz, release. */
void audio_set_auto(int on);
void audio_auto_tune(float hz);
void audio_auto_clear(void);
void audio_set_nb(int level);

#endif
