/*
This file contains code from Ian G. Graham, December 2003.

School of Information Technology
Griffith University, Gold Coast
ian.graham@griffith.edu.au
copyright (c) Ian G Graham, 2003. All rights reserved.
This code can be used for teaching purposes, but no warranty,
explicit or implicit, is provided.
*/

#include <stdio.h>
#include <unistd.h>

#include "cmd/commands.h"
#include "helpers/prompt.h"
#include "helpers/env.h"
#include "helpers/parse.h"
#include "myshell.h"

int main(int argc, char* argv[]) {
    char cwd[MAX_PATH_SIZE];
    char prompt[MAX_PATH_SIZE + 64];

    setup_env(argv[0]);

    char line[MAX_LINE_SIZE];
    char* args[MAX_ARGS];


    while (!feof(stdin)) {
        setup_prompt(cwd, prompt, MAX_PATH_SIZE + 64);
        print_prompt(prompt);

        if (fgets(line, MAX_LINE_SIZE, stdin)) {
            parse_line(line, args);

            handle_output_redirection(args);
            handle_input_redirection(args);

            execute_cmd(args);

            revert_redirections();
        }
    }

    return 0;
}
