#ifndef SCOREBOARD_H
#define SCOREBOARD_H

typedef struct
{
    int home;
    int away;
    int heartbeat;
    unsigned int prev_keys;
} scoreboard_t;

void scoreboard_init(scoreboard_t *s);
void scoreboard_update(scoreboard_t *s);
void scoreboard_display(scoreboard_t *s);

#endif