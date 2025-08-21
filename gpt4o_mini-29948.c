//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_ARG_SIZE 100

// Function prototypes
void executeCommand(char *input);
void handleBuiltInCommands(char **args);
void splitInput(char *input, char **args);

int main() {
    char input[MAX_INPUT_SIZE];

    // Simple Shell Greeting
    printf("Welcome to Retro Shell! Type 'exit' to quit.\n");

    while (1) {
        // Print shell prompt
        printf("retro-shell> ");
        // Read user input
        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("fgets failed");
            continue;
        }
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            break; // Exit the shell
        }

        executeCommand(input);
    }

    printf("Exiting Retro Shell. Goodbye!\n");
    return 0;
}

// Function to execute a command
void executeCommand(char *input) {
    char *args[MAX_ARG_SIZE];
    pid_t pid;
    int status;

    // Split the input into arguments
    splitInput(input, args);

    // Create a child process
    if ((pid = fork()) == -1) {
        perror("fork failed");
        return;
    }

    if (pid == 0) { // Child process
        // Handle built-in commands separately
        handleBuiltInCommands(args);
        
        // Execute command using execvp
        if (execvp(args[0], args) == -1) {
            perror("execution failed");
            exit(EXIT_FAILURE); // Exit the child process
        }
    } else { // Parent process
        // Wait for child process to complete
        do {
            waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

// Function to handle built-in commands
void handleBuiltInCommands(char **args) {
    if (args[0] == NULL) {
        return; // No command entered
    }

    // Check for "cd" command
    if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) {
            fprintf(stderr, "cd: missing argument\n");
        } else if (chdir(args[1]) != 0) {
            perror("cd failed");
        }
        exit(EXIT_SUCCESS); // Built-in command successful, exit child
    }
}

// Function to split input into arguments
void splitInput(char *input, char **args) {
    char *token;
    int index = 0;

    token = strtok(input, " ");
    while (token != NULL) {
        args[index++] = token;
        token = strtok(NULL, " ");
    }
    args[index] = NULL; // Null-terminate the arguments array
}