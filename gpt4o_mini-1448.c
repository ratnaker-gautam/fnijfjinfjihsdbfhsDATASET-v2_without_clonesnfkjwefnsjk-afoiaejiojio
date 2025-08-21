//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: beginner-friendly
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
void parseInput(char *input, char **args);
int isBuiltInCommand(char *command);
void executeBuiltInCommand(char **args);

int main() {
    char input[MAX_INPUT_SIZE];

    // Start the shell loop
    while (1) {
        // Display the shell prompt
        printf("mysh> ");
        
        // Read user input
        if (!fgets(input, MAX_INPUT_SIZE, stdin)) {
            perror("fgets failed");
            continue;
        }

        // Remove newline character from the input
        input[strcspn(input, "\n")] = 0;

        // Check for empty input
        if (strlen(input) == 0) {
            continue;
        }

        // Execute the command
        executeCommand(input);
    }

    return 0;
}

void executeCommand(char *input) {
    char *args[MAX_ARG_SIZE];

    // Parse the input into arguments
    parseInput(input, args);

    // Check for built-in commands and execute them if applicable
    if (isBuiltInCommand(args[0])) {
        executeBuiltInCommand(args);
        return;
    }

    // Fork a new process
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        return;
    }

    if (pid == 0) {
        // In child process
        if (execvp(args[0], args) < 0) {
            perror("Execution failed");
            exit(EXIT_FAILURE);
        }
    } else {
        // In parent process
        wait(NULL); // Wait for child process to finish
    }
}

void parseInput(char *input, char **args) {
    int i = 0;

    // Tokenizing the input string
    char *token = strtok(input, " ");
    while (token != NULL && i < MAX_ARG_SIZE - 1) {
        args[i++] = token;
        token = strtok(NULL, " ");
    }
    args[i] = NULL; // Null-terminate the argument list
}

int isBuiltInCommand(char *command) {
    // Check for built-in commands
    return (strcmp(command, "cd") == 0 || strcmp(command, "exit") == 0);
}

void executeBuiltInCommand(char **args) {
    if (strcmp(args[0], "cd") == 0) {
        // Change directory command
        if (args[1] == NULL) {
            fprintf(stderr, "cd: missing argument\n");
        } else {
            if (chdir(args[1]) != 0) {
                perror("cd failed");
            }
        }
    } else if (strcmp(args[0], "exit") == 0) {
        // Exit the shell
        exit(0);
    }
}