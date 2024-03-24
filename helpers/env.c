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
#include <sys/stat.h>
#include <unistd.h>

/* Setup the necessary environment variables for use 
 * throughout the program 
 */
void setup_env(char* argv0) {
    // Setup buffers for the shell path and manual path
    char shell_path[MAX_ENVIRON_SIZE];

    char manual_path[MAX_ENVIRON_SIZE];
    char manual_resolved[MAX_ENVIRON_SIZE];

    // Get the full path of the shell executable
    realpath(argv0, shell_path);
    setenv(ENV_SHELL, shell_path, 1);

    // Get the full path to the manual/help file
    // the /../ may cause truncation, so the +10 is to account for that
    snprintf(manual_path, MAX_ENVIRON_SIZE + 10, "%s/../%s", shell_path, MANUAL_FILE);
    realpath(manual_path, manual_resolved);
    setenv(ENV_MANUAL, manual_resolved, 1);
}
