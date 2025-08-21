//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_ARG_SIZE 100

void print_prompt() {
    printf("mysh> ");
}

void parse_input(char *input, char **args) {
    char *token = strtok(input, " \n");
    int index = 0;
    while (token != NULL) {
        args[index++] = token;
        token = strtok(NULL, " \n");
    }
    args[index] = NULL; // Null-terminate the args array
}

void execute_command(char **args) {
    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }
    if (pid == 0) { // Child process
        if (execvp(args[0], args) < 0) {
            perror("Execution failed");
            exit(EXIT_FAILURE);
        }
    } else { // Parent process
        wait(NULL); // Wait for child process to finish
    }
}

int main() {
    char input[MAX_INPUT_SIZE];
    char *args[MAX_ARG_SIZE];

    while (1) {
        print_prompt(); // Print the shell prompt
        if (fgets(input, MAX_INPUT_SIZE, stdin) == NULL) {
            // Handle EOF
            printf("\nExiting shell...\n");
            break;
        }
        
        if (strlen(input) == 1) {
            continue; // Ignore empty input
        }

        parse_input(input, args); // Parse input into arguments

        // Check for exit command
        if (strcmp(args[0], "exit") == 0) {
            printf("Goodbye!\n");
            break;
        }

        // Execute the command
        execute_command(args);
    }

    return 0;
}