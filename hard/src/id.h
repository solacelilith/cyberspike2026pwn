
#ifndef ID_H
#define ID_H

#include <stdbool.h>
#include <stdint.h>

#define MAX_ID_DATA_LEN 64
typedef struct id {
    uint16_t tag;
    uint16_t length;
    char data[MAX_ID_DATA_LEN];
} ID;

bool is_id_valid(const ID *id);

#endif // ID_H
