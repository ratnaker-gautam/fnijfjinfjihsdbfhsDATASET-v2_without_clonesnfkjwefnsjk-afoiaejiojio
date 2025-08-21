//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_SIZE 1024
#define MAX_NUM_ARGS 10

typedef struct _command {
    char *cmd;
    char *args[MAX_NUM_ARGS];
    int num_args;
} command;

int main() {
    char input[MAX_COMMAND_SIZE];
    command cmd;
    int status;

    while (1) {
        // Prompt the user for input
        printf("shell> ");
        fflush(stdout);

        // Read the user's input
        if (fgets(input, MAX_COMMAND_SIZE, stdin) == NULL) {
            perror("fgets");
            exit(EXIT_FAILURE);
        }

        // Parse the user's input
        if (parse_command(input, &cmd) != 0) {
            fprintf(stderr, "Error parsing command\n");
            continue;
        }

        // Execute the command
        if (execute_command(&cmd, &status) != 0) {
            fprintf(stderr, "Error executing command\n");
            continue;
        }

        // Print the status of the command
        printf("Command exited with status %d\n", status);
    }

    return EXIT_SUCCESS;
}

int parse_command(char *input, command *cmd) {
    // Initialize the command
    cmd->cmd = NULL;
    cmd->num_args = 0;

    // Tokenize the input
    char *token = strtok(input, " ");
    while (token != NULL) {
        // If the token is the command
        if (cmd->cmd == NULL) {
            cmd->cmd = strdup(token);
        }
        // Otherwise, the token is an argument
        else {
            cmd->args[cmd->num_args] = strdup(token);
            cmd->num_args++;
        }

        // Get the next token
        token = strtok(NULL, " ");
    }

    // If the command is empty, return an error
    if (cmd->cmd == NULL) {
        return -1;
    }

    // Return 0 on success
    return 0;
}

int execute_command(command *cmd, int *status) {
    // Fork a new process
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return -1;
    }

    // If this is the child process, execute the command
    if (pid == 0) {
        execvp(cmd->cmd, cmd->args);
        perror("execvp");
        exit(EXIT_FAILURE);
    }

    // Otherwise, this is the parent process, so wait for the child to finish
    else {
        waitpid(pid, status, 0);
    }

    // Return 0 on success
    return 0;
}