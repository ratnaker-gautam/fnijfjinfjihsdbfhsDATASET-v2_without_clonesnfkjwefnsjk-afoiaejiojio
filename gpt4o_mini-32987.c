//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_INPUT 100
#define MAX_HISTORY 10

typedef struct {
    char *commands[MAX_HISTORY];
    int count;
} CommandHistory;

void initializeHistory(CommandHistory *history) {
    history->count = 0;
    for (int i = 0; i < MAX_HISTORY; i++) {
        history->commands[i] = NULL;
    }
}

void addCommandToHistory(CommandHistory *history, const char *command) {
    if (history->count < MAX_HISTORY) {
        history->commands[history->count] = malloc(strlen(command) + 1);
        if (history->commands[history->count] == NULL) {
            fprintf(stderr, "Error allocating memory for command history: %s\n", strerror(errno));
            exit(EXIT_FAILURE);
        }
        strcpy(history->commands[history->count], command);
        history->count++;
    } else {
        fprintf(stderr, "Command history is full. Can't add new command.\n");
    }
}

void freeHistory(CommandHistory *history) {
    for (int i = 0; i < history->count; i++) {
        free(history->commands[i]);
    }
}

void executeCommand(const char *command) {
    // The example commands for this retro style
    if (strcmp(command, "help") == 0) {
        printf("Available commands: help, date, echo, quit\n");
    } else if (strcmp(command, "date") == 0) {
        system("date");
    } else if (strncmp(command, "echo ", 5) == 0) {
        printf("%s\n", command + 5);
    } else if (strcmp(command, "quit") == 0) {
        printf("Exiting the Retro Shell. Thank you!\n");
        exit(EXIT_SUCCESS);
    } else {
        fprintf(stderr, "Unknown command: %s\n", command);
    }
}

int main() {
    CommandHistory history;
    char input[MAX_INPUT];
    int commandNumber = 0;

    initializeHistory(&history);
    
    printf("Welcome to the Retro Shell. Type 'help' to see commands.\n");

    while (1) {
        printf("RetroShell> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            if (feof(stdin)) {
                break; // End of file, exit gracefully
            }
            fprintf(stderr, "Error reading input: %s\n", strerror(errno));
            continue; // Ignore this loop iteration
        }

        // Remove the newline character if present
        input[strcspn(input, "\n")] = 0;

        // Log the command to history
        addCommandToHistory(&history, input);
        commandNumber++;

        // Execute the input command
        executeCommand(input);

        // Print command history if user has entered more than 2 commands
        if (commandNumber > 2) {
            printf("Command History:\n");
            for (int i = 0; i < history.count; i++) {
                printf("%d: %s\n", i + 1, history.commands[i]);
            }
        }
    }

    freeHistory(&history);
    return 0;
}