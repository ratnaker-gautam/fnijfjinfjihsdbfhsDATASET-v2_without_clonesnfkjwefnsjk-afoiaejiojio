//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 100

void executeCommand(char *command) {
    char *args[MAX_ARGUMENTS];
    char *token = strtok(command, " \n");
    int index = 0;

    while (token != NULL && index < MAX_ARGUMENTS - 1) {
        args[index++] = token;
        token = strtok(NULL, " \n");
    }
    args[index] = NULL; // Null terminate the args array

    pid_t pid = fork();

    if (pid == 0) { // Child process
        if (execvp(args[0], args) < 0) {
            perror("Execution failed");
            exit(EXIT_FAILURE);
        }
    } else if (pid < 0) { // Error forking
        perror("Fork failed");
    } else { // Parent process
        int status;
        waitpid(pid, &status, 0); // Wait for child to finish
    }
}

int main() {
    char command[MAX_COMMAND_LENGTH];

    printf("Welcome to my Unix-like Shell! (Type 'exit' to quit)\n");

    while (1) {
        // Display prompt
        printf("> ");
        fflush(stdout); // Ensure prompt is printed

        // Read user command
        if (fgets(command, sizeof(command), stdin) == NULL) {
            perror("Error reading command");
            continue;
        }

        // Check for exit command
        if (strcmp(command, "exit\n") == 0) {
            printf("Exiting the shell. Goodbye!\n");
            break;
        }

        // Execute the command
        executeCommand(command);
    }

    return 0;
}