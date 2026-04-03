#ifndef IO_H
#define IO_H

#include <stdint.h>
#include <stdbool.h>

void io_init(void);
void io_shutdown(void);

uint32_t io_read_switches(void);
uint32_t io_read_keys(void);

void io_write_leds(uint32_t value);
void io_write_hex_low(uint32_t value);
void io_write_hex_high(uint32_t value);

#endif