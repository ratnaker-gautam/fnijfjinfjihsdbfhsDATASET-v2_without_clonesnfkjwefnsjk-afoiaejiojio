//Falcon-180B DATASET v1.0 Category: System administration ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/stat.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGS 10
#define MAX_ENV_VARS 20
#define DELIM " \t\r\n\a"

// Function to execute a command
int execute_command(char **args) {
    pid_t pid;
    int status;

    pid = fork();
    if (pid == -1) {
        perror("fork");
        return -1;
    } else if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("execvp");
            exit(1);
        }
    } else {
        // Parent process
        waitpid(pid, &status, 0);
    }

    return 0;
}

// Function to handle input from user
void handle_input(char *input) {
    char *token;
    char *args[MAX_ARGS];
    int num_args = 0;

    // Parse input into command and arguments
    token = strtok(input, DELIM);
    while (token!= NULL) {
        args[num_args] = token;
        num_args++;
        if (num_args >= MAX_ARGS) {
            printf("Too many arguments.\n");
            return;
        }
        token = strtok(NULL, DELIM);
    }

    // Execute command
    execute_command(args);
}

// Main function
int main() {
    char input[MAX_COMMAND_LENGTH];

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        // Remove newline character from input
        input[strcspn(input, "\n")] = '\0';

        // Handle input
        handle_input(input);
    }

    return 0;
}