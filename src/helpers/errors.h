#ifndef HELPERS_ERRORS_H
#define HELPERS_ERRORS_H

#define MAX_ERROR_MSG 1024

#include <stdlib.h>

void printf_error(const char* msg, ...);
void bad_arg_count(unsigned int got, unsigned int expected);
void bad_length(const char* context, size_t got, size_t expected);
void bad_dir(const char* dir);

#endif
