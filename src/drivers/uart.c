#include "uart.h"
#include "config.h"
#include <stddef.h>
#include <stdint.h>

static inline void mmio_write(uintptr_t reg, uint32_t val) {
    *(volatile uint32_t *)reg = val;
}

static inline uint32_t mmio_read(uintptr_t reg) {
    return *(volatile uint32_t *)reg;
}

void uart_init(void) {
    mmio_write(UART0_CR, 0U);
    mmio_write(UART0_ICR, 0x7FFU);
    /* 115200 baud from a 48 MHz clock: 48000000 / (16 * 115200) = 26 + 3/64 */
    mmio_write(UART0_IBRD, 26U);
    mmio_write(UART0_FBRD, 3U);
    mmio_write(UART0_LCRH, (uint32_t)(UART0_LCRH_WLEN_8BIT | UART0_LCRH_FEN));
    mmio_write(UART0_CR, (uint32_t)(UART0_CR_UARTEN | UART0_CR_TXE | UART0_CR_RXE));
}

void uart_putc(char c) {
    while ((mmio_read(UART0_FR) & UART0_FR_TXFF) != 0U) {
        /* wait for room in the transmit queue */
    }
    mmio_write(UART0_DR, (uint32_t)(uint8_t)c);
}

void uart_puts(const char *str) {
    if (str == NULL) {
        return;
    }
    for (size_t i = 0U; str[i] != '\0'; i++) {
        if (str[i] == '\n') {
            uart_putc('\r');
        }
        uart_putc(str[i]);
    }
}
