#include "timebase.h"
#include <time.h>
#include <unistd.h>

bool timebase_tick_1hz(void)
{
    static time_t last = 0;

    time_t now = time(NULL);

    if (now != last) {
        last = now;
        return true;
    }

    return false;
}

void timebase_delay_ms(int ms)
{
    usleep(ms * 1000);
}