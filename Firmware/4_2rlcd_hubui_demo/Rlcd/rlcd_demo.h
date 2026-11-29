#ifndef RLCD_DEMO_H
#define RLCD_DEMO_H
#include <stdint.h>
/* Legacy rate-page name aliases the merged dashboard. */
typedef enum { RLCD_OVERVIEW=0, RLCD_RATES=RLCD_OVERVIEW, RLCD_SETTINGS=1 } RlcdPage;
typedef enum { RLCD_TYPICAL, RLCD_ALL_CONNECTED, RLCD_DISCONNECTED } RlcdScene;
/* Call from main loop, not ISR. All data is simulated, units 0.01 MiB/s. */
void RlcdDemo_Init(void);
void RlcdDemo_Tick1s(void);
void RlcdDemo_SetPage(RlcdPage page);
void RlcdDemo_NextPage(void);
void RlcdDemo_SetScene(RlcdScene scene);
void RlcdDemo_SetAutoCycle(uint8_t enabled);
void RlcdDemo_SetAnimation(uint8_t enabled);
void RlcdDemo_Render(void);
#endif
