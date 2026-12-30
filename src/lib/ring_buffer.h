#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdbool.h>
#include <stdint.h>

/* One slot stays empty, so that full and empty look different. It holds 255 bytes. */
#define RING_BUFFER_SIZE 256U

typedef struct {
    uint8_t data[RING_BUFFER_SIZE];
    uint32_t head;
    uint32_t tail;
} ring_buffer_t;

bool ring_buffer_push(ring_buffer_t *buf, uint8_t val);
bool ring_buffer_pop(ring_buffer_t *buf, uint8_t *val);

#endif /* RING_BUFFER_H */
