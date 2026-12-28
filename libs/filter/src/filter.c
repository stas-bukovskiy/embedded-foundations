/* filter.c: moving average with a circular buffer and a running sum. */
#include "filter.h"

void filter_init(filter_t *f)
{
   for (uint32_t i = 0u; i < FILTER_SIZE; i++) {
      f->samples[i] = 0u;
   }
   f->sum = 0u;
   f->index = 0u;
   f->count = 0u;
}

uint16_t filter_update(filter_t *f, uint16_t sample)
{
    f->sum -= f->samples[f->index];
    f->samples[f->index] = sample;
   
    f->index++;
    if (f->index >= FILTER_SIZE) {
      f->index = 0u;
    }
   
    f->sum += sample;
   
    if (f->count < FILTER_SIZE) {
      f->count++;
    }
    return (uint16_t)(f->sum / f->count);
}
