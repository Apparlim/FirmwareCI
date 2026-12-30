#include "check.h"
#include "lib/command.h"
#include <string.h>

int main(void) {
    const uint8_t frame[] = {0x01, 0x00, 0x04, 'T', 'E', 'S', 'T'};
    command_t cmd = {0};

    CHECK(command_parse(frame, sizeof(frame), &cmd));
    CHECK(cmd.id == 0x01 && cmd.length == 4 && memcmp(cmd.payload, "TEST", 4) == 0);

    /* cut off anywhere, a frame is refused and the last good command is left alone */
    for (size_t len = 0; len < sizeof(frame); len++) {
        CHECK(!command_parse(frame, len, &cmd));
    }
    CHECK(cmd.id == 0x01 && cmd.length == 4);

    /* the biggest payload fits, one more does not, and neither does a length in the high byte */
    uint8_t big[COMMAND_HEADER_SIZE + 300] = {0x02, 0x00, COMMAND_MAX_PAYLOAD};
    CHECK(command_parse(big, sizeof(big), &cmd) && cmd.length == COMMAND_MAX_PAYLOAD);
    big[2] = COMMAND_MAX_PAYLOAD + 1;
    CHECK(!command_parse(big, sizeof(big), &cmd));
    big[1] = 0x01;
    big[2] = 0x00;
    CHECK(!command_parse(big, sizeof(big), &cmd));

    const uint8_t empty[] = {0x03, 0x00, 0x00};
    CHECK(command_parse(empty, sizeof(empty), &cmd) && cmd.length == 0);

    CHECK(!command_parse(NULL, sizeof(frame), &cmd));
    CHECK(!command_parse(frame, sizeof(frame), NULL));
    return 0;
}
