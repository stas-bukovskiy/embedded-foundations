/* filter.h: moving average of the last FILTER_SIZE sensor readings. */
#ifndef FILTER_H
#define FILTER_H

#include <stdint.h>

#define FILTER_SIZE 8u   /* N: more = calmer, but slower to follow a change */

typedef struct {
    uint16_t samples[FILTER_SIZE];  /* the window: the last N readings */
    uint32_t sum;                   /* all values in samples added together */
    uint32_t index;                 /* slot of the oldest reading, replaced next */
    uint32_t count;                 /* how many real readings we have, stops at N */
} filter_t;

/* Empty the filter. Call once before the first filter_update(). */
void filter_init(filter_t *f);

/* Put one new reading in, get the new average back. */
uint16_t filter_update(filter_t *f, uint16_t sample);

#endif /* FILTER_H */
