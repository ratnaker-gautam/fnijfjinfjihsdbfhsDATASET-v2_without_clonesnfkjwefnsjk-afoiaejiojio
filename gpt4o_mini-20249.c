//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARG_LENGTH 100
#define MAX_NUM_ARGUMENTS 10

void executeCommand(char *command) {
    char *args[MAX_NUM_ARGUMENTS];
    int i = 0;

    // Tokenize the command input
    char *token = strtok(command, " \n");
    while (token != NULL && i < MAX_NUM_ARGUMENTS - 1) {
        args[i++] = token;
        token = strtok(NULL, " \n");
    }
    args[i] = NULL; // Null-terminate the args array

    // Fork a new process
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
        return;
    } else if (pid == 0) {
        // Child process: attempt to execute the command
        printf("Executing: %s\n", command);
        if (execvp(args[0], args) < 0) {
            perror("Command execution failed");
            exit(EXIT_FAILURE);
        }
    } else {
        // Parent process: wait for child to complete
        wait(NULL);
    }
}

int main() {
    char command[MAX_COMMAND_LENGTH];

    printf("Welcome to My Introspective Shell!\n");
    printf("Type 'exit' to quit the shell.\n");

    while (1) {
        printf("> "); // Prompt for command
        if (fgets(command, sizeof(command), stdin) == NULL) {
            perror("Error reading command");
            continue;
        }

        // Check for 'exit' command
        if (strncmp(command, "exit", 4) == 0) {
            printf("Exiting the shell. Goodbye!\n");
            break;
        }

        // Execute the command
        executeCommand(command);
    }

    return 0;
}