//Gemma-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HISTORY_SIZE 10

typedef struct History {
    char **commands;
    int size;
} History;

History *history = NULL;

void add_history(char *command) {
    if (history == NULL) {
        history = malloc(sizeof(History));
        history->commands = malloc(MAX_HISTORY_SIZE * sizeof(char *));
        history->size = 0;
    }

    if (history->size >= MAX_HISTORY_SIZE) {
        free(history->commands);
        history->commands = malloc(MAX_HISTORY_SIZE * sizeof(char *));
        history->size = 0;
    }

    history->commands[history->size++] = command;
}

char **get_history(int index) {
    if (history == NULL) {
        return NULL;
    }

    return history->commands[index];
}

int main() {
    char input[1024];
    char **commands = NULL;
    int command_index = 0;

    // Initialize history
    add_history("echo hello");
    add_history("ls -l");
    add_history("cd mydir");

    // Loop until user enters quit
    while (strcmp(input, "quit") != 0) {
        // Get user input
        printf("$ ");
        fgets(input, 1024, stdin);

        // Add command to history
        add_history(input);

        // Execute command
        commands = get_history(command_index);
        command_index++;
        execvp(commands[0], commands);
    }

    return 0;
}