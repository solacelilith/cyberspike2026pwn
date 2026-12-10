// UART PL011 handling based on https://krinkinmu.github.io/2020/11/29/PL011.html
// (with many fixes, modifications, and additional features)

#ifndef PL011_H
#define PL011_H

#include <stddef.h>
#include <stdint.h>

// Register offsets
#define DR_OFFSET       0x000 // Data Register
#define FR_OFFSET       0x018 // Flag Register
#define IBRD_OFFSET     0x024 // Integer Baud Rate Divisor
#define FBRD_OFFSET     0x028 // Fractional Baud Rate Divisor
#define LCR_OFFSET      0x02c // Line Control Register (UARTLCR_H)
#define CR_OFFSET       0x030 // Control Register
#define IMSC_OFFSET     0x038 // Interrupt Mask Set/Clear Register
#define ICR_OFFSET      0x044 // Interrupt Clear Register
#define DMACR_OFFSET    0x048 // DMA Control Register

// Flag Register bits
#define FR_BUSY     (1 << 3) // UART Busy Flag
#define FR_RXFE     (1 << 4) // Receive FIFO Empty
#define FR_TXFF     (1 << 5) // Transmit FIFO Full
#define FR_RXFF     (1 << 6) // Receive FIFO Full
#define FR_TXFE     (1 << 7) // Transmit FIFO Empty

// Control Register bits
#define CR_UARTEN   (1 << 0) // UART Enable
#define CR_TXEN     (1 << 8) // Transmit Enable
#define CR_RXEN     (1 << 9) // Receive Enable

// Line Control Register bits
#define LCR_PEN     (1 << 1) // Parity Enable
#define LCR_EPS     (1 << 2) // Even Parity Select
#define LCR_STP2    (1 << 3) // Two Stop Bits Select
#define LCR_FEN     (1 << 4) // Enable FIFOs

typedef struct PL011 {
    uint64_t base_address;
    uint64_t base_clock;
    uint32_t baudrate;
    uint32_t data_bits;
    uint32_t stop_bits;
} pl011;

volatile uint32_t *reg(const pl011 *dev, uint32_t offset);
static void calculate_divisors(const pl011 *dev, uint32_t *integer, uint32_t *fractional);
static void wait_tx_complete(const pl011 *dev);
int pl011_setup(pl011 *dev, uint64_t base_address, uint64_t base_clock);
int pl011_reset(const pl011 *dev);
void pl011_write_byte(const pl011 *dev, const char c);
void pl011_write_n(const pl011 *dev, const char *s, size_t n);
void pl011_write_string(const pl011 *dev, const char *s);
char pl011_read_byte(const pl011 *dev);
size_t pl011_read_n(const pl011 *dev, char *buf, size_t n);
size_t pl011_readline(const pl011 *dev, char *buf, size_t max_len);

#endif // PL011_H
