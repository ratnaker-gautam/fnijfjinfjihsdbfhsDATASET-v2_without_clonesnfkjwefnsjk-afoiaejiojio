//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define MAX_ARGUMENT_LENGTH 1024
#define DELIM " \t\r\n\a"

// Function to split a string into an array of strings based on a delimiter
char **split_string(char *string, char delimiter) {
    int count = 0;
    char **tokens = NULL;
    char *token = strtok(string, delimiter);

    while (token!= NULL) {
        count++;
        tokens = realloc(tokens, sizeof(char *) * count);
        tokens[count - 1] = strdup(token);
        token = strtok(NULL, delimiter);
    }

    tokens[count - 1] = NULL;
    return tokens;
}

// Function to execute a command
void execute_command(char **arguments) {
    pid_t pid;
    int status;

    if (arguments[0] == NULL) {
        fprintf(stderr, "Error: No command specified.\n");
        return;
    }

    pid = fork();

    if (pid == -1) {
        perror("fork");
        return;
    } else if (pid == 0) {
        if (execvp(arguments[0], arguments) == -1) {
            perror("execvp");
            exit(1);
        }
    } else {
        waitpid(pid, &status, 0);
    }
}

// Function to parse a command line
void parse_command_line(char *line, char **arguments) {
    char *token;
    int argument_count = 0;

    // Split the command line into an array of strings
    arguments[0] = strdup(line);
    token = strtok(line, DELIM);

    while (token!= NULL && argument_count < MAX_ARGUMENTS) {
        arguments[argument_count] = strdup(token);
        argument_count++;
        token = strtok(NULL, DELIM);
    }

    arguments[argument_count] = NULL;
}

// Function to read a line of input from the user
char *read_line(void) {
    char *line = NULL;
    size_t length = 0;

    getline(&line, &length, stdin);

    if (line == NULL) {
        fprintf(stderr, "Error: Failed to read line.\n");
        exit(1);
    }

    return line;
}

// Main function
int main(void) {
    char *line;
    char **arguments;

    while (1) {
        printf("> ");
        line = read_line();

        if (strcmp(line, "exit") == 0) {
            break;
        }

        parse_command_line(line, arguments);
        execute_command(arguments);
    }

    return 0;
}