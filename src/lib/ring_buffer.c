#include "ring_buffer.h"
#include <stddef.h>

bool ring_buffer_push(ring_buffer_t *buf, uint8_t val) {
    if (buf == NULL) {
        return false;
    }
    uint32_t next = (buf->head + 1U) % RING_BUFFER_SIZE;
    if (next == buf->tail) {
        return false;
    }
    buf->data[buf->head] = val;
    buf->head = next;
    return true;
}

bool ring_buffer_pop(ring_buffer_t *buf, uint8_t *val) {
    if ((buf == NULL) || (val == NULL)) {
        return false;
    }
    if (buf->head == buf->tail) {
        return false;
    }
    *val = buf->data[buf->tail];
    buf->tail = (buf->tail + 1U) % RING_BUFFER_SIZE;
    return true;
}
