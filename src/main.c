#include "app.h"
#include "io.h"
#include <signal.h>
#include <stdio.h>

static volatile int running = 1;

static void handle_sig(int sig)
{
    (void)sig;
    running = 0;
}

int main(void)
{
    signal(SIGINT, handle_sig);
    signal(SIGTERM, handle_sig);

    io_init();

    printf("Starting Scoreboard...\n");
    app_run(&running);

    io_shutdown();
    printf("Exited cleanly\n");

    return 0;
}