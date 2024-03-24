/*
* Name: Sam McElligott
* Student ID: 22493902
*
* I hereby declare that this is my own work, unless otherwise stated, in full accordance with DCU academic integrity policy.
*/

#ifndef HELPERS_PROMPT_H
#define HELPERS_PROMPT_H

#define PROMPT "@>"

void setup_prompt(char* cwd_buf, char* prompt_buf, int prompt_buf_size);
void print_prompt(char* prompt_buf);

#endif
