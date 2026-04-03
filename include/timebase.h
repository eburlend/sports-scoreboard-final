#ifndef TIMEBASE_H
#define TIMEBASE_H

#include <stdbool.h>

bool timebase_tick_1hz(void);
void timebase_delay_ms(int ms);

#endif