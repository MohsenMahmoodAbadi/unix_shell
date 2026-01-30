#include "shell.h"


void init_history(void) {
    FILE *file = fopen(HISTORY_FILE, "r");
    if (file) {
        char line[256];
        while (fgets(line, sizeof(line), file) && history_count < MAX_HISTORY) {
            line[strcspn(line, "\n")] = 0;
            history[history_count] = strdup(line);
            history_count++;
        }
        fclose(file);
    }
    
    for (int i = history_count; i < MAX_HISTORY; i++) {
        history[i] = NULL;
    }
}

void add_to_history(const char *command) {
    if (history_count >= MAX_HISTORY) {
        free(history[0]);
        for (int i = 0; i < MAX_HISTORY - 1; i++) {
            history[i] = history[i + 1];
        }
        history_count = MAX_HISTORY - 1;
    }
    
    history[history_count] = strdup(command);
    history_count++;
    
    FILE *file = fopen(HISTORY_FILE, "a");
    if (file) {
        fprintf(file, "%s\n", command);
        fclose(file);
    }
}

void show_history(void) {
    printf("\n=== Command History ===\n");
    if (history_count == 0) {
        printf("No commands in history.\n");
    } else {
        for (int i = 0; i < history_count; i++) {
            printf("%3d: %s\n", i + 1, history[i]);
        }
    }
    printf("=======================\n");
}

char *get_last_command(void) {
    if (history_count > 0) {
        return history[history_count - 1];
    }
    return NULL;
}