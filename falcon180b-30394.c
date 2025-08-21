//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_ARGUMENTS 10
#define DELIMITER " "

// Function to tokenize a command
void tokenize_command(char* command, char** tokens) {
    int count = 0;
    char* token = strtok(command, DELIMITER);
    while (token!= NULL) {
        tokens[count++] = token;
        token = strtok(NULL, DELIMITER);
    }
    tokens[count] = NULL;
}

// Function to execute a command
void execute_command(char** tokens) {
    if (tokens[0] == NULL) {
        return;
    }

    if (strcmp(tokens[0], "exit") == 0) {
        exit(0);
    } else if (strcmp(tokens[0], "help") == 0) {
        printf("Available commands:\n");
        printf("  exit\n");
        printf("  help\n");
    } else {
        printf("Invalid command: %s\n", tokens[0]);
    }
}

// Function to read a line of input
char* read_line() {
    char* line = NULL;
    size_t capacity = 0;
    ssize_t read;

    getline(&line, &capacity, stdin);

    if (line == NULL) {
        printf("Error reading input.\n");
        exit(1);
    }

    return line;
}

// Main program loop
int main() {
    char* line;
    char* command;
    char* tokens[MAX_ARGUMENTS];

    while (1) {
        printf("> ");
        line = read_line();
        command = strtok(line, "\n");

        tokenize_command(command, tokens);
        execute_command(tokens);

        free(line);
    }

    return 0;
}