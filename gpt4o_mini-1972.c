//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LENGTH 1024
#define MAX_ARG_LENGTH 100
#define MAX_NUM_ARGS 100

void execute_command(char **args) {
    pid_t pid = fork();
    if (pid == -1) {
        perror("Failed to fork");
        return;
    } else if (pid == 0) { // Child process
        if (execvp(args[0], args) == -1) {
            perror("Execution failed");
        }
        exit(EXIT_FAILURE); // Exit if execvp fails
    } else { // Parent process
        int status;
        waitpid(pid, &status, 0); // Wait for child to finish
        if (WIFEXITED(status)) {
            printf("Exited with status %d\n", WEXITSTATUS(status));
        }
    }
}

void parse_command(char *command, char **args) {
    int index = 0;
    char *token = strtok(command, " \n");
    
    while (token != NULL && index < MAX_NUM_ARGS - 1) {
        args[index++] = token;
        token = strtok(NULL, " \n");
    }
    
    args[index] = NULL; // Null-terminate the arguments array
}

int main() {
    char command[MAX_CMD_LENGTH];
    char *args[MAX_NUM_ARGS];

    printf("Welcome to MyShell! Type 'exit' to quit.\n");

    while (1) {
        printf("myshell> "); // Prompt
        if (fgets(command, sizeof(command), stdin) == NULL) {
            break; // Exit on EOF
        }

        // Check for the "exit" command
        if (strcmp(command, "exit\n") == 0) {
            break;
        }

        // Parse the command line input
        parse_command(command, args);

        // Execute the command if there's something to execute
        if (args[0] != NULL) {
            execute_command(args);
        }
    }

    printf("Exiting MyShell. Goodbye!\n");
    return 0;
}