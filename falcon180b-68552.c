//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"

// Function to execute a command
void execute_command(char **tokens) {
    pid_t pid;
    int status;

    if (tokens[0] == NULL) {
        return;
    }

    pid = fork();

    if (pid == -1) {
        fprintf(stderr, "Error: Fork failed.\n");
        exit(1);
    } else if (pid == 0) {
        // Child process
        if (execvp(tokens[0], tokens) == -1) {
            fprintf(stderr, "Error: Command not found.\n");
            exit(1);
        }
    } else {
        // Parent process
        waitpid(pid, &status, 0);
    }
}

// Function to parse input into command and arguments
char **parse_input(char *input) {
    char **tokens = malloc(MAX_COMMAND_LENGTH * sizeof(char *));
    int argc = 0;
    char *token;

    token = strtok(input, DELIM);
    while (token!= NULL) {
        tokens[argc++] = token;
        token = strtok(NULL, DELIM);
    }
    tokens[argc] = NULL;

    return tokens;
}

// Function to print prompt and read input
void read_input(void) {
    char input[MAX_COMMAND_LENGTH];

    printf("> ");
    fgets(input, MAX_COMMAND_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    char **tokens = parse_input(input);
    execute_command(tokens);
}

int main(void) {
    while (1) {
        read_input();
    }

    return 0;
}