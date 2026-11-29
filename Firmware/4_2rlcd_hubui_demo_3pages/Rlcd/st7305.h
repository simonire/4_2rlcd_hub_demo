#ifndef __ST7305_H
#define __ST7305_H

#include "CH58x_common.h"

#define ST7305_WIDTH         400U
#define ST7305_HEIGHT        300U
#define ST7305_COLOR_WHITE   0U
#define ST7305_COLOR_BLACK   1U

void ST7305_Init(void);
void ST7305_Clear(void);
void ST7305_Fill(uint8_t pattern);
void ST7305_DrawPixel(uint16_t x, uint16_t y, uint8_t color);
void ST7305_FillRect(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t color);
void ST7305_InvertRect(uint16_t x, uint16_t y, uint16_t width, uint16_t height);
void ST7305_Flush(void);
uint8_t ST7305_ReadTE(void);

#endif
