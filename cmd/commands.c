/*
* Name: Sam McElligott
* Student ID: 22493902
*
* I hereby declare that this is my own work, unless otherwise stated, in full accordance with DCU academic integrity policy.
*/

#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <stdio.h>
#include <unistd.h>

#include "../helpers/errors.h"
#include "../helpers/parse.h"
#include "../helpers/env.h"
#include "../ansi/fmt.h"
#include "commands.h"

extern char** environ;

/* Take an array of arguments and run the
 * corresponding command. 
 */
void execute_cmd(char* args[], int arg_count) {
    if (args[0] == NULL) return;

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

    else
        cmd_external(args, arg_count);
}

/* Change the current directory to the given directory, or
 * print the current directory if no directory is given 
 */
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
    pid_t pid = fork();

    switch (pid) {
    case -1:
        printf_error("Error: While forking process\n");
        break;
    case 0:
        execlp("clear", "clear", NULL);
        printf_error("Error: Failed to clear the screen\n");
        exit(1);
    default:
        wait(&pid);
    }
}

/* List the contents of the given directory, or the 
 * current directory if no directory is given 
 */
void cmd_dir(char* dir) {
    char* args[] = { "ls", "-al", dir, NULL };

    if (dir == NULL) {
        args[2] = NULL;
    } else if (strlen(dir) > MAX_DIR_LEN) {
        bad_length("Passed directory", strlen(dir), MAX_DIR_LEN);
        return;
    } else if (access(dir, F_OK) != 0) {
        bad_dir(dir);
        return;
    }

    exec_dir_cmd(args);
}

/* Show the contents of the current directory, 
 * or the given directory (relative to the current directory)
 */
void exec_dir_cmd(char* args[]) {
    pid_t pid = fork();

    switch (pid) {
    case -1:
        printf_error("Error: While forking process\n");
        break;
    case 0:
        execvp("ls", args);
        printf_error("Error: Failed to list the directory contents\n");
        exit(1);
    default:
        wait(&pid);
    }
}

/* Print the env variables line by line */
void cmd_environ() {
    int i = 0;
    while (environ[i] != NULL) {
        char env_copy[MAX_ENVIRON_SIZE];
        /* Copy environment variable so as not to overwrite the 'environ' variable */
        strncpy(env_copy, environ[i], MAX_ENVIRON_SIZE);

        /* Split the environment variable on = to get its name & value */
        char* name = strtok(env_copy, "=");
        char* value = strtok(NULL, "=");

        char name_buf[MAX_ENVIRON_SIZE];
        char value_buf[MAX_ENVIRON_SIZE];

        /* Change the colours of the name and value */
        format_info(name_buf, MAX_ENVIRON_SIZE, "%s", name);
        format_success(value_buf, MAX_ENVIRON_SIZE, "%s", value);

        printf("%s=%s\n", name_buf, value_buf);
        i += 1;
    }
}

/* Print all the arguments separated by a space */
void cmd_echo(char** arg) {
    while (*arg) {
        printf("%s ",*arg++);
    }

    printf("\n");
}

/* Print the manual file using the more filter */
void cmd_help() {
    pid_t pid = fork();

    switch (pid) {
    case -1:
        printf_error("Error: While forking process\n");
        break;
    case 0:
        execlp("more", "more", getenv(ENV_MANUAL), NULL);
        printf_error("Error: Failed to open the manual\n");
        exit(1);
    default:
        wait(&pid);
    }
}

/* Pause execution of the shell until enter is pressed */
void cmd_pause() {
    printf("Press Enter to continue...");
    while (getchar() != '\n');
}

/* Quit the shell with a 0 exit code */
void cmd_quit() {
    exit(0);
}

/* Run an external command (one which is not built into the shell)
 * by running it as a child process (fork & exec).
 */
void cmd_external(char* args[], int arg_count) {
    int is_background = is_background_process(args, arg_count);

    pid_t pid = fork();
    char* parent = getenv(ENV_SHELL);

    switch (pid) {
    case -1:
        printf_error("Error: While forking process\n");
        break;
    case 0:
        /* Now that we're in the child process, setenv only affects the child,
         * not the parent. When exec is called, the new process inherits the env of its
         * parent */
        setenv("parent", parent, 1);
        execvp(args[0], args);

        /* If execution continues, the command doesn't exist */
        char bold[MAX_PATH_SIZE];
        format_bold(bold, MAX_PATH_SIZE, "%s", args[0]);
        format_underline(bold, MAX_PATH_SIZE, "%s", bold);

        printf_error("Error: Command not found - %s\n", bold);
        exit(1);
    default:
        /* Only wait if it's not a background task */
        if (!is_background) {
            wait(&pid);
        }
    }
}
