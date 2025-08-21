//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_ARG_SIZE 100
#define MAX_HISTORY 20

// Function Declarations
void execute_command(char **args);
void parse_input(char *input, char **args);
void add_to_history(char *history[], char *input, int *current_index);
void print_history(char *history[], int count);

int main() {
    char input[MAX_INPUT_SIZE];
    char *args[MAX_ARG_SIZE];
    char *history[MAX_HISTORY];
    int current_history_index = 0;

    // Initialize history
    for (int i = 0; i < MAX_HISTORY; i++) {
        history[i] = NULL;
    }

    while (1) {
        printf("osh> "); // Simple shell prompt
        fflush(stdout);

        // Read input
        if (!fgets(input, MAX_INPUT_SIZE, stdin)) {
            perror("fgets failed");
            continue;
        }

        // Remove trailing newline character
        input[strcspn(input, "\n")] = '\0';

        // Handle exit command
        if (strcmp(input, "exit") == 0) {
            break; // Exit the shell
        }

        // Add to history
        add_to_history(history, input, &current_history_index);

        // Parse input into arguments
        parse_input(input, args);

        // if args is empty continue to next loop
        if (args[0] == NULL) {
            continue; 
        }

        // Execute command
        execute_command(args);
    }

    // Free history memory
    for (int i = 0; i < MAX_HISTORY; i++) {
        if (history[i] != NULL) {
            free(history[i]);
        }
    }

    return 0;
}

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    // Fork a child process
    pid = fork();
    if (pid == -1) {
        perror("fork failed");
        return;
    }

    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("exec failed");
        }
        exit(EXIT_FAILURE); // Exit child process if exec fails
    } else {
        // Parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

void parse_input(char *input, char **args) {
    char *token;
    int index = 0;

    token = strtok(input, " ");
    while (token != NULL) {
        args[index++] = token;
        token = strtok(NULL, " ");
    }
    args[index] = NULL; // Last argument must be null for execvp
}

void add_to_history(char *history[], char *input, int *current_index) {
    if (history[*current_index] != NULL) {
        free(history[*current_index]); // Free previous history entry
    }
    history[*current_index] = strdup(input); // Duplicate the input string

    *current_index = (*current_index + 1) % MAX_HISTORY; // Circular history
}

void print_history(char *history[], int count) {
    int index = 0;

    for (int i = 0; i < MAX_HISTORY; i++) {
        if (history[i] == NULL) {
            continue;
        }
        printf("%d %s\n", index + 1, history[i]);
        index++;
        if (index >= count) {
            break;
        }
    }
}