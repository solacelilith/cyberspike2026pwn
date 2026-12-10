// UART PL011 handling based on https://krinkinmu.github.io/2020/11/29/PL011.html
// (with many fixes, modifications, and additional features)

#include <stddef.h>
#include <stdint.h>

#include "pl011.h"

volatile uint32_t *reg(const pl011 *dev, uint32_t offset) {
    const uint64_t addr = dev->base_address + offset;

    return (volatile uint32_t *)(uintptr_t)addr;
}

static void calculate_divisors(const pl011 *dev, uint32_t *integer, uint32_t *fractional) {
    const uint32_t div = 4 * dev->base_clock / dev->baudrate;

    *fractional = div & 0x3f;
    *integer = (div >> 6) & 0xffff;
}

static void wait_tx_complete(const pl011 *dev) {
    while ((*reg(dev, FR_OFFSET) & FR_BUSY) != 0) {}
}

int pl011_setup(pl011 *dev, uint64_t base_address, uint64_t base_clock) {
    dev->base_address = base_address;
    dev->base_clock = base_clock;

    dev->baudrate = 115200;
    dev->data_bits = 8;
    dev->stop_bits = 1;

    return pl011_reset(dev);
}

int pl011_reset(const pl011 *dev) {
    uint32_t cr = *reg(dev, CR_OFFSET);
    uint32_t lcr = *reg(dev, LCR_OFFSET);
    uint32_t ibrd, fbrd;

    // Disable UART
    *reg(dev, CR_OFFSET) = (cr & ~CR_UARTEN);

    wait_tx_complete(dev);

    // Flush and disable FIFOs
    *reg(dev, LCR_OFFSET) = (lcr & ~LCR_FEN);

    // Set frequency divisors (UARTIBRD and UARTFBRD) to configure the speed
    calculate_divisors(dev, &ibrd, &fbrd);
    *reg(dev, IBRD_OFFSET) = ibrd;
    *reg(dev, FBRD_OFFSET) = fbrd;

    // Configure data frame format
    lcr = 0x0;
    lcr |= ((dev->data_bits - 1) & 0x3) << 5;
    if (dev->stop_bits == 2) lcr |= LCR_STP2;
    *reg(dev, LCR_OFFSET) = lcr;

    // Re-enable FIFOs
    *reg(dev, LCR_OFFSET) = (lcr | LCR_FEN);

    // Mask all interrupts
    *reg(dev, IMSC_OFFSET) = 0x7ff;

    // Disable DMA
    *reg(dev, DMACR_OFFSET) = 0x0;

    // Re-enable UART with TX and RX
    *reg(dev, CR_OFFSET) = CR_TXEN | CR_RXEN | CR_UARTEN;

    return 0;
}

void pl011_write_byte(const pl011 *dev, const char c) {
    // Wait while the TX FIFO is full
    while ((*reg(dev, FR_OFFSET) & FR_TXFF) != 0) {}

    *reg(dev, DR_OFFSET) = c;
}

void pl011_write_n(const pl011 *dev, const char *s, size_t n) {
    wait_tx_complete(dev);

    for (int i = 0; i < n; i++) {
        pl011_write_byte(dev, *s);
        s++;
    }

    wait_tx_complete(dev);
}

void pl011_write_string(const pl011 *dev, const char *s) {
    wait_tx_complete(dev);

    while(*s != '\0') {
        pl011_write_byte(dev, *s);
        s++;
    }

    wait_tx_complete(dev);
}

char pl011_read_byte(const pl011 *dev) {
    // Wait while the RX FIFO is Empty
    while ((*reg(dev, FR_OFFSET) & FR_RXFE) != 0) {}

    return (char)(*reg(dev, DR_OFFSET) & 0xFF);
}

size_t pl011_read_n(const pl011 *dev, char *buf, size_t n) {
    if (n == 0) return 0;

    size_t i = 0;
    while (i < n - 1) {
        buf[i] = pl011_read_byte(dev);
        i++;
    }

    buf[i] = '\0';
    return i;
}

size_t pl011_readline(const pl011 *dev, char *buf, size_t max_len) {
    if (max_len == 0) return 0;

    size_t i = 0;
    while (i < max_len - 1) {
        char c = pl011_read_byte(dev);

        if (c == '\n') {
            break;
        }

        buf[i] = c;
        i++;
    }

    buf[i] = '\0';
    return i;
}
