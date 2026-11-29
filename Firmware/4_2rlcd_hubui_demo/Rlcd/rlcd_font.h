#ifndef RLCD_FONT_H
#define RLCD_FONT_H
#include <stdint.h>
/* 1: Alibaba PuHuiTi Medium (default); 0: original Microsoft YaHei. */
#ifndef RLCD_FONT_ALIBABA
#define RLCD_FONT_ALIBABA 1
#endif
typedef struct { uint32_t code; uint8_t advance; uint32_t rows[20]; } RlcdGlyph;
extern const RlcdGlyph rlcd_glyphs[];
extern const unsigned rlcd_glyph_count;
extern const RlcdGlyph rlcd_rate_glyphs[], rlcd_unit_glyphs[];
extern const unsigned rlcd_rate_glyph_count, rlcd_unit_glyph_count;
#endif
