#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <errno.h>

#define MAX_ARGS 64
#define MAX_PIPES 10
#define HISTORY_FILE ".unixsh_history"
#define MAX_HISTORY 100


extern int should_run;
extern char *history[MAX_HISTORY];
extern int history_count; 


typedef struct {
    char *command;
    char **args;
    int arg_count;
    int background; 
    char *input_file;
    char *output_file;
    int append_output;
} Command;

char **parse_input(char *input);
Command *parse_command(char *input);
char **split_pipes(char *input, int *pipe_count);

int execute_builtin(char **args);
void change_directory(char **args);
void print_working_directory(void);
void display_help(void);
void exit_shell(void);

void init_history(void);
void add_to_history(const char *command);
void show_history(void);
char *get_last_command(void);

void execute_command(Command *cmd);
void execute_piped_commands(char **commands, int pipe_count);
void execute_single_command(Command *cmd);
void handle_background_process(pid_t pid);

void free_command(Command *cmd);
void sigchld_handler(int sig);
void setup_signal_handlers(void);
void cleanup(void);

#endif