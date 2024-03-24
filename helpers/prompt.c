/*
* Name: Sam McElligott
* Student ID: 22493902
*
* I hereby declare that this is my own work, unless otherwise stated, in full accordance with DCU academic integrity policy.
*/

#include <stdio.h>
#include <unistd.h>

#include "prompt.h"
#include "../myshell.h"
#include "../ansi/fmt.h"

/* Given a cwd string, and a prompt output buffer, format the 
 * prompt string (including colours & cwd) and store it in the output
 * buffer.
 */
void setup_prompt(char* cwd_buf, char* prompt_buf, int prompt_buf_size) {
    getcwd(cwd_buf, MAX_PATH_SIZE);

    /* snprintf ensures that no more than prompt_buf_size bytes are copied */
    snprintf(prompt_buf, prompt_buf_size, "%s%s%s %s%s%s ", ANSI_FG_CYAN, cwd_buf, ANSI_RESET, ANSI_FG_MAGENTA, PROMPT, ANSI_RESET);
}

/* Print the given prompt to the screen.
 * print_prompt() reads a bit nicer than having to use printf("%s", ...)
 */
void print_prompt(char* prompt_buf) {
    printf("%s", prompt_buf);
}
