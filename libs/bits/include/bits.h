/* bits.h — PUBLIC interface of the bits module.
 * Like the exported (capitalised) part of a Go package:
 * only declarations here, no implementation.
 */
#ifndef BITS_H   /* include guard: stops the file being included twice */
#define BITS_H

#include <stdbool.h>
#include <stdint.h>

uint32_t bit_set(uint32_t value, uint8_t bit);
uint32_t bit_clear(uint32_t value, uint8_t bit);
bool     bit_read(uint32_t value, uint8_t bit);

#endif /* BITS_H */
