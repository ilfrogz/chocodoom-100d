#include "i_timer.h"
#include "doomtype.h"
#include "dryos.h"

int I_GetTime(void)
{
    return (get_ms_clock() * TICRATE) / 1000;
}

int I_GetTimeMS(void)
{
    return get_ms_clock();
}

void I_Sleep(int ms)
{
    msleep(ms);
}

void I_WaitVBL(int count)
{
    msleep((count * 1000) / 70);
}

void I_InitTimer(void)
{
}
