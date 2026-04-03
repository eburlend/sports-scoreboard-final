#ifndef FPGA_H
#define FPGA_H

#include <stdint.h>
#include <stdbool.h>

bool fpga_init(void);
void fpga_close(void);

uint32_t fpga_read_switches(void);
uint32_t fpga_read_keys(void);

void fpga_write_leds(uint32_t value);
void fpga_write_hex_low(uint32_t value);
void fpga_write_hex_high(uint32_t value);

#endif