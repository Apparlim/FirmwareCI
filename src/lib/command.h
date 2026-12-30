#ifndef COMMAND_H
#define COMMAND_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define COMMAND_HEADER_SIZE 3U
#define COMMAND_MAX_PAYLOAD 64U

typedef struct {
    uint8_t id;
    uint16_t length;
    uint8_t payload[COMMAND_MAX_PAYLOAD];
} command_t;

/* Frame: id, length high byte, length low byte, payload.
 * cmd is only written when the whole frame is valid. */
bool command_parse(const uint8_t *raw, size_t len, command_t *cmd);

#endif /* COMMAND_H */
