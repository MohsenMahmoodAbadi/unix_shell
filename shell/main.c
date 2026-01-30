#include "shell.h"

int should_run = 1;
char *history[MAX_HISTORY];
int history_count = 0;

int main() {
    char *input;
    char *prompt = "uinxsh> ";
    
    init_history();
    setup_signal_handlers();
    

    while (should_run) {
        input = readline(prompt);
        
        if (!input) {
            printf("\n");
            break;
        }
        
        char *trimmed_input = input;
        while (*trimmed_input == ' ' || *trimmed_input == '\t') {
            trimmed_input++;
        }
        
        if (strlen(trimmed_input) == 0) {
            free(input);
            continue;
        }
        
        add_to_history(trimmed_input);
        
        if (strcmp(trimmed_input, "!!") == 0) {
            char *last_cmd = get_last_command();
            if (last_cmd) {
                printf("%s\n", last_cmd);
                free(input);
                input = strdup(last_cmd);
            } else {
                printf("No commands in history.\n");
                free(input);
                continue;
            }
        }
        
        Command *cmd = parse_command(input);
        if (cmd) {
            if (strcmp(cmd->args[0], "exit") == 0) {
                free_command(cmd);
                free(input);
                break;
            }
            
            int pipe_count = 0;
            char **piped_commands = split_pipes(input, &pipe_count);
            
            if (pipe_count > 1) {
                execute_piped_commands(piped_commands, pipe_count);
                
                for (int i = 0; i < pipe_count; i++) {
                    free(piped_commands[i]);
                }
                free(piped_commands);
            } else {
                execute_command(cmd);
            }
            
            free_command(cmd);
        }
        
        free(input);
    }
   
    printf("\nGoodbye!\n");
    
    return 0;
}