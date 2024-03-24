/*
* Name: Sam McElligott
* Student ID: 22493902
*
* I hereby declare that this is my own work, unless otherwise stated, in full accordance with DCU academic integrity policy.
*/

#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include "parse.h"
#include "errors.h"

/* Take a char buffer and parse into whitespace 
 * separated arguments, stored in the args array.
 * Return the number of arguments parsed.
 */
int parse_line(char line[], char* args[]) {
    char** arg;
    arg = args;

    *arg++ = strtok(line, DELIMITERS);
    int i = 1;
    while ((*arg++ = strtok(NULL, DELIMITERS)))
        i++;

    return i;
}

/* Parse the given command for redirection symbols, setup
 * the necessary file redirections when/if symbols are encountered.
 */
void handle_output_redirection(char* args[]) {
    int i = 0;
    while (args[i] != NULL) {
        int should_redirect = 0;
        char* mode = "";

        if (strcmp(args[i], ">") == 0) {
            should_redirect = 1;
            mode = "w"; // overwrite mode
        } else if (strcmp(args[i], ">>") == 0) {
            should_redirect = 1;
            mode = "a"; // append mode
        }

        if (should_redirect) {
            /* Open the file after the redirection symbol and make 
             * the stdout file descriptor point to it. This has the effect
             * of making the printf function write to the output file, which is 
             * what we want */
            FILE* out = freopen(args[i + 1], mode, stdout);

            /* Check if the file could be opened, and report error if not */
            if (out == NULL) {
                printf_error("Couldn't open file '%s' for writing", args[i + 1]);
                exit(1);
            }

            /* Set the redirection symbol and the file to NULL so they are not 
             * parsed again by other parts of the program */
            args[i] = NULL;
            args[i + 1] = NULL;

            break;
        }

        i++;
    }
}

/* Same as the above function, but instead redirects stdin 
 * to the file immediately before the < symbol (if one exists).
 */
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

/* Flush stdout (so no buffered content is printed unexpectedly)
 * and make stdout point to /dev/tty. This is the file on unix systems
 * which represents terminal output. */
void restore_stdout() {
    fflush(stdout);
    freopen("/dev/tty", "w", stdout);
}

/* Same as the above function, but for stdin. Opening /dev/tty in read
 * mode ('r') reads input from the keyboard. */
void restore_stdin() {
    fflush(stdin);
    freopen("/dev/tty", "r", stdin);
}

/* Check if the program was invoked in batch mode, and handle
 * the necessary redirections if so.
 */
int setup_batch(char* args[]) {
    /* If the first argument is NULL, it means the shell was invoked 
     * like './myshell', with no arguments. If this is the case, don't
     * run in batch mode */
    if (args[1] == NULL) {
        return 0;
    }

    /* Check if the batch file exists, and report error if not */
    if (access(args[1], F_OK) != 0) {
        printf_error("Error: Batch file '%s' does not exist\n", args[1]);
        exit(1);
    }

    /* Redirect stdin to the batch file */
    handle_batch_redirect(args[1]);

    return 1;
}

/* Redirect stdin to the given file, reporting an error
 * if the given file can't be read */
void handle_batch_redirect(char* input_file) {
    FILE* in = freopen(input_file, "r", stdin);

    if (in == NULL) {
        printf_error("Couldn't open file '%s' for reading", input_file);
        exit(1);
    }
}

/* Parse the given command to see if it ends with an ampersand, 
 * and if so, return 1 (true). Return 0 (false) otherwise. 
 */
int is_background_process(char* args[], int arg_count) {
    /* Only the last argument needs to be checked */
    if (strcmp(args[arg_count - 1], "&") == 0) {
        args[arg_count - 1] = NULL;
        return 1;
    }

    return 0;
}


