/*
* Name: Sam McElligott
* Student ID: 22493902
*
* I hereby declare that this is my own work, unless otherwise stated, in full accordance with DCU academic integrity policy.
*/

#ifndef ANSI_FMT_H
#define ANSI_FMT_H

#define ANSI_RESET "\x1b[0m"
#define ANSI_BOLD "\x1b[1m"
#define ANSI_UNDERLINE "\x1b[4m"
#define ANSI_BLINK "\x1b[5m"

#define ANSI_FG_BLACK "\x1b[30m"
#define ANSI_FG_RED "\x1b[31m"
#define ANSI_FG_GREEN "\x1b[32m"
#define ANSI_FG_YELLOW "\x1b[33m"
#define ANSI_FG_BLUE "\x1b[34m"
#define ANSI_FG_MAGENTA "\x1b[35m"
#define ANSI_FG_CYAN "\x1b[36m"
#define ANSI_FG_WHITE "\x1b[37m"

void format_info(char* buf, unsigned int buf_size, const char* fmt_str, ...);
void format_error(char* buf, unsigned int buf_size, const char* fmt_str, ...);
void format_warning(char* buf, unsigned int buf_size, const char* fmt_str, ...);
void format_success(char* buf, unsigned int buf_size, const char* fmt_str, ...);
void format_magenta(char* buf, unsigned int buf_size, const char* fmt_str, ...);
void format_bold(char* buf, unsigned int buf_size, const char* fmt_str, ...);
void format_underline(char* buf, unsigned int buf_size, const char* fmt_str, ...);

#endif
