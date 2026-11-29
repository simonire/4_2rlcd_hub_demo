#ifndef RLCD_FONT_H
#define RLCD_FONT_H
#include <stdint.h>
typedef struct { uint32_t code; uint8_t advance; uint32_t rows[20]; } RlcdGlyph;
extern const RlcdGlyph rlcd_glyphs[];
extern const unsigned rlcd_glyph_count;
#endif
