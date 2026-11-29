#include "CH58x_common.h"
#include "board_touch_reserved.h"
#include "st7305.h"
#include "rlcd_demo.h"

int main(void)
{
    HSECFG_Capacitance(HSECap_18p);
    SetSysClock(SYSCLK_FREQ);
    Board_TouchReservedInit(); /* Reserved only: no touch bus initialized. */
    ST7305_Init();
    RlcdDemo_Init();
    while(1) {
        mDelaymS(1000);
        RlcdDemo_Tick1s(); /* Demo cadence; includes draw/transfer time. */
    }
}
