/*
* Name: Sam McElligott
* Student ID: 22493902
*
* I hereby declare that this is my own work, unless otherwise stated, in full accordance with DCU academic integrity policy.
*/

/*
* This file contains code derived from that of Ian G. Graham, December 2003.
* 
* School of Information Technology
* Griffith University, Gold Coast
* ian.graham@griffith.edu.au
* copyright (c) Ian G Graham, 2003. All rights reserved.
* This code can be used for teaching purposes, but no warranty,
* explicit or implicit, is provided.
*/

#include <stdio.h>
#include <unistd.h>

#include "cmd/commands.h"
#include "helpers/prompt.h"
#include "helpers/env.h"
#include "helpers/parse.h"
#include "myshell.h"

int main(int argc, char* argv[]) {
    /* Setup buffers for the cwd and prompt strings */
    char cwd[MAX_PATH_SIZE];
    char prompt[MAX_PATH_SIZE + 64];

    /* Setup env, e.g. shell=..., manual=...*/
    setup_env(argv[0]);

    /* Setup buffers for reading the input */
    char line[MAX_LINE_SIZE];
    char* args[MAX_LINE_SIZE];

    /* Check if the invocation is in batch mode */
    int is_batch_mode = setup_batch(argv);

    while (!feof(stdin)) {
        /* Don't print the prompt in batch mode */
        if (!is_batch_mode) {
            setup_prompt(cwd, prompt, MAX_PATH_SIZE + 64);
            print_prompt(prompt);
        }

        /* Read until a newline character */
        if (fgets(line, MAX_LINE_SIZE, stdin)) {
            /* Parse the line into an array of arguments */
            int arg_count = parse_line(line, args);

            /* Check the arguments and setup redirection if necessary */
            handle_output_redirection(args);
            handle_input_redirection(args);

            execute_cmd(args, arg_count);

            /* Reset redirections so the shell can be used as normal... */
            restore_stdout();

            /* ...unless still in batch mode */
            if (!is_batch_mode) {
                restore_stdin();
            }
        }
    }

    return 0;
}
