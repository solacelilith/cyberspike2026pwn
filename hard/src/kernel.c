#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "command.h"
#include "id.h"
#include "libfdt.h"
#include "pl011.h"

// Default parameters for QEMU Arm virt with bare-metal boot
#define DTB_BASE_ADDRESS 0x40000000
#define PL011_CLOCK_HZ 24000000
#define BACKUP_UART_ADDRESS 0x09000000

void backup_print(const char *s) {
    volatile uint8_t *uart = (uint8_t *)BACKUP_UART_ADDRESS;
    while(*s != '\0') {
        *uart = *s;
        s++;
    }
}

uint64_t find_uart(void *dtb_ptr) {
    if (fdt_check_header(dtb_ptr) != 0) {
        backup_print("ERROR: invalid DTB.\n");
        return 0;
    }

    int offset = fdt_node_offset_by_compatible(dtb_ptr, -1, "arm,pl011");
    if (offset < 0) {
        backup_print("ERROR: a node compatible with PL011 UART could not be found.\n");
        return 0;
    }

    int len = 0;
    const uint32_t *reg = fdt_getprop(dtb_ptr, offset, "reg", &len);
    if (!reg || len < 8) {
        backup_print("ERROR: the PL011 UART compatible node's reg property is missing or too short.\n");
        return 0;
    }

    return ((uint64_t)fdt32_to_cpu(reg[0]) << 32) | fdt32_to_cpu(reg[1]);
}

void run_uart_shell(const pl011 *uart) {
    pl011_write_string(uart, "\nWelcome to the SBR v1.2 UART console.\n");
    pl011_write_string(uart, "Type 'help' for a list of commands.\n\n");

    char command_buffer[512];
    for (;;) {
        pl011_write_string(uart, "> ");
        pl011_readline(uart, command_buffer, sizeof(command_buffer));

        if (command_buffer[0] == '\0') {
            continue;
        }

        if (strncmp(command_buffer, "help", (sizeof("help") - 1)) == 0) {
            help(uart);
        } else if (strncmp(command_buffer, "exit", (sizeof("exit") - 1)) == 0) {
            pl011_write_string(uart, "Goodbye.\n");
            break;
        } else if (strncmp(command_buffer, "check_id", (sizeof("check_id") - 1)) == 0) {
            check_id(uart, command_buffer);
        } else {
            pl011_write_string(uart, "ERROR: Invalid command.\n");
        }
    }
}

void kmain() {
    uint64_t uart_base = find_uart((void *)DTB_BASE_ADDRESS);
    if (uart_base == 0) {
        backup_print("FATAL: could not find a PL011 UART device\n");
        return;
    }

    pl011 uart;
    if (pl011_setup(&uart, uart_base, PL011_CLOCK_HZ) != 0) {
        backup_print("FATAL: could not set up the PL011 UART device\n");
        return;
    }

    pl011_write_string(&uart, "[ SBR - SECURE BADGE READER v1.2 ]\n");
    pl011_write_string(&uart, "-----------------------------------------------------------------------------------------\n");
    pl011_write_string(&uart, "THIS SYSTEM IS OWNED AND OPERATED BY THE GOVERNMENT.\n");
    pl011_write_string(&uart, "UART IS MEANT ONLY FOR DEBUGGING PURPOSES AND SHOULD ONLY BE USED BY TRAINED TECHNICIANS.\n");
    pl011_write_string(&uart, "USING IT WITHOUT PERMISSION WILL RESULT IN ARREST.\n");
    pl011_write_string(&uart, "-----------------------------------------------------------------------------------------\n");

    run_uart_shell(&uart);
}
