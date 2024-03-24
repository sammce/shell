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

/* Setup the necessary environment variables for use 
 * throughout the program 
 */
void setup_env(char* argv0) {
    // Get the full path of the shell executable
    char* shell = realpath(argv0, NULL);
    setenv(ENV_SHELL, shell, 1);

    // Get the base directory of the shell
    char base_dir[MAX_ENVIRON_SIZE];
    snprintf(base_dir, MAX_ENVIRON_SIZE, "%s/..", shell);
    setenv(ENV_BASE_DIR, realpath(base_dir, NULL), 1);

    // Get the full path to the manual/help file
    char manual_path[MAX_ENVIRON_SIZE];
    snprintf(manual_path, MAX_ENVIRON_SIZE, "%s/%s", base_dir, MANUAL_FILE);
    setenv(ENV_MANUAL, realpath(manual_path, NULL), 1);
}
