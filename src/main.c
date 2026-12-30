#include "config.h"
#include "drivers/uart.h"
#include "lib/command.h"
#include "lib/ring_buffer.h"

/* The unit tests cover this code on a PC. These run it again on the target,
 * where the compiler, the stack and the cleared .bss are different. */

static bool test_ring_buffer(void) {
    static ring_buffer_t buf; /* static, so it needs startup.s to have cleared .bss */
    uint8_t out = 0U;
    bool ok = !ring_buffer_pop(&buf, &out);

    for (uint32_t i = 0U; i < 10U; i++) {
        ok = ring_buffer_push(&buf, (uint8_t)(i + 0x41U)) && ok;
    }
    for (uint32_t i = 0U; i < 10U; i++) {
        ok = ring_buffer_pop(&buf, &out) && ok;
        ok = (out == (uint8_t)(i + 0x41U)) && ok;
    }
    return ok;
}

static bool test_command(void) {
    static const uint8_t good[] = {0x01U, 0x00U, 0x02U, 0x4FU, 0x4BU};
    static const uint8_t too_long[] = {0x02U, 0x00U, 0x80U};
    static command_t cmd;

    bool ok = command_parse(good, sizeof(good), &cmd);
    ok = (cmd.length == 2U) && (cmd.payload[1] == 0x4BU) && ok;
    ok = !command_parse(too_long, sizeof(too_long), &cmd) && ok;
    return ok;
}

static bool report(const char *name, bool ok) {
    uart_puts(name);
    uart_puts(ok ? ": ok\n" : ": FAILED\n");
    return ok;
}

int main(void) {
    uart_init();
    uart_puts("FIRMWARE BOOT OK\n");
    uart_puts("board: " BOARD_NAME "\n");

    bool ok = report("ring buffer", test_ring_buffer());
    ok = report("command parser", test_command()) && ok;

    /* tests/qemu/smoke_test.py waits for one of these two lines */
    uart_puts(ok ? "SELF-TEST PASSED\n" : "SELF-TEST FAILED\n");

    while (true) {
        __asm__ volatile("wfi");
    }
}
