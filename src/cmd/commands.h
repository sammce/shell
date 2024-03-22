#ifndef CMD_COMMANDS_H
#define CMD_COMMANDS_H

#define CMD_CLR "clr"
#define CMD_DIR "dir"
#define CMD_ENVIRON "environ"
#define CMD_QUIT "quit"
#define CMD_CD "cd"

#define MAX_ENVIRON_SIZE 512

#define DELIMITERS " \t\n"

// 254 bytes + null character = 255
#define MAX_DIR_LEN 254

void parse_line(char* line, char* args[]);
void execute_cmd(char* args[]);

void cmd_clr();
void cmd_quit();
void cmd_dir(char* dir);
void cmd_environ();
void cmd_cd(char* dir);

#endif
