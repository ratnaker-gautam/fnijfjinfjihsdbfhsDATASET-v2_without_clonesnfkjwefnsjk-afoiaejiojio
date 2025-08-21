//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LENGTH 1024
#define MAX_NUM_ARGS 100
#define DELIMITERS " \t\n"

void executeCommand(char **args) {
    pid_t pid = fork();
    if (pid == -1) {
        perror("Failed to fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("Execution failed");
            exit(EXIT_FAILURE);
        }
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
    }
}

int main() {
    char command[MAX_CMD_LENGTH];
    char *args[MAX_NUM_ARGS];
    char *token;

    printf("Welcome to the Simple Shell! Type 'exit' to quit.\n");

    while (1) {
        printf("myshell> "); // Shell prompt
        if (fgets(command, sizeof(command), stdin) == NULL) {
            if (feof(stdin)) {
                printf("\n");
                break; // Exit on EOF
            } else {
                perror("Error reading command");
                continue;
            }
        }

        // Check for 'exit' command
        if (strcmp(command, "exit\n") == 0) {
            break; // Exit the shell
        }

        // Tokenizing the command input
        int argCount = 0;
        token = strtok(command, DELIMITERS);
        while (token != NULL && argCount < MAX_NUM_ARGS - 1) {
            args[argCount++] = token;
            token = strtok(NULL, DELIMITERS);
        }
        args[argCount] = NULL; // Null-terminate the arguments array

        if (argCount > 0) {
            executeCommand(args); // Execute the command
        }
    }

    printf("Exiting shell...\n");
    return 0;
}