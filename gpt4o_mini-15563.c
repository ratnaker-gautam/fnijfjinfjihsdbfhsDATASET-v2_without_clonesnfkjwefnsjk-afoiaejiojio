//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_ARG_SIZE 100

void execute_command(char *input) {
    char *args[MAX_ARG_SIZE];
    char *token = strtok(input, " \n");
    int index = 0;

    // Prepare the argument list
    while (token != NULL && index < MAX_ARG_SIZE - 1) {
        args[index++] = token;
        token = strtok(NULL, " \n");
    }
    args[index] = NULL;  // Null terminate the argument list

    pid_t pid = fork(); // Create a new process

    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    } else if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("exec");
            exit(EXIT_FAILURE);
        }
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0); // Wait for the child process to finish
    }
}

int main() {
    char input[MAX_INPUT_SIZE];

    printf("Welcome to My Shell!\n");
    printf("Type 'exit' to quit.\n");

    while (1) {
        // Display prompt
        printf("myshell> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break; // Exit on EOF
        }

        // Check for exit command
        if (strcmp(input, "exit\n") == 0) {
            printf("Exiting shell...\n");
            break;
        }

        // Execute the command
        execute_command(input);
    }

    return 0;
}