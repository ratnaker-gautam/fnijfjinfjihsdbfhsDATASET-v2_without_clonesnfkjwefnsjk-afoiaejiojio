//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024 // Maximum size of input
#define MAX_NUM_ARGUMENTS 10 // Maximum number of arguments

// Function declarations
void executeCommand(char **args);
void parseCommand(char *input, char **args);
void changeDirectory(char *path);
void displayPrompt();

int main() {
    char input[MAX_INPUT_SIZE]; // Input buffer
    char *args[MAX_NUM_ARGUMENTS]; // Argument list
    int should_run = 1; // Keep running the shell

    while (should_run) {
        displayPrompt(); // Display the shell prompt
        if (fgets(input, MAX_INPUT_SIZE, stdin) == NULL) {
            perror("fgets failed");
            continue;
        }
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;
        
        if (strcmp(input, "exit") == 0) {
            should_run = 0; // Exit the shell
            continue;
        }

        // Parse the command into arguments
        parseCommand(input, args);
        if (args[0] != NULL) {
            // Check for built-in commands
            if (strcmp(args[0], "cd") == 0) {
                changeDirectory(args[1]);
            } else {
                executeCommand(args); // Execute normal commands
            }
        }
    }
    
    return 0;
}

// Function to display the shell prompt
void displayPrompt() {
    printf(">> ");
}

// Function to parse command input
void parseCommand(char *input, char **args) {
    char *token = strtok(input, " ");
    int index = 0;

    while (token != NULL && index < MAX_NUM_ARGUMENTS) {
        args[index++] = token;
        token = strtok(NULL, " ");
    }
    args[index] = NULL; // Null terminate the array
}

// Function to change the directory
void changeDirectory(char *path) {
    if (path == NULL) {
        fprintf(stderr, "cd: missing argument\n");
    } else if (chdir(path) != 0) {
        perror("cd failed");
    }
}

// Function to execute a command
void executeCommand(char **args) {
    pid_t pid = fork(); // Create a child process

    if (pid < 0) {
        perror("fork failed");
    } else if (pid == 0) {
        // Child process
        if (execvp(args[0], args) < 0) {
            perror("execvp failed");
            exit(EXIT_FAILURE); // Exit child process if exec fails
        }
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0); // Wait for child to finish
    }
}