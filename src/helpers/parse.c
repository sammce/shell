#include <string.h>
#include <stdio.h>
#include "parse.h"

/* Take a char buffer and parse into whitespace 
 * separated arguments 
 */
void parse_line(char line[], char* args[]) {
    char** arg;
    arg = args;

    *arg++ = strtok(line, DELIMITERS);
    while ((*arg++ = strtok(NULL, DELIMITERS)));
}

void handle_output_redirection(char* args[]) {
    int i = 0;
    while (args[i] != NULL) {
        int should_redirect = 0;
        char* mode = "";

        if (strcmp(args[i], ">") == 0) {
            should_redirect = 1;
            mode = "w";
        } else if (strcmp(args[i], ">>") == 0) {
            should_redirect = 1;
            mode = "a";
        }

        if (should_redirect) {
            FILE* out = freopen(args[i + 1], mode, stdout);

            if (out == NULL) {
                perror("freopen");
            }

            args[i] = NULL;
            args[i + 1] = NULL;

            break;
        }

        i++;
    }
}

void handle_input_redirection(char* args[]) {
    int i = 0;
    while (args[i] != NULL) {
        int should_redirect = 0;

        if (strcmp(args[i], "<") == 0) {
            should_redirect = 1;
        }

        if (should_redirect) {
            FILE* in = freopen(args[i + 1], "r", stdin);

            if (in == NULL) {
                perror("freopen");
            }

            args[i] = NULL;
            args[i + 1] = NULL;

            break;
        }

        i++;
    }
}

void revert_redirections() {
    fflush(stdout);
    fflush(stdin);

    freopen("/dev/tty", "r", stdin);
    freopen("/dev/tty", "w", stdout);
}
