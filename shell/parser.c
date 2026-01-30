#include "shell.h"

char **split_string(char *str, const char *delim, int *count) {
    char **result = NULL;
    char *token;
    int capacity = 10;
    int size = 0;
    
    result = malloc(capacity * sizeof(char *));
    if (!result) {
        perror("malloc failed");
        return NULL;
    }
    
    token = strtok(str, delim);
    while (token != NULL) {
        while (*token == ' ' || *token == '\t') token++;
        char *end = token + strlen(token) - 1;
        while (end > token && (*end == ' ' || *end == '\t' || *end == '\n')) {
            *end = '\0';
            end--;
        }
        
        if (strlen(token) > 0) {
            if (size >= capacity) {
                capacity *= 2;
                result = realloc(result, capacity * sizeof(char *));
                if (!result) {
                    perror("realloc failed");
                    return NULL;
                }
            }
            result[size] = strdup(token);
            size++;
        }
        token = strtok(NULL, delim);
    }
    
    result[size] = NULL;
    *count = size;
    return result;
}

char **parse_input(char *input) {
    int count;
    char *input_copy = strdup(input);
    char **args = split_string(input_copy, " \t\n", &count);
    free(input_copy);
    return args;
}

char **split_pipes(char *input, int *pipe_count) {
    char **commands = NULL;
    char *input_copy = strdup(input);
    int capacity = 10;
    int size = 0;
    
    commands = malloc(capacity * sizeof(char *));
    if (!commands) {
        perror("malloc failed");
        *pipe_count = 0;
        return NULL;
    }
    
    char *start = input_copy;
    char *current = input_copy;
    
    while (*current != '\0') {
        if (*current == '|') {
            *current = '\0';
            char *cmd = strdup(start);
            
            if (size >= capacity) {
                capacity *= 2;
                commands = realloc(commands, capacity * sizeof(char *));
            }
            commands[size] = cmd;
            size++;
            
            start = current + 1;
            while (*start == ' ' || *start == '\t') start++;
        }
        current++;
    }
    
    if (strlen(start) > 0) {
        char *cmd = strdup(start);
        if (size >= capacity) {
            capacity += 1;
            commands = realloc(commands, capacity * sizeof(char *));
        }
        commands[size] = cmd;
        size++;
    }
    
    *pipe_count = size;
    return commands;
}

Command *parse_command(char *input) {
    Command *cmd = malloc(sizeof(Command));
    if (!cmd) {
        perror("malloc failed");
        return NULL;
    }
    
    memset(cmd, 0, sizeof(Command));
    cmd->background = 0;
    cmd->append_output = 0;
    
    char *input_copy = strdup(input);
    char *original_ptr = input_copy;
    
    char *ampersand = strchr(input_copy, '&');
    if (ampersand) {
        cmd->background = 1;
        *ampersand = '\0';
        char *before_amp = ampersand - 1;
        while (before_amp >= input_copy && (*before_amp == ' ' || *before_amp == '\t')) {
            *before_amp = '\0';
            before_amp--;
        }
    }
    
    int arg_count;
    char **args = split_string(input_copy, " \t\n", &arg_count);
    
    if (arg_count == 0) {
        free(original_ptr);
        free(cmd);
        return NULL;
    }
    
    cmd->args = malloc((arg_count + 1) * sizeof(char *));
    for (int i = 0; i < arg_count; i++) {
        cmd->args[i] = strdup(args[i]);
    }
    cmd->args[arg_count] = NULL;
    cmd->arg_count = arg_count;
    cmd->command = strdup(args[0]);
    
    for (int i = 0; i < arg_count; i++) {
        free(args[i]);
    }
    free(args);
    free(original_ptr);
    
    return cmd;
}

void free_command(Command *cmd) {
    if (!cmd) return;
    
    if (cmd->command) free(cmd->command);
    if (cmd->args) {
        for (int i = 0; cmd->args[i] != NULL; i++) {
            free(cmd->args[i]);
        }
        free(cmd->args);
    }
    if (cmd->input_file) free(cmd->input_file);
    if (cmd->output_file) free(cmd->output_file);
    
    free(cmd);
}