#include "app.h"
#include "scoreboard.h"
#include "timebase.h"
#include <stdio.h>

void app_run(volatile int *running)
{
    scoreboard_t board;

    scoreboard_init(&board);
    printf("Running scoreboard...\n");

    while (*running)
    {
        scoreboard_update(&board);
        scoreboard_display(&board);
        timebase_delay_ms(50);
    }
}