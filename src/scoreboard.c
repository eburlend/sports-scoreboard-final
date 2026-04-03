#include "scoreboard.h"
#include "io.h"
#include <stdio.h>

/* 7-segment encoding */
static unsigned char seg_map[10] =
{
    0x3F, /* 0 */
    0x06, /* 1 */
    0x5B, /* 2 */
    0x4F, /* 3 */
    0x66, /* 4 */
    0x6D, /* 5 */
    0x7D, /* 6 */
    0x07, /* 7 */
    0x7F, /* 8 */
    0x6F  /* 9 */
};

static unsigned char get_seg(int val)
{
    if (val < 0 || val > 9) return 0x00;
    return seg_map[val];
}

static int clamp(int val)
{
    if (val < 0) return 0;
    if (val > 99) return 99;
    return val;
}

void scoreboard_init(scoreboard_t *s)
{
    s->home = 0;
    s->away = 0;
    s->heartbeat = 0;
    s->prev_keys = io_read_keys();

    printf("Scoreboard initialized: 00-00\n");
}

void scoreboard_update(scoreboard_t *s)
{
    unsigned int sw = io_read_switches();
    unsigned int keys = io_read_keys();

    int is_home = (sw & 0x1);
    int points;

    if (sw & 0x4) points = 3;
    else if (sw & 0x2) points = 2;
    else points = 1;

    int key0 = (!(keys & 0x1)) && (s->prev_keys & 0x1);
    int key1 = (!(keys & 0x2)) && (s->prev_keys & 0x2);
    int key2 = (!(keys & 0x4)) && (s->prev_keys & 0x4);

    if (key0)
    {
        if (is_home)
            s->home = clamp(s->home + points);
        else
            s->away = clamp(s->away + points);
    }

    if (key1)
    {
        if (is_home)
            s->home = clamp(s->home - 1);
        else
            s->away = clamp(s->away - 1);
    }

    if (key2)
    {
        s->home = 0;
        s->away = 0;
    }

    s->prev_keys = keys;
    s->heartbeat ^= 1;
}

void scoreboard_display(scoreboard_t *s)
{
    int h_t = s->home / 10;
    int h_o = s->home % 10;
    int a_t = s->away / 10;
    int a_o = s->away % 10;

    unsigned int hex_high =
        (get_seg(h_t) << 8) |
        get_seg(h_o);

    unsigned int hex_low =
        (get_seg(a_t) << 8) |
        get_seg(a_o);

    io_write_hex_high(hex_high);
    io_write_hex_low(hex_low);

    unsigned int leds = 0x1;

    if (s->heartbeat)
        leds |= (1 << 9);

    leds |= (io_read_switches() << 1);

    io_write_leds(leds);
}