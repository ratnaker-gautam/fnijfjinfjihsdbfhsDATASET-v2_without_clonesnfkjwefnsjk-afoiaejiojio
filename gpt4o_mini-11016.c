//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_LINE 1024 // Maximum input line size
#define MAX_ARGS 100  // Maximum number of arguments

/**
 * Function to execute the command
 */
void execute_command(char **args) {
    pid_t pid = fork(); // Create a new process

    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("Execution failed");
            exit(EXIT_FAILURE);
        }
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0); // Wait for child to complete
    }
}

/**
 * Function to read a line of input from the user
 */
void read_input(char *input) {
    printf("shell> ");
    if (fgets(input, MAX_LINE, stdin) != NULL) {
        input[strcspn(input, "\n")] = 0; // Remove newline character
    }
}

/**
 * Function to parse the input into commands and arguments
 */
void parse_input(char *input, char **args) {
    int i = 0;
    char *token = strtok(input, " ");
    while (token != NULL) {
        args[i++] = token;
        token = strtok(NULL, " ");
    }
    args[i] = NULL; // Null-terminate the argument list
}

/**
 * Main shell loop
 */
int main() {
    char input[MAX_LINE];        // Input buffer
    char *args[MAX_ARGS];       // Arguments buffer

    while (1) {
        read_input(input); // Read user input

        if (strcmp(input, "exit") == 0) {
            break; // Exit the shell
        }

        parse_input(input, args); // Parse the input into arguments

        // If empty input, continue to the next iteration
        if (args[0] == NULL) {
            continue;
        }

        // Execute the command
        execute_command(args);
    }

    printf("Exiting shell...\n");
    return 0;
}