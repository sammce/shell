#ifndef HELPERS_PARSE_H
#define HELPERS_PARSE_H

#define DELIMITERS " \t\n"

void parse_line(char* line, char* args[]);
void handle_output_redirection(char* args[]);
void handle_input_redirection(char* args[]);
void revert_redirections();

#endif
