#include "check.h"
#include "lib/ring_buffer.h"

int main(void) {
    ring_buffer_t buf = {0};
    uint8_t val = 0;

    /* first in, first out */
    CHECK(!ring_buffer_pop(&buf, &val));
    CHECK(ring_buffer_push(&buf, 0xAA));
    CHECK(ring_buffer_push(&buf, 0xBB));
    CHECK(ring_buffer_pop(&buf, &val) && val == 0xAA);
    CHECK(ring_buffer_pop(&buf, &val) && val == 0xBB);
    CHECK(!ring_buffer_pop(&buf, &val));

    /* a full buffer refuses the next byte and keeps what it has, also after wrapping round */
    for (unsigned i = 0; i < RING_BUFFER_SIZE - 1; i++) {
        CHECK(ring_buffer_push(&buf, (uint8_t)i));
    }
    CHECK(!ring_buffer_push(&buf, 0xFF));
    for (unsigned i = 0; i < RING_BUFFER_SIZE - 1; i++) {
        CHECK(ring_buffer_pop(&buf, &val) && val == (uint8_t)i);
    }
    CHECK(!ring_buffer_pop(&buf, &val));

    CHECK(!ring_buffer_push(NULL, 0));
    CHECK(!ring_buffer_pop(NULL, &val));
    CHECK(!ring_buffer_pop(&buf, NULL));
    return 0;
}
