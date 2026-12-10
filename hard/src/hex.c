#include <stddef.h>
#include <stdint.h>

static int hex_val(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

int hex_to_bytes(const char *hex_str, uint8_t *out_buf, size_t n_bytes) {
    int byte_idx = 0;

    for (int i = 0; i < (n_bytes*2); i += 2) {
        if (hex_str[i] == '\0' && hex_str[i+1] == '\0') break;

        int high = hex_val(hex_str[i]);
        int low  = hex_val(hex_str[i+1]);

        if (high < 0 || low < 0) {
            // Invalid character
            return -1;
        }

        out_buf[byte_idx++] = (uint8_t)((high << 4) | low);
    }

    return byte_idx;
}
