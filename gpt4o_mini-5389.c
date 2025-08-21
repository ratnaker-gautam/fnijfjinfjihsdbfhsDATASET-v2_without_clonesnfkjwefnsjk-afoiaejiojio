//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

#define MAXLINE 1024  // Maximum input line length
#define MAXARGS 128   // Maximum number of arguments

// Function to execute a command
void executeCommand(char **argv) {
    pid_t pid = fork(); // Fork a child process

    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (pid == 0) { // Child process
        if (execvp(argv[0], argv) < 0) {
            perror("Execution failed");
            exit(EXIT_FAILURE);
        }
    } else { // Parent process
        int status;
        waitpid(pid, &status, 0); // Wait for child process to terminate
    }
}

// Function to read a line of input
char *readInput() {
    char *line = malloc(MAXLINE * sizeof(char));
    if (!line) {
        perror("Allocation failed");
        exit(EXIT_FAILURE);
    }
    printf("mysh> ");
    if (fgets(line, MAXLINE, stdin) == NULL) {
        perror("Read failed");
        free(line);
        exit(EXIT_FAILURE);
    }
    return line;
}

// Function to parse the input into arguments
int parseInput(char *line, char **argv) {
    int argc = 0;
    char *token = strtok(line, " \n");
    
    while (token != NULL) {
        argv[argc++] = token; // Store argument
        token = strtok(NULL, " \n");
    }
    argv[argc] = NULL; // Null-terminate the argument list
    return argc;
}

// Function to check for built-in commands
int executeBuiltIn(char **argv) {
    if (strcmp(argv[0], "exit") == 0) {
        exit(0);
    } else if (strcmp(argv[0], "cd") == 0) {
        if (argv[1] == NULL) {
            fprintf(stderr, "cd: missing argument\n");
        } else if (chdir(argv[1]) != 0) {
            perror("cd failed");
        }
        return 1; // Indicate that a built-in command was executed
    }
    return 0; // Not a built-in command
}

int main() {
    char *input;
    char *argv[MAXARGS];

    while (1) {
        input = readInput();   // Read input from user
        if (strlen(input) == 0) {
            free(input);
            continue; // Skip empty inputs
        }
        
        if (strcmp(input, "exit\n") == 0) {
            free(input); // Free allocated input and exit
            break;
        }

        int argc = parseInput(input, argv);
        if (argc == 0) {
            free(input); // Free allocated input
            continue; // Skip empty commands
        }

        if (!executeBuiltIn(argv)) {
            executeCommand(argv); // Execute command if not built-in
        }

        free(input); // Free allocated input
    }
    
    return 0;
}