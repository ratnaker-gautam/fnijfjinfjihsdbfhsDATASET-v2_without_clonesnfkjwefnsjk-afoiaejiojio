//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_CMD_LENGTH 1024
#define MAX_ARG_LENGTH 100
#define MAX_NUM_ARGS 10

void parse_input(char *input, char **args) {
    char *token;
    int index = 0;

    token = strtok(input, " \n");
    while (token != NULL && index < MAX_NUM_ARGS) {
        args[index++] = token;
        token = strtok(NULL, " \n");
    }
    args[index] = NULL; // Null-terminate the argument list
}

void execute_command(char **args) {
    if (strcmp(args[0], "exit") == 0) {
        exit(0);
    } else if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) {
            fprintf(stderr, "cd: missing argument\n");
        } else if (chdir(args[1]) != 0) {
            perror("cd failed");
        }
    } else {
        pid_t pid = fork();
        if (pid == 0) { // Child process
            if (execvp(args[0], args) == -1) {
                perror("Command execution failed");
                exit(EXIT_FAILURE);
            }
        } else if (pid < 0) { // Fork failed
            perror("Fork failed");
        } else { // Parent process
            int status;
            waitpid(pid, &status, 0); // Wait for the child process
        }
    }
}

int main() {
    char input[MAX_CMD_LENGTH];
    char *args[MAX_NUM_ARGS];

    while (1) {
        // Display a prompt
        printf("SimpleShell> ");
        fflush(stdout); // Flush the output buffer to ensure prompt is printed

        // Read input from the user
        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("Error reading input");
            continue;
        }

        // Parse the input into arguments
        parse_input(input, args);

        // Execute the command
        if (args[0] != NULL) {
            execute_command(args);
        }
    }

    return 0;
}