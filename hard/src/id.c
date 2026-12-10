#include <stdbool.h>
#include <string.h>

#include "id.h"

static const ID DB[] = {
    { .tag = 0, .length = 32, .data = "KTMTY{fakeflagfakeflagfakeflag}" },
    { .tag = 1, .length = 32, .data = "CdlZVZguYP791lnjjWfkqrx5x7mfZUZ" },
    { .tag = 2, .length = 32, .data = "PsJU19ifrIpmmk9sdiniKek34Zlw4xM" },
    { .tag = 3, .length = 32, .data = "uIOLWbSrei79eFudJQqCQdtMZCImV8n" },
    { .tag = 4, .length = 32, .data = "2zIrSjsi8lbWXMY9jV2rq0ow7K8fsXQ" },
    { .tag = 5, .length = 32, .data = "lYtWGxzWZWEve1Ht0doBrOsUu9Cykhn" },
    { .tag = 6, .length = 32, .data = "VUbT9fJmMimwuENLp4dy0h4HcgNPQ42" },
    { .tag = 7, .length = 32, .data = "hMGo5NORkyWJH5PBUtM5zqESoqH6Wbf" },
};
#define DB_SIZE (sizeof(DB) / sizeof(DB[0]))

bool is_id_valid(const ID *id) {
    for (int i = 0; i < DB_SIZE; i++) {
        if (DB[i].tag == id->tag && DB[i].length == id->length) {
            if (strncmp(DB[i].data, id->data, DB[i].length) == 0) return true;
        }
    }

    return false;
}
