//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_ARGS 10
#define MAX_LINE_LENGTH 1024

// Function to split the input line into arguments
int split_args(char *line, char **args) {
    int argc = 0;
    char *token = strtok(line, " ");
    while (token != NULL) {
        args[argc] = token;
        argc++;
        token = strtok(NULL, " ");
    }
    args[argc] = NULL;
    return argc;
}

// Function to execute the command
int execute_command(char **args) {
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return 1;
    } else if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("execvp");
            return 1;
        }
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
    }
    return 0;
}

// Main function
int main() {
    char line[MAX_LINE_LENGTH];
    char *args[MAX_ARGS];
    while (1) {
        // Print the prompt
        printf("shell> ");

        // Read the input line
        fgets(line, MAX_LINE_LENGTH, stdin);

        // Split the input line into arguments
        int argc = split_args(line, args);

        // Execute the command
        int status = execute_command(args);

        // Check if the user entered "exit"
        if (strcmp(args[0], "exit") == 0) {
            break;
        }
    }

    return 0;
}