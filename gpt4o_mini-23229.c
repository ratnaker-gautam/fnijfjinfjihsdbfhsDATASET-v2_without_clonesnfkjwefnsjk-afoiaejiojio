//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LENGTH 1024
#define MAX_ARGS 100

void parse_command(char *cmd, char **args) {
    char *token = strtok(cmd, " \n");
    int index = 0;

    while (token != NULL && index < MAX_ARGS - 1) {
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
    } else if (pid == 0) {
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

void print_prompt() {
    printf("simple_shell> ");
    fflush(stdout); // Ensure prompt is printed immediately
}

int main() {
    char command[MAX_CMD_LENGTH];
    char *args[MAX_ARGS];

    while (1) {
        print_prompt();

        // Read command from stdin
        if (fgets(command, sizeof(command), stdin) == NULL) {
            if (feof(stdin)) {
                printf("\nExiting shell...\n");
                break; // Exit on Ctrl+D
            }
            perror("Read failed");
            continue; // Retry on error
        }

        // Ignore empty commands
        if (strlen(command) == 1) {
            continue; // Skip the empty command
        }

        // Parse command into arguments
        parse_command(command, args);

        // Built-in commands: exit
        if (strcmp(args[0], "exit") == 0) {
            break; // Exit the shell
        }

        // Execute command
        execute_command(args);
    }

    return EXIT_SUCCESS;
}