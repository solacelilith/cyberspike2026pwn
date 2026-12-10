#include <stddef.h>
#include <string.h>

#include "hex.h"
#include "id.h"
#include "pl011.h"

void help(const pl011 *uart) {
    pl011_write_string(uart, "Available commands:\n");
    pl011_write_string(uart, "  help - display this help message\n");
    pl011_write_string(uart, "  check_id <ID's TLV data as hex> - validate ID\n");
    pl011_write_string(uart, "  exit - close the UART connection\n");
}

void check_id(const pl011 *uart, char *command_buffer) {
    size_t len = strlen(command_buffer);
    if (len < 10) {
        pl011_write_string(uart, "Usage: check_id <ID's TLV data as hex>\n");
        return;
    };

    char *tlv_hex = command_buffer + 9;
    len = strlen(tlv_hex);

    if (len % 2 != 0) {
        pl011_write_string(uart, "ERROR: the hex string must not be an odd number of characters in length.\n");
        return;
    }

    // 2 bytes (4 nibbles) for the tag and 2 bytes (4 nibbles) for the length at a minimum
    if (len < (sizeof(uint16_t)*2*2)) {
        pl011_write_string(uart, "ERROR: the given TLV element is too short.\n");
        return;
    }

    uint8_t tl[sizeof(uint16_t)*2];
    len = hex_to_bytes(tlv_hex, tl, sizeof(tl));
    if (len < 0) {
        pl011_write_string(uart, "ERROR: non-hex characters detected.\n");
        return;
    }

    int16_t tag = (tl[0] << 8) | tl[1];
    int16_t length = (tl[2] << 8) | tl[3];

    if (length > MAX_ID_DATA_LEN) {
        pl011_write_string(uart, "ERROR: length value is too large.\n");
        return;
    }

    char data[MAX_ID_DATA_LEN];
    char *data_hex = tlv_hex + 8;

    len = hex_to_bytes(data_hex, data, length);
    if (len < 0) {
        pl011_write_string(uart, "ERROR: non-hex characters detected.\n");
        return;
    }

    ID id;
    id.tag = tag;
    id.length = length;
    memcpy(id.data, data, id.length);

    if (!is_id_valid(&id)) {
        pl011_write_string(uart, "INVALID: the ID is not valid.\n");
        return;
    }
    pl011_write_string(uart, "VALID: the ID is valid.\n");
}
