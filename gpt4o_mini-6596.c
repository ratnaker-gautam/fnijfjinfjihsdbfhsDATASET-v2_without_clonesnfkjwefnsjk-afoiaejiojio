//GPT-4o-mini DATASET v1.0 Category: System administration ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARG_LENGTH 256
#define MAX_HISTORY 50

typedef struct {
    char *commands[MAX_HISTORY];
    int count;
} CommandHistory;

CommandHistory history;

void initialize_history() {
    history.count = 0;
    for (int i = 0; i < MAX_HISTORY; i++) {
        history.commands[i] = NULL;
    }
}

void add_to_history(const char *command) {
    if (history.count < MAX_HISTORY) {
        history.commands[history.count] = strdup(command);
        history.count++;
    } else {
        free(history.commands[0]);
        for (int i = 1; i < MAX_HISTORY; i++) {
            history.commands[i - 1] = history.commands[i];
        }
        history.commands[MAX_HISTORY - 1] = strdup(command);
    }
}

void print_history() {
    for (int i = 0; i < history.count; i++) {
        printf("%d: %s\n", i + 1, history.commands[i]);
    }
}

void free_history() {
    for (int i = 0; i < history.count; i++) {
        free(history.commands[i]);
    }
}

void handle_signal(int sig) {
    if (sig == SIGINT) {
        printf("\nCaught SIGINT, exiting...\n");
        exit(0);
    }
}

void execute_command(char *command) {
    char *args[MAX_ARG_LENGTH];
    int i = 0;
    
    char *token = strtok(command, " ");
    while (token != NULL && i < MAX_ARG_LENGTH - 1) {
        args[i++] = token;
        token = strtok(NULL, " ");
    }
    args[i] = NULL;

    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        return;
    } else if (pid == 0) {
        // Child process
        execvp(args[0], args);
        perror("Exec failed");
        exit(1);
    } else {
        // Parent process
        wait(NULL);
    }
}

int main() {
    char command[MAX_COMMAND_LENGTH];

    initialize_history();
    signal(SIGINT, handle_signal);

    printf("Welcome to the Simple Shell! Type 'exit' to quit.\n");

    while (1) {
        printf("shell> ");
        if (fgets(command, sizeof(command), stdin) == NULL) {
            break;
        }
        
        command[strcspn(command, "\n")] = 0; // Remove trailing newline
        if (strcmp(command, "exit") == 0) {
            break;
        }
        if (strcmp(command, "history") == 0) {
            print_history();
            continue;
        }

        add_to_history(command);
        execute_command(command);
    }

    free_history();
    printf("Exiting shell...\n");
    return 0;
}