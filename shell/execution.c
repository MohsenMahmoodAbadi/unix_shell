#include "shell.h"

void execute_command(Command *cmd) {
    if (!cmd || !cmd->args || !cmd->args[0]) return;
    
    if (execute_builtin(cmd->args)) {
        return;
    }
    
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("fork failed");
        return;
    } else if (pid == 0) {
        if (execvp(cmd->args[0], cmd->args) == -1) {
            fprintf(stderr, "Command not found: %s\n", cmd->args[0]);
            exit(1);
        }
    } else {
        if (!cmd->background) {
            waitpid(pid, NULL, 0);
        } else {
            printf("[%d] Background\n", pid);
        }
    }
}

void execute_piped_commands(char **commands, int pipe_count) {
    if (pipe_count < 2) return;
    
    int pipefds[2 * (pipe_count - 1)];
    pid_t pids[pipe_count];
    
    for (int i = 0; i < pipe_count - 1; i++) {
        if (pipe(pipefds + i * 2) < 0) {
            perror("pipe");
            return;
        }
    }
    
    for (int i = 0; i < pipe_count; i++) {
        pids[i] = fork();
        
        if (pids[i] < 0) {
            perror("fork");
            return;
        } else if (pids[i] == 0) {
            
            if (i > 0) {
                dup2(pipefds[(i-1)*2], STDIN_FILENO);
            }
            
            if (i < pipe_count - 1) {
                dup2(pipefds[i*2 + 1], STDOUT_FILENO);
            }
            
            for (int j = 0; j < 2*(pipe_count-1); j++) {
                close(pipefds[j]);
            }
            
            Command *cmd = parse_command(commands[i]);
            if (cmd) {
                if (!execute_builtin(cmd->args)) {
                    execvp(cmd->args[0], cmd->args);
                    fprintf(stderr, "Command not found: %s\n", cmd->args[0]);
                }
                free_command(cmd);
            }
            exit(0);
        }
    }
    
    for (int i = 0; i < 2*(pipe_count-1); i++) {
        close(pipefds[i]);
    }
    
    for (int i = 0; i < pipe_count; i++) {
        waitpid(pids[i], NULL, 0);
    }
}