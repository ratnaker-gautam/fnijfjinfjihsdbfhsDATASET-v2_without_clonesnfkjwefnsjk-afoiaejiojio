//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

#define MAX_ARGS 10
#define MAX_LINE_LENGTH 1024

// Parse the input line into arguments
int parse_args(char *line, char **args) {
    int num_args = 0;
    char *token;

    // strtok() modifies the input string, so we make a copy first
    char *line_copy = strdup(line);
    token = strtok(line_copy, " ");
    while (token != NULL) {
        args[num_args++] = token;
        token = strtok(NULL, " ");
    }
    free(line_copy);

    return num_args;
}

// Execute the given command
int execute_command(char **args) {
    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        execvp(args[0], args);
        perror("execvp");
        exit(1);
    } else if (pid > 0) {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
        if (WIFEXITED(status)) {
            return WEXITSTATUS(status);
        } else {
            return -1;
        }
    } else {
        // Fork failed
        perror("fork");
        return -1;
    }
}

// Main loop
int main() {
    char line[MAX_LINE_LENGTH];
    char *args[MAX_ARGS];

    while (1) {
        // Print the prompt
        printf("shell> ");

        // Read the input line
        if (fgets(line, MAX_LINE_LENGTH, stdin) == NULL) {
            break;
        }

        // Parse the input line into arguments
        int num_args = parse_args(line, args);

        // Execute the command
        int status = execute_command(args);

        // Print the exit status
        printf("Exit status: %d\n", status);
    }

    return 0;
}