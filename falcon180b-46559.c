//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 50

// Function to split a string into an array of strings
void split_string(char* str, char delimiter, char** result) {
    int count = 0;
    char* token = strtok(str, delimiter);
    while (token!= NULL) {
        result[count++] = token;
        token = strtok(NULL, delimiter);
    }
    result[count] = NULL;
}

// Function to execute a command
void execute_command(char** args) {
    if (args[0] == NULL) {
        return;
    }

    pid_t pid = fork();
    if (pid == -1) {
        fprintf(stderr, "Error: Failed to fork\n");
        exit(1);
    } else if (pid == 0) {
        if (execvp(args[0], args) == -1) {
            fprintf(stderr, "Error: Failed to execute command\n");
            exit(1);
        }
    } else {
        waitpid(pid, NULL, 0);
    }
}

// Function to handle user input
void handle_input(char* input) {
    char* command = strtok(input, " ");
    char** args = malloc(MAX_ARGUMENTS * sizeof(char*));
    int arg_count = 0;

    while (command!= NULL) {
        args[arg_count++] = command;
        command = strtok(NULL, " ");
    }
    args[arg_count] = NULL;

    execute_command(args);
}

int main() {
    char input[MAX_COMMAND_LENGTH];

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "exit") == 0) {
            break;
        }

        handle_input(input);
    }

    return 0;
}