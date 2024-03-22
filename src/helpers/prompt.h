#ifndef HELPERS_PROMPT_H
#define HELPERS_PROMPT_H

#define PROMPT "@>"

void setup_prompt(char* cwd_buf, char* prompt_buf, int prompt_buf_size);
void print_prompt(char* prompt_buf);

#endif
