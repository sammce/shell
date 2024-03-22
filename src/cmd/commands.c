#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>

#include "../helpers/errors.h"
#include "../helpers/env.h"
#include "../ansi/fmt.h"
#include "commands.h"

extern char** environ;

/* Take a char buffer and parse into whitespace 
 * separated arguments 
 */
void parse_line(char line[], char* args[]) {
    char** arg;
    arg = args;

    *arg++ = strtok(line, DELIMITERS);
    while ((*arg++ = strtok(NULL, DELIMITERS)));
}

/* Take an array of arguments and run the
 * corresponding command. 
 */
void execute_cmd(char* args[]) {
    if (args[0]) {
        if (strcmp(args[0], CMD_QUIT) == 0)
            cmd_quit();

        else if (strcmp(args[0], CMD_DIR) == 0)
            cmd_dir(args[1]);

        else if (strcmp(args[0], CMD_CLR) == 0)
            cmd_clr();

        else if (strcmp(args[0], CMD_ENVIRON) == 0)
            cmd_environ();

        else if (strcmp(args[0], CMD_CD) == 0)
            cmd_cd(args[1]);

        else if (strcmp(args[0], CMD_ECHO) == 0)
            cmd_echo(args + 1);

        else if (strcmp(args[0], CMD_HELP) == 0)
            cmd_help();

        else if (strcmp(args[0], CMD_PAUSE) == 0)
            cmd_pause();

        else {
            char** arg;
            arg = args;
            while (*arg) {
                fprintf(stdout,"%s ",*arg++);
                fputs ("\n", stdout);
            }
        }
    }
}

void cmd_cd(char* directory) {
    if (directory == NULL) {
        char cwd[MAX_DIR_LEN];
        getcwd(cwd, MAX_DIR_LEN);

        char formatted[MAX_DIR_LEN];
        format_info(formatted, MAX_DIR_LEN, "%s", cwd);

        printf("Current directory: %s\n", formatted);
        return;
    }

    if (chdir(directory) != 0) {
        bad_dir(directory);
        return;
    }

    setenv("PWD", directory, 1);
}

/* Clear the screen */
void cmd_clr() {
    system("clear");
}

/* List the contents of the given directory, or the 
 * current directory if no directory is given 
 */
void cmd_dir(char* dir) {
    if (dir == NULL) {
        system("ls -al");
        return;
    }

    if (strlen(dir) > MAX_DIR_LEN) {
        bad_length("Passed directory", strlen(dir), MAX_DIR_LEN);
        return;
    }

    char formatted[MAX_DIR_LEN];
    snprintf(formatted, MAX_DIR_LEN, "ls -al %s", dir);

    system(formatted);
}

/* Print the env variables line by line */
void cmd_environ() {
    int i = 0;
    while (environ[i] != NULL) {
        char* name = strtok(environ[i], "=");
        char* value = strtok(NULL, "=");

        char name_buf[MAX_ENVIRON_SIZE];
        char value_buf[MAX_ENVIRON_SIZE];

        format_info(name_buf, MAX_ENVIRON_SIZE, "%s", name);
        format_success(value_buf, MAX_ENVIRON_SIZE, "%s", value);

        printf("%s=%s\n", name_buf, value_buf);
        i += 1;
    }
}

/* Increment the pointer to the arguments and print them while
 * the pointer is not pointing to null */
void cmd_echo(char** arg) {
    while (*arg) {
        printf("%s ",*arg++);
    }

    printf("\n");
}

/* Print the manual file to the screen using the more filter */
void cmd_help() {
    char manual_cmd[MAX_ENVIRON_SIZE + 5];
    snprintf(manual_cmd, MAX_ENVIRON_SIZE + 5, "more %s", getenv(ENV_MANUAL));
    system(manual_cmd);
}

void cmd_pause() {
    printf("Press Enter to continue...");
    while (getchar() != '\n');
}

/* Quit the shell */
void cmd_quit() {
    exit(0);
}
