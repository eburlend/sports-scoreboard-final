#include "fpga.h"
#include "config.h"

#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <stdio.h>

static int s_mem_fd = -1;
static volatile uint8_t *s_lw_base = NULL;

static volatile uint32_t *s_led_ptr = NULL;
static volatile uint32_t *s_hex_low_ptr = NULL;
static volatile uint32_t *s_hex_high_ptr = NULL;
static volatile uint32_t *s_sw_ptr = NULL;
static volatile uint32_t *s_key_ptr = NULL;

bool fpga_init(void)
{
    s_mem_fd = open("/dev/mem", O_RDWR | O_SYNC);
    if (s_mem_fd < 0) {
        perror("open /dev/mem");
        return false;
    }

    s_lw_base = mmap(NULL, LW_BRIDGE_SPAN,
                     PROT_READ | PROT_WRITE,
                     MAP_SHARED,
                     s_mem_fd,
                     LW_BRIDGE_BASE);

    if (s_lw_base == MAP_FAILED) {
        perror("mmap");
        close(s_mem_fd);
        s_mem_fd = -1;
        s_lw_base = NULL;
        return false;
    }

    s_led_ptr = (volatile uint32_t*)(s_lw_base + LEDR_OFFSET);
    s_hex_low_ptr = (volatile uint32_t*)(s_lw_base + HEX3_HEX0_OFFSET);
    s_hex_high_ptr = (volatile uint32_t*)(s_lw_base + HEX5_HEX4_OFFSET);
    s_sw_ptr = (volatile uint32_t*)(s_lw_base + SW_OFFSET);
    s_key_ptr = (volatile uint32_t*)(s_lw_base + KEY_OFFSET);

    return true;
}

void fpga_close(void)
{
    if (s_lw_base && s_lw_base != (volatile uint8_t*)MAP_FAILED) {
        munmap((void*)s_lw_base, LW_BRIDGE_SPAN);
        s_lw_base = NULL;
    }

    if (s_mem_fd >= 0) {
        close(s_mem_fd);
        s_mem_fd = -1;
    }
}

uint32_t fpga_read_switches(void)
{
    return s_sw_ptr ? *s_sw_ptr : 0U;
}

uint32_t fpga_read_keys(void)
{
    return s_key_ptr ? *s_key_ptr : 0U;
}

void fpga_write_leds(uint32_t value)
{
    if (s_led_ptr) {
        *s_led_ptr = value;
    }
}

void fpga_write_hex_low(uint32_t value)
{
    if (s_hex_low_ptr) {
        *s_hex_low_ptr = value;
    }
}

void fpga_write_hex_high(uint32_t value)
{
    if (s_hex_high_ptr) {
        *s_hex_high_ptr = value;
    }
}