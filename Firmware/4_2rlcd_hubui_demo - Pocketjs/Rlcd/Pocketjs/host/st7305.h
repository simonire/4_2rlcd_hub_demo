#ifndef ST7305_H
#define ST7305_H
#include <stdint.h>
#define ST7305_COLOR_WHITE 0
#define ST7305_COLOR_BLACK 1
void ST7305_DrawPixel(uint16_t x,uint16_t y,uint8_t c);
void ST7305_FillRect(uint16_t x,uint16_t y,uint16_t w,uint16_t h,uint8_t c);
void ST7305_Clear(void);
void ST7305_Flush(void);
#endif
