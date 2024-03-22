#include "env.h"
#include "../cmd/commands.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

void setup_env(char* argv0) {
    // Get the full path of the shell executable
    char* shell = realpath(argv0, NULL);
    setenv(ENV_SHELL, shell, 1);
    free(shell);

    // Get the base directory of the shell
    // (where /bin/myshell is location)
    char base_dir[MAX_ENVIRON_SIZE];
    snprintf(base_dir, MAX_ENVIRON_SIZE, "%s/../..", shell);
    setenv(ENV_BASE_DIR, realpath(base_dir, NULL), 1);

    // Get the full path to the manual file
    char manual_path[MAX_ENVIRON_SIZE];
    snprintf(manual_path, MAX_ENVIRON_SIZE, "%s/manual/readme.md", base_dir);
    setenv(ENV_MANUAL, realpath(manual_path, NULL), 1);
}

void parent_env(char* buf, unsigned int buf_size) {
    snprintf(buf, buf_size, "parent=%s", getenv(ENV_SHELL));
}

/* Take a command, such as ls, and try to find it's full path */
void full_path(char* path, char* command) {
    char* env_path = getenv("PATH");

    /* Duplicate the path pointer, otherwise the path will be overwritten */
    char* env_path_copy = strdup(env_path);

    char* token = strtok(env_path_copy, ":");

    while (token != NULL) {
        /* Check if the command exists in the current directory from PATH */
        snprintf(path, MAX_ENVIRON_SIZE, "%s/%s", token, command);

        /* If it does, return, as path has been set to that full path */
        if (access(path, F_OK) == 0) {
            return;
        }

        /* If not, keep going */
        token = strtok(NULL, ":");
    }

    free(env_path_copy);
}
