/*
* Name: Sam McElligott
* Student ID: 22493902
*
* I hereby declare that this is my own work, unless otherwise stated, in full accordance with DCU academic integrity policy.
*/

#include <stdarg.h>
#include <stdio.h>
#include "fmt.h"

/* Macro to avoid overly repetitive variadic args handling */
#define VAR_FMT(formatted, fmt_str, args) \
    va_start(args, fmt_str); \
    vsprintf(formatted, fmt_str, args); \
    va_end(args);

/* The format_* functions below all format a string (like printf)
 * but with additional ansi codes, which makes the text different colours.
 * For instance, format_error makes the text red when printed. */

void format_info(char* buf, unsigned int buf_size, const char* fmt_str, ...) {
    va_list args;
    char formatted[buf_size];

    VAR_FMT(formatted, fmt_str, args);

    snprintf(buf, buf_size, "%s%s%s", ANSI_FG_CYAN, formatted, ANSI_RESET);
}

void format_error(char* buf, unsigned int buf_size, const char* fmt_str, ...) {
    va_list args;
    char formatted[buf_size];

    VAR_FMT(formatted, fmt_str, args);

    snprintf(buf, buf_size, "%s%s%s", ANSI_FG_RED, formatted, ANSI_RESET);
}

void format_warning(char* buf, unsigned int buf_size, const char* fmt_str, ...) {
    va_list args;
    char formatted[buf_size];

    VAR_FMT(formatted, fmt_str, args);

    snprintf(buf, buf_size, "%s%s%s", ANSI_FG_YELLOW, formatted, ANSI_RESET);
}

void format_success(char* buf, unsigned int buf_size, const char* fmt_str, ...) {
    va_list args;
    char formatted[buf_size];

    VAR_FMT(formatted, fmt_str, args);

    snprintf(buf, buf_size, "%s%s%s", ANSI_FG_GREEN, formatted, ANSI_RESET);
}

void format_magenta(char* buf, unsigned int buf_size, const char* fmt_str, ...) {
    va_list args;
    char formatted[buf_size];

    VAR_FMT(formatted, fmt_str, args);

    snprintf(buf, buf_size, "%s%s%s", ANSI_FG_MAGENTA, formatted, ANSI_RESET);
}

void format_bold(char* buf, unsigned int buf_size, const char* fmt_str, ...) {
    va_list args;
    char formatted[buf_size];

    VAR_FMT(formatted, fmt_str, args);

    snprintf(buf, buf_size, "%s%s%s", ANSI_BOLD, formatted, ANSI_RESET);
}

void format_underline(char* buf, unsigned int buf_size, const char* fmt_str, ...) {
    va_list args;
    char formatted[buf_size];

    VAR_FMT(formatted, fmt_str, args);

    snprintf(buf, buf_size, "%s%s%s", ANSI_UNDERLINE, formatted, ANSI_RESET);
}
