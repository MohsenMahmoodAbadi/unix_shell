#include "shell.h"

int execute_builtin(char **args) {
    if (strcmp(args[0], "cd") == 0) {
        change_directory(args);
        return 1;
    } else if (strcmp(args[0], "pwd") == 0) {
        print_working_directory();
        return 1;
    } else if (strcmp(args[0], "exit") == 0) {
        exit_shell();
        return 1;
    } else if (strcmp(args[0], "help") == 0) {
        display_help();
        return 1;
    } else if (strcmp(args[0], "history") == 0) {
        show_history();
        return 1;
    }
    return 0; 
}

void change_directory(char **args) {
    if (args[1] == NULL) {
        char *home = getenv("HOME");
        if (home) {
            if (chdir(home) != 0) {
                perror("cd");
            }
        } else {
            fprintf(stderr, "cd: HOME environment variable not set\n");
        }
    } else {
        if (strcmp(args[1], "~") == 0) {
            char *home = getenv("HOME");
            if (home && chdir(home) != 0) {
                perror("cd");
            }
        } else {
            if (chdir(args[1]) != 0) {
                perror("cd");
            }
        }
    }
}

void print_working_directory(void) {
    char cwd[1024];
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("%s\n", cwd);
    } else {
        perror("pwd");
    }
}

void exit_shell(void) {
    should_run = 0;
}

void display_help(void) {
    printf("\n=== Unix Shell Help ===\n\n");
    printf("Built-in Commands:\n");
    printf("  cd [dir]      Change directory\n");
    printf("  pwd           Print working directory\n");
    printf("  help          Display this help message\n");
    printf("  history       Show command history\n");
    printf("  exit          Exit the shell\n\n");
    
    printf("Features:\n");
    printf("  &             Run command in background\n");
    printf("  |             Pipe output to another command\n");
    printf("  !!            Execute last command\n\n");
    
    printf("Examples:\n");
    printf("  ls -la                       List files\n");
    printf("  cd /tmp                      Change to /tmp directory\n");
    printf("  ls | grep txt                Pipe output to grep\n");
    printf("  sleep 5 &                    Run sleep in background\n");
    printf("  !!                           Repeat last command\n");
    printf("================================\n");
}