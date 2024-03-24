/*
* Name: Sam McElligott
* Student ID: 22493902
*
* I hereby declare that this is my own work, unless otherwise stated, in full accordance with DCU academic integrity policy.
*/

#ifndef HELPERS_ERRORS_H
#define HELPERS_ERRORS_H

#define MAX_ERROR_MSG 1024

#include <stdlib.h>

void printf_error(const char* msg, ...);
void bad_arg_count(unsigned int got, unsigned int expected);
void bad_length(const char* context, size_t got, size_t expected);
void bad_dir(const char* dir);

#endif
