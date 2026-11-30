#ifndef POCKET_UI_H
#define POCKET_UI_H
#include <stdint.h>
/* Overview: UP, P1, P3, P2, P5, P4, P6, P7. Settings: left,right,footer. */
typedef struct { int32_t x,y,w,h; } PocketBox;
void pocket_native_init(void);
void pocket_native_layout(uint32_t page, PocketBox boxes[8]);
#endif
