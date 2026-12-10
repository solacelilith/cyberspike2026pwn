#ifndef COMMAND_H
#define COMMAND_H

#include "pl011.h"

void help(const pl011 *uart);
void check_id(const pl011 *uart, char *command_buffer);

#endif // COMMAND_H
