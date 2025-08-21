//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARG_LEN 100
#define MAX_ARGS 10

void execute_command(char **args) {
    pid_t pid = fork();
    if (pid == -1) {
        perror("Failed to fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {  // Child process
        if (execvp(args[0], args) == -1) {
            perror("Command execution failed");
            exit(EXIT_FAILURE);
        }
    } else {  // Parent process
        int status;
        waitpid(pid, &status, 0);
        if (WIFEXITED(status)) {
            printf("Command exited with status %d\n", WEXITSTATUS(status));
        }
    }
}

void parse_input(char *input, char **args) {
    char *token = strtok(input, " \n");
    int pos = 0;

    while (token != NULL) {
        args[pos++] = token;
        token = strtok(NULL, " \n");
    }
    args[pos] = NULL; // Null-terminate the argument list
}

int main() {
    char input[MAX_CMD_LEN];
    char *args[MAX_ARGS];

    printf("Welcome to My Simple Shell. Type 'exit' to quit.\n");

    while (1) {
        printf("myshell> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("Error reading input");
            continue; // Continue to next iteration on error
        }

        // Remove trailing newline character
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("Exiting shell. Goodbye!\n");
            break; // Exit the shell
        }

        parse_input(input, args);

        // If command is empty, continue to next iteration
        if (args[0] == NULL) {
            continue;
        }

        execute_command(args);
    }

    return 0;
}