#include <stdio.h>
#include <stdarg.h>
#include "errors.h"
#include "../ansi/fmt.h"

void _printf_error(const char* msg) {
    char error[MAX_ERROR_MSG];
    format_error(error, MAX_ERROR_MSG, msg);
    printf("%s", error);
}

void printf_error(const char* msg, ...) {
    va_list args;
    char error[MAX_ERROR_MSG];

    va_start(args, msg);
    vsnprintf(error, MAX_ERROR_MSG, msg, args);
    va_end(args);

    _printf_error(error);
}

/* Show an error message for incorrect amount of args */
void bad_arg_count(unsigned int got, unsigned int expected) {
    printf(ANSI_FG_RED);
    printf("Error: Insufficient arguments given\n");
    printf("Got %d, expected %d\n", got, expected);
    printf(ANSI_RESET);
}

/* Print error message with context for value which is too large */
void bad_length(const char* context, size_t got, size_t max) {
    printf(ANSI_FG_RED);
    printf("Error: %s given is too long\n", context);
    printf("Got %zu bytes, max is %zu\n", got, max);
    printf(ANSI_RESET);
}

/* Print error message for a directory which does not exist */
void bad_dir(const char* dir) {
    printf(ANSI_FG_RED);
    printf("Error: Directory '%s' does not exist\n", dir);
    printf(ANSI_RESET);
}
