//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n\a"

char **split_string(char *string, int *argc);
int execute_command(char **argv);

int main(void) {
    char input[MAX_COMMAND_LENGTH];
    char **args;
    int argc;

    printf("Welcome to the Excited Shell!\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        args = split_string(input, &argc);

        if (argc == 0) {
            continue;
        }

        execute_command(args);
    }

    return 0;
}

char **split_string(char *string, int *argc) {
    char **tokens;
    char *token;
    int count = 0;

    tokens = malloc(sizeof(char *) * MAX_ARGUMENTS);

    token = strtok(string, DELIM);
    while (token!= NULL) {
        tokens[count] = token;
        count++;

        if (count >= MAX_ARGUMENTS) {
            printf("Error: Too many arguments.\n");
            exit(1);
        }

        token = strtok(NULL, DELIM);
    }

    *argc = count;

    return tokens;
}

int execute_command(char **argv) {
    if (strcmp(argv[0], "exit") == 0) {
        return 1;
    } else if (strcmp(argv[0], "cd") == 0) {
        if (argv[1] == NULL) {
            printf("Error: Directory not specified.\n");
        } else {
            printf("Changing directory to %s...\n", argv[1]);
        }
    } else if (strcmp(argv[0], "pwd") == 0) {
        printf("Current directory: %s\n", getcwd(NULL, 0));
    } else {
        printf("Command not found.\n");
    }

    return 0;
}