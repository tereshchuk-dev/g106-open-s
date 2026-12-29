/* Fonts and icons of the original UI (generated at build time). */
#ifndef GFX_DATA_H
#define GFX_DATA_H

#include <stdint.h>

typedef struct {
    uint8_t w, adv, bpl;
    uint16_t off;
} gfx_glyph_t;

typedef struct {
    uint8_t height, baseline;
    uint8_t first, last;
    const gfx_glyph_t *glyphs;
    const uint8_t *bits;
} gfx_font_t;

typedef struct {
    uint16_t w, h, bpl;
    const uint8_t *bits;
} gfx_bitmap_t;

extern const gfx_font_t font8;
extern const gfx_font_t font_freq;
extern const gfx_font_t font6;
extern const gfx_font_t font16;
extern const gfx_font_t font_fm;
extern const uint8_t font8_cyr_bits[66][8];
extern const uint8_t font16_cyr_bits[66][16];

extern const gfx_bitmap_t icon_vfo;
extern const gfx_bitmap_t icon_x14;
extern const gfx_bitmap_t icon_x50;
extern const gfx_bitmap_t icon_x63;
extern const gfx_bitmap_t icon_x86;
extern const gfx_bitmap_t icon_cat;
extern const gfx_bitmap_t icon_x109;
extern const gfx_bitmap_t img_boot;
extern const gfx_bitmap_t icon_e;
extern const gfx_bitmap_t icon_tx;

#endif
