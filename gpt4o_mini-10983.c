//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARG_LEN 100
#define MAX_BG_PROCESSES 100

void print_prompt() {
    printf("myshell> ");
}

void parse_command(char *input, char **args, int *bg) {
    char *token;
    int index = 0;

    // Initialize args
    for (int i = 0; i < MAX_ARG_LEN; i++) {
        args[i] = NULL;
    }

    // Remove trailing newline
    if (input[strlen(input) - 1] == '\n') {
        input[strlen(input) - 1] = '\0';
    }

    // Pointer to the first token
    token = strtok(input, " ");
    
    // Parse command and arguments
    while (token != NULL) {
        // Check for background process indicator
        if (strcmp(token, "&") == 0) {
            *bg = 1;
        } else {
            args[index++] = token;
        }
        token = strtok(NULL, " ");
    }

    // NULL-terminate the args array
    args[index] = NULL;
}

void execute_command(char **args, int bg) {
    pid_t pid = fork();

    if (pid < 0) {
        perror("Failed to fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {  // Child process
        if (execvp(args[0], args) < 0) {
            perror("Command execution failed");
            exit(EXIT_FAILURE);
        }
    } else {  // Parent process
        if (!bg) {
            wait(NULL);  // Wait for foreground process to finish
        } else {
            printf("Background process ID: %d\n", pid);
        }
    }
}

void list_background_processes(pid_t bg_processes[], int *count) {
    printf("Background Processes:\n");
    for (int i = 0; i < *count; i++) {
        if (kill(bg_processes[i], 0) == 0) {  // Check if process is still alive
            printf("Process ID: %d\n", bg_processes[i]);
        } else {
            // Process has terminated
            // Move remaining processes down the list
            for (int j = i; j < *count - 1; j++) {
                bg_processes[j] = bg_processes[j + 1];
            }
            (*count)--;
            i--; // Stay at the same index to check new process
        }
    }
    if (*count == 0) {
        printf("No running background processes.\n");
    }
}

int main() {
    char input[MAX_CMD_LEN];
    char *args[MAX_ARG_LEN];
    pid_t bg_processes[MAX_BG_PROCESSES];
    int bg_count = 0;

    while (1) {
        print_prompt();
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\nExiting shell.\n");
            break;
        }

        int bg = 0;
        parse_command(input, args, &bg);

        if (args[0] == NULL) {
            continue; // Handle empty input
        }

        // Special commands
        if (strcmp(args[0], "exit") == 0) {
            printf("Exiting shell.\n");
            break;
        } else if (strcmp(args[0], "jobs") == 0) {
            list_background_processes(bg_processes, &bg_count);
            continue;
        }

        if (bg) {
            bg_processes[bg_count++] = fork(); // Store bg process PID
            if (bg_processes[bg_count - 1] == 0) {
                execvp(args[0], args);
                perror("Command execution failed in background");
                exit(EXIT_FAILURE);
            }
        } else {
            execute_command(args, bg);
        }
    }

    return 0;
}