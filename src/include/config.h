#ifndef CONFIG_H
#define CONFIG_H

/* The two boards have the same UART at different addresses. CMake picks one with -DBOARD=. */
#if defined(BOARD_PI3)
#define BOARD_NAME "Raspberry Pi 3"
#define MMIO_BASE 0x3F000000UL
#elif defined(BOARD_PI4)
#define BOARD_NAME "Raspberry Pi 4"
#define MMIO_BASE 0xFE000000UL
#else
#error "set BOARD to pi3 or pi4"
#endif

#define UART0_BASE (MMIO_BASE + 0x00201000UL)

/* PL011 registers */
#define UART0_DR (UART0_BASE + 0x00UL)
#define UART0_FR (UART0_BASE + 0x18UL)
#define UART0_IBRD (UART0_BASE + 0x24UL)
#define UART0_FBRD (UART0_BASE + 0x28UL)
#define UART0_LCRH (UART0_BASE + 0x2CUL)
#define UART0_CR (UART0_BASE + 0x30UL)
#define UART0_ICR (UART0_BASE + 0x44UL)

#define UART0_FR_TXFF (1UL << 5)
#define UART0_CR_UARTEN (1UL << 0)
#define UART0_CR_TXE (1UL << 8)
#define UART0_CR_RXE (1UL << 9)
#define UART0_LCRH_WLEN_8BIT (3UL << 5)
#define UART0_LCRH_FEN (1UL << 4)

#endif /* CONFIG_H */
