/*
* Name: Sam McElligott
* Student ID: 22493902
*
* I hereby declare that this is my own work, unless otherwise stated, in full accordance with DCU academic integrity policy.
*/

#ifndef HELPERS_PARSE_H
#define HELPERS_PARSE_H

#define DELIMITERS " \t\n"

int parse_line(char* line, char* args[]);
void handle_output_redirection(char* args[]);
void handle_input_redirection(char* args[]);

void restore_stdout();
void restore_stdin();

int setup_batch(char* args[]);
void handle_batch_redirect(char* input_file);

int is_background_process(char* args[], int arg_count);

#endif
