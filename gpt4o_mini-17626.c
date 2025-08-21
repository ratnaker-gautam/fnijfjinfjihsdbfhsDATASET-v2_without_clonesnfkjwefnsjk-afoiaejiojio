//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_NUM_ARGS 100
#define DELIMITERS " \t\n"

void execute_command(char *input) {
    char *args[MAX_NUM_ARGS];
    char *token;
    int i = 0;
    
    token = strtok(input, DELIMITERS);
    while (token != NULL && i < MAX_NUM_ARGS - 1) {
        args[i++] = token;
        token = strtok(NULL, DELIMITERS);
    }
    args[i] = NULL; // NULL-terminate the argument list

    // Fork a process
    pid_t pid = fork();
    
    if (pid == 0) { // Child process
        if (execvp(args[0], args) < 0) {
            perror("Error executing command");
            exit(EXIT_FAILURE);
        }
    } else if (pid < 0) {
        perror("Fork failed");
    } else { // Parent process
        wait(NULL);  // Wait for the child process to finish
    }
}

void print_prompt() {
    char cwd[MAX_INPUT_SIZE];
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("\033[1;32m%s\033[0m$ ", cwd); // Green colored prompt
    } else {
        perror("getcwd() error");
    }
}

int main() {
    char input[MAX_INPUT_SIZE];

    while (1) {
        print_prompt(); // Print the shell prompt
        
        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("Error reading input");
            continue; // Continue on error
        }

        // Handle exit command
        if (strcmp(input, "exit\n") == 0) {
            printf("Exiting shell...\n");
            break;
        }

        // Execute command
        execute_command(input);
    }

    return 0;
}