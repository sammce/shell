/*
* Name: Sam McElligott
* Student ID: 22493902
*
* I hereby declare that this is my own work, unless otherwise stated, in full accordance with DCU academic integrity policy.
*/

#include "env.h"
#include "../cmd/commands.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

/* Manual path will be the shell path (minus the executable name, of length 7) + manual file + null terminator */
const size_t EXECUTABLE_SIZE = 7; // myshell = 7 chars
const size_t MANUAL_PATH_SIZE = MAX_ENVIRON_SIZE + sizeof(MANUAL_FILE) + 1;

/* Setup the necessary environment variables for use 
 * throughout the program 
 */
void setup_env(char* argv0) {
    // Setup buffers for the shell path and manual path
    char shell_path[MAX_ENVIRON_SIZE];
    char manual_path[MANUAL_PATH_SIZE];
    char manual_resolved[MANUAL_PATH_SIZE];

    /* Get the full path of the shell executable
     * argv[0] will be the relative path to the myshell binary */
    realpath(argv0, shell_path);
    setenv(ENV_SHELL, shell_path, 1);

    shell_path[strlen(shell_path) - EXECUTABLE_SIZE] = 0;

    /* Get the full path to the manual/help file */
    snprintf(manual_path, MANUAL_PATH_SIZE, "%s%s", shell_path, MANUAL_FILE);
    realpath(manual_path, manual_resolved);
    setenv(ENV_MANUAL, manual_resolved, 1);
}
