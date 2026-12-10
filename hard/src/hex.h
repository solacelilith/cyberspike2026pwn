#ifndef HEX_H
#define HEX_H

#include <stddef.h>
#include <stdint.h>

static int hex_val(char c);
int hex_to_bytes(const char *hex_str, uint8_t *out_buf, size_t n_bytes);

#endif // HEX_H
