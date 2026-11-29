#ifndef __BOARD_TOUCH_RESERVED_H
#define __BOARD_TOUCH_RESERVED_H

/*
 * Touch is intentionally not ported yet. Keep this board-level hook in main so
 * a future FT3269/I2C implementation can be added without changing the LCD API.
 */
void Board_TouchReservedInit(void);

#endif
