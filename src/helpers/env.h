#ifndef HELPERS_ENV_H
#define HELPERS_ENV_H

#define ENV_SHELL "shell"
#define ENV_BASE_DIR "base_dir"
#define ENV_MANUAL "manual"
#define MAX_PATH_SIZE 1024


void setup_env(char* argv0);
void parent_env(char* buf, unsigned int buf_size);
void full_path(char* path, char* command);

#endif
