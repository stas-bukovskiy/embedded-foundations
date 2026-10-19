/* bits.c — implementation of the bits module.
 * Helpers marked `static` are private to this file
 * (like unexported lower-case functions in Go).
 */
#include "bits.h"

static uint32_t mask(uint8_t bit)
{
    return (uint32_t)1u << (bit & 31u);
}

uint32_t bit_set(uint32_t value, uint8_t bit)
{
    return value | mask(bit);
}

uint32_t bit_clear(uint32_t value, uint8_t bit)
{
    return value & ~mask(bit);
}

bool bit_read(uint32_t value, uint8_t bit)
{
    return (value & mask(bit)) != 0u;
}
