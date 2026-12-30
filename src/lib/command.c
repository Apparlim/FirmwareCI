#include "command.h"

bool command_parse(const uint8_t *raw, size_t len, command_t *cmd) {
    if ((raw == NULL) || (cmd == NULL) || (len < COMMAND_HEADER_SIZE)) {
        return false;
    }
    /* The sender picks this number, so check it against both our buffer and what really arrived. */
    uint32_t length = ((uint32_t)raw[1] * 256U) + (uint32_t)raw[2];
    if ((length > COMMAND_MAX_PAYLOAD) || (len < (COMMAND_HEADER_SIZE + (size_t)length))) {
        return false;
    }
    cmd->id = raw[0];
    cmd->length = (uint16_t)length;
    for (uint32_t i = 0U; i < length; i++) {
        cmd->payload[i] = raw[COMMAND_HEADER_SIZE + i];
    }
    return true;
}
