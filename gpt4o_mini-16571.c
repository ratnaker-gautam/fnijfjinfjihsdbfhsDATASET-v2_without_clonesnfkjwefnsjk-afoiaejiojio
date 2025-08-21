//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_COMMAND_SIZE 1024
#define MAX_NUM_ARGS 100

void execute_command(char **args) {
    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }
    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) < 0) {
            perror("Execution failed");
            exit(EXIT_FAILURE);
        }
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
    }
}

void parse_command(char *input, char **args) {
    int position = 0;
    char *token = strtok(input, " ");
    while (token != NULL) {
        args[position++] = token;
        token = strtok(NULL, " ");
    }
    args[position] = NULL; // Last argument must be NULL for exec
}

int main() {
    char input[MAX_COMMAND_SIZE];
    char *args[MAX_NUM_ARGS];

    // Print a welcome message
    printf("Welcome to My Unix-like Shell!\n");
    printf("Type 'exit' to quit.\n");
    
    while (1) {
        // Print the shell prompt
        printf("myshell> ");
        fflush(stdout);

        // Read input
        if (fgets(input, MAX_COMMAND_SIZE, stdin) == NULL) {
            perror("Failed to read input");
            continue;
        }

        // Remove the newline character from the input
        input[strcspn(input, "\n")] = 0;

        // Check for exit command
        if (strcmp(input, "exit") == 0) {
            printf("Exiting shell. Goodbye!\n");
            break;
        }

        // Parse the input command
        parse_command(input, args);

        // Execute the command
        execute_command(args);
    }

    return 0;
}