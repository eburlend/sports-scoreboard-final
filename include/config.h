#ifndef CONFIG_H
#define CONFIG_H

#define APP_NAME "DE10 Sports Scoreboard"
#define APP_VERSION "0.5.0"


#define LW_BRIDGE_BASE 0xFF200000
#define LW_BRIDGE_SPAN 0x00005000


#define LEDR_OFFSET      0x0000
#define HEX3_HEX0_OFFSET 0x0020
#define HEX5_HEX4_OFFSET 0x0030
#define SW_OFFSET        0x0040
#define KEY_OFFSET       0x0050

#define LOOP_DELAY_MS 50

#endif