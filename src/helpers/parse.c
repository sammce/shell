#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include "parse.h"
#include "errors.h"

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
                printf_error("Couldn't open file '%s' for writing", args[i + 1]);
                exit(1);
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
                printf_error("Couldn't open file '%s' for reading", args[i + 1]);
                exit(1);
            }

            args[i] = NULL;
            args[i + 1] = NULL;

            break;
        }

        i++;
    }
}

void restore_stdout() {
    fflush(stdout);
    freopen("/dev/tty", "w", stdout);
}

void restore_stdin() {
    fflush(stdin);
    freopen("/dev/tty", "r", stdin);
}

int setup_batch(char* args[]) {
    if (args[1] == NULL || access(args[1], R_OK) != 0) {
        return 0;
    }

    handle_batch_redirect(args[1]);

    return 1;
}

void handle_batch_redirect(char* input_file) {
    FILE* in = freopen(input_file, "r", stdin);

    if (in == NULL) {
        printf_error("Couldn't open file '%s' for reading", input_file);
        exit(1);
    }
}

int is_background_process(char* args[]) {
    int i = 0;
    while (args[i] != NULL) {
        if (strcmp(args[i], "&") == 0) {
            args[i] = NULL;
            return 1;
        }

        i++;
    }

    return 0;
}
