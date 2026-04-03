#include "io.h"
#include "fpga.h"

static bool s_fpga_ok = false;

void io_init(void)
{
    s_fpga_ok = fpga_init();

    if (s_fpga_ok) {
        fpga_write_leds(0);
        fpga_write_hex_low(0);
        fpga_write_hex_high(0);
    }
}

void io_shutdown(void)
{
    if (s_fpga_ok) {
        fpga_write_leds(0);
        fpga_write_hex_low(0);
        fpga_write_hex_high(0);
        fpga_close();
        s_fpga_ok = false;
    }
}

uint32_t io_read_switches(void)
{
    return s_fpga_ok ? fpga_read_switches() : 0U;
}

uint32_t io_read_keys(void)
{
    return s_fpga_ok ? fpga_read_keys() : 0U;
}

void io_write_leds(uint32_t value)
{
    if (s_fpga_ok) {
        fpga_write_leds(value);
    }
}

void io_write_hex_low(uint32_t value)
{
    if (s_fpga_ok) {
        fpga_write_hex_low(value);
    }
}

void io_write_hex_high(uint32_t value)
{
    if (s_fpga_ok) {
        fpga_write_hex_high(value);
    }
}