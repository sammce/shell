#include <stdio.h>
#include <unistd.h>

#include "prompt.h"
#include "../myshell.h"
#include "../ansi/fmt.h"

void setup_prompt(char* cwd_buf, char* prompt_buf, int prompt_buf_size) {
    getcwd(cwd_buf, MAX_PATH_SIZE);
    snprintf(prompt_buf, prompt_buf_size, "%s%s%s %s%s%s ", ANSI_FG_CYAN, cwd_buf, ANSI_RESET, ANSI_FG_MAGENTA, PROMPT, ANSI_RESET);
}

void print_prompt(char* prompt_buf) {
    printf("%s", prompt_buf);
}
