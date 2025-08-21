//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 100
#define DELIM " "

// Function prototypes
char **split_string(char *str);
int execute_command(char **args);

int main(int argc, char **argv) {
    char input[MAX_COMMAND_LENGTH];
    char **args;

    printf("Welcome to the Basic Unix-like Shell!\n");
    printf("Please enter a command:\n");

    while (fgets(input, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        args = split_string(input);
        execute_command(args);
        free(args);
    }

    return 0;
}

// Splits a string into an array of strings based on a delimiter
char **split_string(char *str) {
    char **tokens = malloc(MAX_ARGUMENTS * sizeof(char *));
    int count = 0;
    char *token;

    token = strtok(str, DELIM);
    while (token!= NULL) {
        tokens[count] = token;
        count++;
        if (count >= MAX_ARGUMENTS) {
            printf("Error: Too many arguments.\n");
            exit(1);
        }
        token = strtok(NULL, DELIM);
    }
    tokens[count] = NULL;

    return tokens;
}

// Executes a command with its arguments
int execute_command(char **args) {
    int status;
    pid_t pid;

    if (args[0] == NULL) {
        printf("Error: Empty command.\n");
        return 1;
    }

    pid = fork();
    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("Error");
            exit(1);
        }
    } else if (pid < 0) {
        // Error forking
        perror("Error");
        exit(1);
    } else {
        // Parent process
        waitpid(pid, &status, 0);
    }

    return 0;
}