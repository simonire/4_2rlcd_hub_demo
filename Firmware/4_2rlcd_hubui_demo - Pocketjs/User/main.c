#include "CH58x_common.h"
#include "board_touch_reserved.h"
#include "st7305.h"
extern void pocket_native_init(void);
#include "rlcd_demo.h"
int main(void) {
    HSECFG_Capacitance(HSECap_18p);
    SetSysClock(SYSCLK_FREQ);
    Board_TouchReservedInit();
    ST7305_Init();
    pocket_native_init();
    RlcdDemo_Init();
    for (;;) { mDelaymS(1000); RlcdDemo_Tick1s(); }
}
