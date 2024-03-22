#include <stdarg.h>
#include <stdio.h>
#include "fmt.h"

void format_info(char* buf, unsigned int buf_size, const char* fmt_str, ...) {
    va_list args;
    char* formatted;

    VAR_FMT(formatted, fmt_str, args);

    snprintf(buf, buf_size, "%s%s%s", ANSI_FG_CYAN, formatted, ANSI_RESET);
}

void format_error(char* buf, unsigned int buf_size, const char* fmt_str, ...) {
    va_list args;
    char* formatted;

    VAR_FMT(formatted, fmt_str, args);

    snprintf(buf, buf_size, "%s%s%s", ANSI_FG_RED, formatted, ANSI_RESET);
}

void format_warning(char* buf, unsigned int buf_size, const char* fmt_str, ...) {
    va_list args;
    char* formatted;

    VAR_FMT(formatted, fmt_str, args);

    snprintf(buf, buf_size, "%s%s%s", ANSI_FG_YELLOW, formatted, ANSI_RESET);
}

void format_success(char* buf, unsigned int buf_size, const char* fmt_str, ...) {
    va_list args;
    char* formatted;

    VAR_FMT(formatted, fmt_str, args);

    snprintf(buf, buf_size, "%s%s%s", ANSI_FG_GREEN, formatted, ANSI_RESET);
}

void format_magenta(char* buf, unsigned int buf_size, const char* fmt_str, ...) {
    va_list args;
    char* formatted;

    VAR_FMT(formatted, fmt_str, args);

    snprintf(buf, buf_size, "%s%s%s", ANSI_FG_MAGENTA, formatted, ANSI_RESET);
}

void format_bold(char* buf, unsigned int buf_size, const char* fmt_str, ...) {
    va_list args;
    char* formatted;

    VAR_FMT(formatted, fmt_str, args);

    snprintf(buf, buf_size, "%s%s%s", ANSI_BOLD, formatted, ANSI_RESET);
}

void format_underline(char* buf, unsigned int buf_size, const char* fmt_str, ...) {
    va_list args;
    char* formatted;

    VAR_FMT(formatted, fmt_str, args);

    snprintf(buf, buf_size, "%s%s%s", ANSI_UNDERLINE, formatted, ANSI_RESET);
}
